#pragma once
#include "Art.hpp"
#include "Lore.hpp"

// Progresso da história: metros corridos no total e com cada Uma, e o que já foi lido (saved.json do Geode)
namespace Story {
    void addDistance(std::string const& uma, float meters); // acumula na memória
    void flush();                                           // grava e avisa o que foi liberado
    float distance(std::string const& uma);                 // "" = total
    bool unlocked(LoreEntry const& e);
    bool read(LoreEntry const& e);
    void markRead(LoreEntry const& e);
    int unread();
    std::string hint(LoreEntry const& e);                   // sem acentos
}

// Diálogo: retrato, nome e texto, uma fala por vez
class DialoguePopup : public geode::Popup {
public:
    static DialoguePopup* create(LoreEntry const& entry, geode::Function<void()> onDone = nullptr);
protected:
    bool init(LoreEntry const& entry);
    void show(size_t i);
    void onNext(cocos2d::CCObject*);
    void onClose(cocos2d::CCObject*) override;
    void tick(float dt);

    LoreEntry const* m_entry = nullptr;
    geode::Function<void()> m_done;
    size_t m_index = 0;
    float m_time = 0;
    cocos2d::CCNode* m_page = nullptr;
    UmaSprite* m_face = nullptr;
    ButtonSprite* m_nextSpr = nullptr;
};

// Lista de capítulos e memórias
class StoryPopup : public geode::Popup {
public:
    static StoryPopup* create();
protected:
    bool init();
    void build();
    void onEntry(cocos2d::CCObject* sender);
    geode::ScrollLayer* m_scroll = nullptr;
};
