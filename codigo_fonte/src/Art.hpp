#pragma once
#include <Geode/Geode.hpp>
#include <string>
#include <unordered_map>
#include <vector>

// Folha de sprites de uma Uma (resources/umas/<id>.png + entrada em umas.json).
struct Anim {
    int start = 0, count = 1;
    float cx = 0, cy = 0; // centro do corpo no quadro, em px a partir do canto inferior esquerdo
};

struct UmaSheet {
    std::string id, name;
    geode::Ref<cocos2d::CCTexture2D> tex;
    int cell = 64, cols = 1, base = 0, height = 50;
    bool pixel = true;
    std::unordered_map<std::string, Anim> states;

    // Animação pedida ou a mais parecida que existir
    std::pair<std::string, Anim> find(std::string const& state) const;
};

struct UmaInfo { std::string id, name; };

namespace Art {
    std::vector<UmaInfo> const& roster(); // na ordem do menu
    UmaSheet* sheet(std::string const& id); // nullptr se não existir
}

class UmaSprite : public cocos2d::CCSprite {
public:
    static UmaSprite* create(std::string const& id);
    // centered: âncora no corpo (bola, dash) em vez de nos pés.
    void pose(std::string const& state, float time, bool centered = false);
    // worldHeight = altura da Uma em pé.
    void fit(float worldHeight, bool flipX, bool flipY);
    std::string const& umaId() const { return m_sheet->id; }
protected:
    UmaSheet* m_sheet = nullptr;
};
