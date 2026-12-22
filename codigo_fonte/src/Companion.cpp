#include "Companion.hpp"
using namespace geode::prelude;

static constexpr float FIRST = 48.f, GAP = 34.f, SCALE = .88f;

static char const* pick(std::vector<char const*> const& v) { return v[static_cast<size_t>(rand()) % v.size()]; }
static float frand(float a, float b) { return a + (b - a) * (rand() / static_cast<float>(RAND_MAX)); }

// Cria/remove conforme a configuração; quem você está controlando sai do grupo
void Companions::sync(CCNode* parent, int z) {
    auto playing = PlayAs::current(false);
    bool follow = Mod::get()->getSettingValue<bool>("seguir");
    for (auto& d : companionDefs()) {
        bool want = follow && Mod::get()->getSettingValue<bool>(d.setting) && playing != d.id;
        auto it = std::find_if(m_list.begin(), m_list.end(), [&](One& c) { return c.def == &d; });
        if (want && it == m_list.end()) {
            One c;
            c.def = &d;
            c.sprite = UmaSprite::create(d.id);
            if (!c.sprite) continue;
            c.sprite->setVisible(false);
            parent->addChild(c.sprite, z);
            m_list.push_back(std::move(c));
        } else if (!want && it != m_list.end()) {
            it->sprite->removeFromParent();
            if (it->bubble) it->bubble->removeFromParent();
            m_list.erase(it);
        }
    }
}

void Companions::update(PlayerObject* p, float dt) {
    auto parent = p ? p->getParent() : nullptr;
    if (!parent) return;
    sync(parent, p->getZOrder() - 2);
    if (m_list.empty()) { m_trail.clear(); return; }

    // ---- rastro do jogador ----
    if (!p->m_isDead) {
        Pose o = PlayAs::poseFor(p);
        if (p->m_isShip || p->m_isBird) { // sem veículo próprio: voam
            o.state = "dash"; o.centered = true; o.pos = p->getPosition(); o.scale /= .75f; o.behind = false;
        }
        auto pos = p->getPosition();
        float step = p->m_isSideways ? std::abs(pos.y - m_lastPos.y) : std::abs(pos.x - m_lastPos.x);
        if (m_trail.empty() || pos.getDistance(m_lastPos) > 150.f + 1200.f * dt) { // começo ou teleporte (engasgo do jogo não conta)
            m_trail.clear();
            m_trail.push_back({0, o});
            m_lastPos = pos;
        } else if (step >= 1.f) {
            m_trail.push_back({m_trail.back().s + step, o});
            m_lastPos = pos;
            m_still = 0;
        } else {
            m_still += dt;
        }
        while (m_trail.size() > 2 && m_trail.back().s - m_trail[1].s > FIRST + GAP * 4) m_trail.pop_front();
    }
    if (m_trail.empty()) return;

    float height = static_cast<float>(Mod::get()->getSettingValue<double>("altura")) * SCALE;
    bool waiting = m_still > .12f && !p->m_isDead;
    float head = m_trail.back().s;

    for (size_t i = 0; i < m_list.size(); i++) {
        auto& c = m_list[i];
        float want = head - (FIRST + GAP * i);
        auto it = std::lower_bound(m_trail.begin(), m_trail.end(), want, [](Step const& a, float s) { return a.s < s; });
        // Ainda não há caminho suficiente (começo da fase): aparece quando houver
        bool ready = it != m_trail.end() && want >= m_trail.front().s;
        c.sprite->setVisible(ready);
        if (!ready) { if (c.bubble) c.bubble->setVisible(false); continue; }

        Pose o = it->pose;
        bool ground = o.state == "run" || o.state == "idle";
        if (o.state == "idle" && !waiting) o.state = "run";
        if (waiting && !o.centered) {
            // Jogador parado (plataforma): se ela parou no meio de um pulo, desce até o chão dele
            if (!ground && p->m_isOnGround) {
                float target = p->getPositionY() - 15.f * (p->m_isUpsideDown ? -1 : 1);
                if (!c.hasY) { c.y = o.pos.y; c.hasY = true; }
                float d = 260.f * dt;
                c.y = std::abs(target - c.y) <= d ? target : c.y + (target > c.y ? d : -d);
                o.pos.y = c.y;
                o.state = c.y == target ? "idle" : "fall";
                // pousou: o resto do caminho dela passa a ser pelo chão, senão voltaria para o ar ao andar
                if (c.y == target)
                    for (auto j = it; j != m_trail.end(); ++j)
                        if (j->pose.state != "run" && j->pose.state != "idle") { j->pose.pos.y = target; j->pose.state = "run"; }
            } else if (ground) o.state = "idle";
            o.flipX = o.pos.x > p->getPositionX();
        } else c.hasY = false;
        if (m_cheer && !o.centered) o.state = "cheer";

        if (o.state != c.state) { c.state = o.state; c.time = 0; }
        else if (!p->m_isDead) c.time += dt;
        c.sprite->pose(o.state, c.time + i * .13f, o.centered);
        c.sprite->fit(height * o.scale, o.flipX, o.flipY);
        c.sprite->setRotation(o.rotation);
        c.sprite->setPosition(o.pos);

        if (c.bubble) {
            c.bubbleLeft -= dt;
            if (c.bubbleLeft <= 0) { c.bubble->removeFromParent(); c.bubble = nullptr; }
            else {
                c.bubble->setVisible(true);
                float y = o.centered ? height * .6f : (o.flipY ? 10.f : height * o.scale + 10.f);
                CCPoint at = o.pos + ccp(0, y);
                // não deixa o texto sair pela esquerda da tela
                float left = c.bubble->getParent()->convertToNodeSpace({6, 0}).x + c.bubble->getContentWidth() / 2;
                at.x = std::max(at.x, left);
                c.bubble->setPosition(at);
            }
        }
    }

    m_quiet -= dt;
    m_chatIn -= dt;
    if (m_chatIn <= 0 && !p->m_isDead) {
        m_chatIn = frand(25, 50);
        sayRandom(&CompanionDef::idle, 3.5f);
    }
}

void Companions::say(One& c, char const* line, float seconds) {
    auto parent = c.sprite->getParent();
    if (!parent) return;
    for (auto& o : m_list) // um balão por vez, para não embolar
        if (o.bubble) { o.bubble->removeFromParent(); o.bubble = nullptr; }
    auto node = CCNode::create();
    // mdFont tem acentos; as fontes do GD não
    auto label = CCLabelBMFont::create(fmt::format("{}: {}", c.def->name, line).c_str(), "geode.loader/mdFont.fnt");
    label->setScale(.5f);
    label->setColor(c.def->color);
    auto size = label->getScaledContentSize() + CCSize{12, 7};
    auto bg = CCScale9Sprite::create("square02b_001.png");
    bg->setScale(.25f);
    bg->setContentSize(size / .25f);
    bg->setColor({12, 12, 22});
    bg->setOpacity(190);
    node->setContentSize({size.width, 0});
    node->setAnchorPoint({.5f, 0});
    bg->setPosition({size.width / 2, 0});
    label->setPosition({size.width / 2, 0});
    node->addChild(bg);
    node->addChild(label);
    node->setVisible(false);
    parent->addChild(node, c.sprite->getZOrder() + 200);
    c.bubble = node;
    c.bubbleLeft = seconds;
}

void Companions::sayRandom(std::vector<char const*> CompanionDef::* list, float seconds) {
    if (m_list.empty() || !Mod::get()->getSettingValue<bool>("falas")) return;
    auto& c = m_list[static_cast<size_t>(rand()) % m_list.size()];
    say(c, pick(c.def->*list), seconds);
}

void Companions::onDeath() {
    if (m_quiet > 0 || rand() % 2) return; // morrer é comum no GD: nem sempre comenta
    m_quiet = 6;
    sayRandom(&CompanionDef::hurt, 2.f);
}

void Companions::onNewBest() { m_quiet = 6; sayRandom(&CompanionDef::best, 2.5f); }

void Companions::onComplete() { m_cheer = true; m_quiet = 10; sayRandom(&CompanionDef::victory, 5.f); }

void Companions::reset(bool died) {
    m_trail.clear();
    m_cheer = false;
    m_still = 0;
    for (auto& c : m_list) {
        c.sprite->setVisible(false);
        c.hasY = false;
        if (c.bubble) { c.bubble->removeFromParent(); c.bubble = nullptr; }
    }
    if (died && m_quiet <= 0 && rand() % 3 == 0) { m_quiet = 8; sayRandom(&CompanionDef::revive, 3.f); }
}
