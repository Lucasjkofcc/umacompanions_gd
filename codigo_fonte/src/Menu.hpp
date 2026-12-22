#pragma once
#include "PlayAs.hpp"

// Janela "Jogar como", aberta pelo menu de pausa e pela tela de ícones
class UmaPopup : public geode::Popup {
public:
    static UmaPopup* create();
protected:
    bool init();
    void build();
    void onPick(cocos2d::CCObject* sender);
    void onPlayer(cocos2d::CCObject*);
    void onFollow(cocos2d::CCObject*);
    void onStory(cocos2d::CCObject*);
    void onSettings(cocos2d::CCObject*);
    void onClose(cocos2d::CCObject*) override;
    void tick(float dt);

    bool m_second = false;
    float m_time = 0;
    cocos2d::CCMenu* m_grid = nullptr;
    cocos2d::CCLabelBMFont* m_name = nullptr;
    ButtonSprite* m_playerSpr = nullptr;
    cocos2d::CCNode* m_badge = nullptr;
    std::vector<UmaSprite*> m_sprites;
};

// Botão com a Uma escolhida
cocos2d::CCNode* umaButtonSprite();
