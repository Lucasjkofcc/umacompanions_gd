#include "Menu.hpp"
#include "Story.hpp"
#include <Geode/ui/GeodeUI.hpp>
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
using namespace geode::prelude;

static constexpr float W = 440, H = 285;
static constexpr int COLS = 7;

UmaPopup* UmaPopup::create() {
    auto r = new UmaPopup();
    if (r->init()) { r->autorelease(); return r; }
    delete r;
    return nullptr;
}

bool UmaPopup::init() {
    if (!Popup::init(W, H)) return false;
    this->setTitle("Uma Companions - Jogar como");

    m_name = CCLabelBMFont::create("", "bigFont.fnt");
    m_name->setPosition({W / 2, 62});
    m_mainLayer->addChild(m_name);

    m_playerSpr = ButtonSprite::create("Jogador 1", 80, true, "bigFont.fnt", "GJ_button_04.png", 24, .5f);
    auto pl = CCMenuItemSpriteExtra::create(m_playerSpr, this, menu_selector(UmaPopup::onPlayer));
    pl->setPosition({62, 22});
    m_buttonMenu->addChild(pl);

    auto follow = CCMenuItemToggler::createWithStandardSprites(this, menu_selector(UmaPopup::onFollow), .6f);
    follow->toggle(Mod::get()->getSettingValue<bool>("seguir"));
    follow->setPosition({140, 22});
    follow->setID("follow"_spr);
    m_buttonMenu->addChild(follow);
    auto fl = CCLabelBMFont::create("Seguir", "bigFont.fnt");
    fl->setScale(.4f);
    fl->setAnchorPoint({0, .5f});
    fl->setPosition({156, 22});
    m_mainLayer->addChild(fl);

    auto hs = ButtonSprite::create("Historia", 90, true, "bigFont.fnt", "GJ_button_01.png", 24, .5f);
    auto hb = CCMenuItemSpriteExtra::create(hs, this, menu_selector(UmaPopup::onStory));
    hb->setPosition({W - 110, 22});
    m_buttonMenu->addChild(hb);
    m_badge = CCSprite::createWithSpriteFrameName("exMark_001.png"); // há história não lida
    m_badge->setScale(.5f);
    m_badge->setPosition({W - 58, 32});
    m_badge->setVisible(Story::unread() > 0);
    m_mainLayer->addChild(m_badge, 10);

    auto gear = CCSprite::createWithSpriteFrameName("GJ_optionsBtn_001.png");
    gear->setScale(.55f);
    auto st = CCMenuItemSpriteExtra::create(gear, this, menu_selector(UmaPopup::onSettings));
    st->setPosition({W - 26, 24});
    m_buttonMenu->addChild(st);

    build();
    this->schedule(schedule_selector(UmaPopup::tick));
    return true;
}

void UmaPopup::build() {
    if (m_grid) m_grid->removeFromParent();
    m_sprites.clear();
    m_grid = CCMenu::create();
    m_grid->setPosition({0, 0});
    m_mainLayer->addChild(m_grid);

    auto cur = PlayAs::current(m_second);
    std::vector<UmaInfo> all = {{"", "Cubo"}};
    for (auto& u : Art::roster()) all.push_back(u);

    int rows = (static_cast<int>(all.size()) + COLS - 1) / COLS;
    float cw = (W - 30) / COLS, ch = std::min(80.f, (H - 122) / rows);
    for (int i = 0; i < static_cast<int>(all.size()); i++) {
        auto& u = all[i];
        bool on = u.id == cur;
        auto cell = CCNode::create();
        cell->setContentSize({cw - 6, ch - 6});
        cell->setAnchorPoint({.5f, .5f});
        auto bg = CCScale9Sprite::create("square02b_001.png");
        bg->setScale(.4f);
        bg->setContentSize(cell->getContentSize() / .4f);
        bg->setColor(on ? ccColor3B{90, 190, 90} : ccColor3B{0, 0, 0});
        bg->setOpacity(on ? 200 : 90);
        bg->setPosition(cell->getContentSize() / 2);
        cell->addChild(bg);
        if (u.id.empty()) {
            auto gm = GameManager::get();
            auto icon = SimplePlayer::create(gm->getPlayerFrame());
            icon->setColor(gm->colorForIdx(gm->getPlayerColor()));
            icon->setSecondColor(gm->colorForIdx(gm->getPlayerColor2()));
            icon->setPosition(cell->getContentSize() / 2);
            cell->addChild(icon);
        } else if (auto s = UmaSprite::create(u.id)) {
            s->fit(ch - 16, false, false);
            s->setPosition({cell->getContentWidth() / 2, 4});
            cell->addChild(s);
            if (on) m_sprites.push_back(s); // a escolhida corre no lugar
        }
        auto btn = CCMenuItemSpriteExtra::create(cell, this, menu_selector(UmaPopup::onPick));
        btn->setUserObject(CCString::create(u.id));
        btn->setPosition({15 + cw * (i % COLS + .5f), H - 42 - ch * (i / COLS + .5f)});
        btn->m_scaleMultiplier = 1.1f;
        m_grid->addChild(btn);
        if (on) m_name->setString(u.name.c_str());
    }
    m_name->limitLabelWidth(200, .6f, .1f);
    m_playerSpr->setString(m_second ? "Jogador 2" : "Jogador 1");
    handleTouchPriority(this);
}

void UmaPopup::tick(float dt) {
    m_time += dt;
    for (auto s : m_sprites) s->pose("run", m_time);
}

void UmaPopup::onPick(CCObject* sender) {
    auto id = static_cast<CCString*>(static_cast<CCNode*>(sender)->getUserObject());
    PlayAs::choose(m_second, id->getCString());
    // o item clicado será apagado por build(): espera ele terminar o clique
    Loader::get()->queueInMainThread([self = Ref(this)] { if (self->getParent()) self->build(); });
}

void UmaPopup::onPlayer(CCObject*) { m_second = !m_second; build(); }
void UmaPopup::onFollow(CCObject* s) {
    // o botão muda depois deste aviso: o novo valor é o contrário do atual
    Mod::get()->setSettingValue<bool>("seguir", !static_cast<CCMenuItemToggler*>(s)->isToggled());
}
void UmaPopup::onStory(CCObject*) {
    m_badge->setVisible(false);
    if (auto p = StoryPopup::create()) static_cast<FLAlertLayer*>(p)->show();
}
void UmaPopup::onSettings(CCObject*) { openSettingsPopup(Mod::get(), false); }

static Ref<CCMenuItemSpriteExtra> s_opener; // botão que abriu, para atualizar a imagem ao fechar

void UmaPopup::onClose(CCObject* o) {
    if (s_opener) s_opener->setNormalImage(umaButtonSprite());
    s_opener = nullptr;
    Popup::onClose(o);
}

CCNode* umaButtonSprite() {
    auto bg = CircleButtonSprite::create(CCNode::create(), CircleBaseColor::Pink, CircleBaseSize::Medium);
    if (auto s = UmaSprite::create(PlayAs::current(false))) {
        s->fit(34, false, false);
        s->setPosition({bg->getContentWidth() / 2, bg->getContentHeight() / 2 - 17});
        bg->addChild(s, 5);
    } else {
        auto q = CCLabelBMFont::create("Uma", "bigFont.fnt");
        q->setScale(.4f);
        q->setPosition(bg->getContentSize() / 2);
        bg->addChild(q, 5);
    }
    return bg;
}

static void openFrom(CCObject* sender) {
    s_opener = static_cast<CCMenuItemSpriteExtra*>(sender);
    if (auto p = UmaPopup::create()) p->show();
}

class $modify(UmaPause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();
        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        menu->setID("uma-menu"_spr);
        auto btn = CCMenuItemSpriteExtra::create(umaButtonSprite(), this, menu_selector(UmaPause::onUma));
        auto win = CCDirector::sharedDirector()->getWinSize();
        btn->setPosition({win.width - 38, win.height / 2});
        menu->addChild(btn);
        this->addChild(menu, 20);
    }
    void onUma(CCObject* s) { openFrom(s); }
};

class $modify(UmaGarage, GJGarageLayer) {
    bool init() {
        if (!GJGarageLayer::init()) return false;
        auto menu = CCMenu::create();
        menu->setPosition({0, 0});
        menu->setID("uma-menu"_spr);
        auto btn = CCMenuItemSpriteExtra::create(umaButtonSprite(), this, menu_selector(UmaGarage::onUma));
        auto win = CCDirector::sharedDirector()->getWinSize();
        btn->setPosition({win.width / 2 + 95, win.height - 88});
        menu->addChild(btn);
        this->addChild(menu, 20);
        return true;
    }
    void onUma(CCObject* s) { openFrom(s); }
};
