#pragma once
#include "Art.hpp"
#include <Geode/binding/PlayerObject.hpp>

// O que a Uma está fazendo neste quadro
struct Pose {
    std::string state = "idle";
    cocos2d::CCPoint pos;    // pés, ou centro do corpo se centered
    float rotation = 0;
    float scale = 1;         // multiplica a altura configurada (mini, nave...)
    bool centered = false, flipX = false, flipY = false, behind = false;
};

// "Jogar como": o jogador continua lá (física, hitbox, rastro, partículas); só o desenho dele é escondido.
class PlayAs {
public:
    static std::string current(bool second);           // "" = cubo
    static void choose(bool second, std::string const& id);

    static Pose poseFor(PlayerObject* p);

    void update(PlayerObject* p, bool second, bool present, float dt);
    void reset();
private:
    void restore(PlayerObject* p);
    geode::Ref<UmaSprite> m_sprite;
    std::string m_state;
    float m_time = 0;
    bool m_hidMain = false, m_hidIcon = false;
    Pose m_last;
};
