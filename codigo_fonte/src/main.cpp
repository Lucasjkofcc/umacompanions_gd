#include "Companion.hpp"
#include "Story.hpp"
#include <Geode/modify/PlayLayer.hpp>
using namespace geode::prelude;

class $modify(UmaPlayLayer, PlayLayer) {
    struct Fields {
        PlayAs p1, p2;
        Companions friends;
        CCPoint last;
        bool hasLast = false, died = false;
    };

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        auto f = m_fields.self();
        f->p1.update(m_player1, false, true, dt);
        f->p2.update(m_player2, true, m_gameState.m_isDualMode, dt);
        f->friends.update(m_player1, dt);

        // Distância para a história: 10 unidades = 1 m; teleporte não conta
        auto pos = m_player1->getPosition();
        if (f->hasLast && !m_player1->m_isDead) {
            float d = m_player1->m_isSideways ? std::abs(pos.y - f->last.y) : std::abs(pos.x - f->last.x);
            if (d < 150.f) Story::addDistance(PlayAs::current(false), d / 10.f);
        }
        f->last = pos;
        f->hasLast = true;
    }

    void destroyPlayer(PlayerObject* p, GameObject* o) {
        bool was = p && p->m_isDead;
        PlayLayer::destroyPlayer(p, o);
        // o jogo também chama isto sem matar (teste anti-trapaça no início)
        if (p && !was && p->m_isDead) {
            m_fields->died = true;
            m_fields->friends.onDeath();
        }
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        auto f = m_fields.self();
        f->p1.reset();
        f->p2.reset();
        f->friends.reset(f->died);
        f->hasLast = false;
        if (f->died) Story::flush();
        f->died = false;
    }

    void showNewBest(bool a, int b, int c, bool d, bool e, bool g) {
        PlayLayer::showNewBest(a, b, c, d, e, g);
        m_fields->friends.onNewBest();
    }

    void levelComplete() {
        PlayLayer::levelComplete();
        m_fields->friends.onComplete();
        Story::flush();
    }

    void onQuit() {
        Story::flush();
        PlayLayer::onQuit();
    }
};
