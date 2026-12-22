#include "PlayAs.hpp"
using namespace geode::prelude;

static char const* key(bool second) { return second ? "uma-p2" : "uma-p1"; }

std::string PlayAs::current(bool second) {
    auto id = Mod::get()->getSavedValue<std::string>(key(second), second ? "spe" : "teio");
    return Art::sheet(id) ? id : "";
}

void PlayAs::choose(bool second, std::string const& id) { Mod::get()->setSavedValue<std::string>(key(second), id); }

static CCPoint rotated(CCPoint v, float deg) { // graus no sentido horário, como no cocos
    float r = -CC_DEGREES_TO_RADIANS(deg);
    return {v.x * cosf(r) - v.y * sinf(r), v.x * sinf(r) + v.y * cosf(r)};
}

Pose PlayAs::poseFor(PlayerObject* p) {
    Pose o;
    float size = p->m_vehicleSize > 0.f ? p->m_vehicleSize : 1.f;
    float up = p->m_isUpsideDown ? -1.f : 1.f;
    CCPoint pos = p->getPosition();
    float rot = p->getRotation();
    o.scale = size;
    o.flipX = p->m_isGoingLeft;
    o.flipY = p->m_isUpsideDown;

    if (p->m_isShip || p->m_isBird) {
        // Sentada no veículo: atrás dele no desenho, então as pernas somem dentro
        o.state = "sit";
        o.behind = true;
        o.scale = size * (p->m_isBird ? .6f : .72f);
        o.rotation = rot;
        o.pos = pos + rotated({0, up * size * (p->m_isBird ? -5.f : -4.f)}, rot);
        return o;
    }
    if (p->m_isBall) {
        o.state = "ball"; o.centered = true; o.rotation = rot; o.pos = pos;
        return o;
    }
    if (p->m_isDart || p->m_isDashing) {
        o.state = "dash"; o.centered = true; o.pos = pos;
        o.rotation = p->m_isDart ? rot : 0.f;
        if (p->m_isDart) o.scale = size * .8f;
        if (p->m_isDashing && !p->m_isDart) {
            float a = CC_RADIANS_TO_DEGREES(atan2f(p->m_dashY, 1.f));
            if (std::isfinite(a)) o.rotation = p->m_isGoingLeft ? a : -a;
        }
        return o;
    }
    if (p->m_isSwing) {
        o.state = "spin"; o.centered = true; o.pos = pos; o.scale = size * .9f;
        return o;
    }

    // Cubo, robô e aranha: corre no chão, pula no ar
    o.rotation = p->m_isSideways ? -90.f : 0.f; // fase virada: os pés apontam para a direita
    if (p->m_isOnSlope && !p->m_isSideways)
        o.rotation = std::remainder(rot, 90.f); // o cubo alinha com a rampa; a Uma inclina junto
    o.pos = pos + rotated({0, -15.f * size * up}, o.rotation);
    if (p->m_isOnGround || p->m_isOnSlope) {
        bool still = p->m_isPlatformer && std::abs(p->m_platformerXVelocity) < .3;
        o.state = still ? "idle" : "run";
    } else {
        double vy = p->m_yVelocity * up;
        o.state = vy > 3 ? "jump" : vy < -3 ? "fall" : "peak";
    }
    return o;
}

void PlayAs::reset() { m_state.clear(); m_time = 0; }

// Devolve o desenho original do jogador
void PlayAs::restore(PlayerObject* p) {
    if (m_sprite) { m_sprite->removeFromParent(); m_sprite = nullptr; }
    if (m_hidMain && p->m_mainLayer) p->m_mainLayer->setVisible(true);
    if (m_hidIcon) {
        bool cube = !p->m_isBall && !p->m_isDart && !p->m_isRobot && !p->m_isSpider && !p->m_isSwing;
        if (cube) {
            if (p->m_iconSprite) p->m_iconSprite->setVisible(true);
            if (p->m_iconSpriteSecondary) p->m_iconSpriteSecondary->setVisible(true);
            if (p->m_iconGlow) p->m_iconGlow->setVisible(p->m_hasGlow);
        }
    }
    m_hidMain = m_hidIcon = false;
}

void PlayAs::update(PlayerObject* p, bool second, bool present, float dt) {
    if (!p) return;
    auto id = current(second);
    bool vehicle = p->m_isShip || p->m_isBird;
    bool cubeMode = !vehicle && !p->m_isBall && !p->m_isDart && !p->m_isRobot && !p->m_isSpider && !p->m_isSwing;
    auto mod = Mod::get();
    if (id.empty() || !present || (!cubeMode && !mod->getSettingValue<bool>("veiculos"))) { restore(p); return; }

    auto parent = p->getParent();
    if (!parent) return;
    if (!m_sprite || m_sprite->umaId() != id) {
        if (m_sprite) m_sprite->removeFromParent();
        m_sprite = UmaSprite::create(id);
        if (!m_sprite) { restore(p); return; }
        m_sprite->setID(second ? "uma-player-2"_spr : "uma-player-1"_spr);
    }
    if (m_sprite->getParent() != parent) {
        m_sprite->removeFromParentAndCleanup(false);
        parent->addChild(m_sprite, p->getZOrder());
    }

    // Esconde o cubo (e só o cubo, quando ele está dentro de um veículo)
    bool keepCube = mod->getSettingValue<bool>("hitbox-guia") && !vehicle;
    if (p->m_mainLayer) {
        if (vehicle || keepCube) {
            if (m_hidMain) p->m_mainLayer->setVisible(true);
            m_hidMain = false;
        } else {
            p->m_mainLayer->setVisible(false);
            m_hidMain = true;
        }
    }
    if (vehicle) {
        for (auto s : {p->m_iconSprite, p->m_iconSpriteSecondary, p->m_iconSpriteWhitener, p->m_iconGlow})
            if (s) s->setVisible(false);
        m_hidIcon = true;
    } else if (keepCube && m_hidIcon) {
        if (p->m_iconSprite) p->m_iconSprite->setVisible(cubeMode);
        if (p->m_iconSpriteSecondary) p->m_iconSpriteSecondary->setVisible(cubeMode);
        if (p->m_iconGlow) p->m_iconGlow->setVisible(cubeMode && p->m_hasGlow);
        m_hidIcon = false;
    }

    Pose o;
    if (p->m_isDead) {
        // Fica onde caiu e some aos poucos
        o = m_last;
        o.centered = false; o.behind = false;
        o.rotation = 0;
        if (m_last.centered) o.pos.y -= 15.f * (o.flipY ? -1 : 1);
        o.state = m_state == "death" || (m_state == "hurt" && m_time > .25f) ? "death" : "hurt";
    } else {
        o = poseFor(p);
        m_last = o;
    }
    if (o.state != m_state) { m_state = o.state; m_time = 0; }
    else m_time += dt;

    // O jogo pode esconder o jogador (gatilho Hide, fim de fase): a Uma acompanha
    m_sprite->setVisible(p->m_isDead || (p->isVisible() && !p->m_isHidden));
    m_sprite->setOpacity(p->m_isDead && o.state == "death" ? static_cast<GLubyte>(255 * std::clamp(1.4f - m_time * 1.4f, 0.f, 1.f)) : 255);
    int z = p->getZOrder() - (o.behind ? 1 : 0);
    if (m_sprite->getZOrder() != z) parent->reorderChild(m_sprite, z);

    m_sprite->pose(o.state, m_time, o.centered);
    m_sprite->fit(static_cast<float>(mod->getSettingValue<double>("altura")) * o.scale, o.flipX, o.flipY);
    m_sprite->setPosition(o.pos);
    m_sprite->setRotation(o.rotation);
}
