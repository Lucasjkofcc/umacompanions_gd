// Roteiro de teste automático. Só entra no build com UMA_TEST=1 ./build.sh; nunca vai para o pacote instalado.
#include "../src/Menu.hpp"
#include "../src/Story.hpp"
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/modify/PlayLayer.hpp>
using namespace geode::prelude;

static bool s_noclip = true;
static void shot(std::string const& name) {
    auto win = CCDirector::sharedDirector()->getWinSize();
    auto rt = CCRenderTexture::create(static_cast<int>(win.width), static_cast<int>(win.height), kCCTexture2DPixelFormat_RGBA8888, 0x88F0);
    rt->beginWithClear(0, 0, 0, 1);
    CCDirector::sharedDirector()->getRunningScene()->visit();
    rt->end();
    auto img = rt->newCCImage(true);
    auto path = (Mod::get()->getSaveDir() / (name + ".png")).string();
    img->saveToFile(path.c_str(), false);
    img->release();
    if (auto pl = PlayLayer::get()) if (auto p = pl->m_player1) {
        auto u = static_cast<CCSprite*>(p->getParent()->getChildByID("uma-player-1"_spr));
        log::info("INFO {} pos={} noChao={} vis={} hid={} main={} cam={} | uma={} pos={} vis={} op={}", name, p->getPosition(), p->m_isOnGround, p->isVisible(), p->m_isHidden,
            p->m_mainLayer->isVisible(), pl->m_gameState.m_cameraPosition, u != nullptr, u ? u->getPosition() : CCPoint{}, u && u->isVisible(), u ? u->getOpacity() : 0);
    }
}

class Driver : public CCNode {
public:
    int step = 0; float wait = 3; Ref<DialoguePopup> m_dlg; float m_next = 0;
    template <class T> static T* find() {
        for (auto n : CCArrayExt<CCNode*>(CCDirector::sharedDirector()->getRunningScene()->getChildren())) if (auto t = typeinfo_cast<T*>(n)) return t;
        return nullptr;
    }
    static void press(CCNode* popup, char const* id) {
        if (auto b = popup->querySelector(id)) static_cast<CCMenuItem*>(b)->activate(); else log::error("botao {} ausente", id);
    }
    static Driver* create() { auto d = new Driver(); d->init(); d->autorelease(); return d; }
    static void load(std::string const& data) {
        auto lvl = GJGameLevel::create(); lvl->m_levelName = "Teste"; lvl->m_levelType = GJLevelType::Editor;
        if (data.starts_with("kA22,1")) lvl->m_levelLength = 5;
        lvl->m_levelString = ZipUtils::compressString(data, false, 0, 0);
        CCDirector::sharedDirector()->replaceScene(PlayLayer::scene(lvl, false));
    }
    void tick(float dt) {
        if ((wait -= dt) > 0) return;
        auto pl = PlayLayer::get();
        auto p = pl ? pl->m_player1 : nullptr;
        switch (step++) {
            case 0: shot("30-prologo"); if (auto d = find<DialoguePopup>()) { press(d, "next"_spr); press(d, "next"_spr); } else log::error("sem prologo"); wait = .5f; break;
            case 1: shot("31-prologo3"); { auto d = find<DialoguePopup>(); for (int i = 0; i < 9 && d; i++) press(d, "next"_spr); } wait = .5f; break;
            case 2: log::info("PROLOGO lido={} fechou={}", Story::read(loreEntries()[0]), !find<DialoguePopup>()); Story::addDistance("teio", 2900); if (auto u = UmaPopup::create()) { u->show();
                auto v = [] { return Mod::get()->getSettingValue<bool>("seguir"); };
                bool a = v(); press(u, "follow"_spr); bool b = v(); press(u, "follow"_spr); log::info("SEGUIR padrao={} clique={} clique2={}", a, b, v()); } wait = .8f; break;
            case 3: shot("32-janela"); if (auto p = StoryPopup::create()) static_cast<FLAlertLayer*>(p)->show(); wait = .8f; break;
            case 4: shot("33-lista"); for (auto& e : loreEntries()) if (e.key == "mem-golshi" || e.key == "mem-tachyon") for (size_t i = 0; i < 1; i++) { m_dlg = DialoguePopup::create(e); static_cast<FLAlertLayer*>(m_dlg.data())->show(); } wait = .6f; break;
            case 5: press(m_dlg, "next"_spr); press(m_dlg, "next"_spr); wait = .4f; break;
            case 6: shot("34-fala-longa"); PlayAs::choose(false, "teio"); Mod::get()->setSettingValue<bool>("seguir", false); load("kA22,0;1,286,2,900,3,15;1,1,2,9000,3,15;"); wait = 3.3f; break;
            case 7: shot("35-sem-seguir"); Mod::get()->setSettingValue<bool>("seguir", true); wait = 1; break;
            case 8: shot("36-seguindo-dual"); wait = 1.5f; break;
            case 9: log::info("DIST teio={} total={}", Story::distance("teio"), Story::distance("")); s_noclip = false; pl->destroyPlayer(p, nullptr); s_noclip = true; wait = 1.7f; break;
            case 10: wait = .7f; break;
            case 11: shot("37-aviso"); log::info("AVISO na tela={}", OverlayManager::get()->getChildrenCount()); load("kA22,0;1,1,2,700,3,15;"); m_next = 40; break;
            case 12: if (!pl->m_hasCompletedLevel && (m_next -= .1f) > 0) { step--; wait = .02f; return; } wait = 1.f; break;
            case 13: shot("38-fim"); log::info("FIM completou={}", pl->m_hasCompletedLevel); wait = .3f; break;
            case 14: pl->onQuit(); wait = 1.5f; break;
            case 15: (void)Mod::get()->saveData(); if (auto q = StoryPopup::create()) static_cast<FLAlertLayer*>(q)->show(); wait = .8f; break;
            case 16: shot("39-lista-depois"); wait = .3f; break;
            default: log::info("TESTE OK"); this->unscheduleAllSelectors(); game::exit(false);
        }
    }
};

class $modify(MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        static bool once = false;
        if (!once) {
            once = true;
            auto d = Driver::create(); d->retain();
            CCDirector::sharedDirector()->getScheduler()->scheduleSelector(schedule_selector(Driver::tick), d, 0, false);
        }
        return true;
    }
};
class $modify(PlayLayer) {
    void destroyPlayer(PlayerObject* p, GameObject* o) {
        if (s_noclip && o != m_anticheatSpike) return;
        PlayLayer::destroyPlayer(p, o);
    }
};
