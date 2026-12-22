#pragma once
#include "PlayAs.hpp"
#include "Lines.hpp"
#include <deque>

// Companheiras (opção "seguir", desligada por padrão): correm atrás do jogador refazendo o caminho dele.
class Companions {
public:
    void update(PlayerObject* p, float dt);
    void reset(bool died);   // nova tentativa
    void onDeath();
    void onNewBest();
    void onComplete();
private:
    struct One {
        CompanionDef const* def = nullptr;
        geode::Ref<UmaSprite> sprite;
        geode::Ref<cocos2d::CCNode> bubble;
        std::string state;
        float time = 0, bubbleLeft = 0, y = 0;
        bool hasY = false;
    };
    struct Step { float s; Pose pose; };

    void sync(cocos2d::CCNode* parent, int z);
    void say(One& c, char const* line, float seconds);
    void sayRandom(std::vector<char const*> CompanionDef::* list, float seconds);

    std::vector<One> m_list;
    std::deque<Step> m_trail;
    cocos2d::CCPoint m_lastPos;
    float m_still = 0, m_chatIn = 12, m_quiet = 0;
    bool m_cheer = false;
};
