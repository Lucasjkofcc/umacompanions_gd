#include "Story.hpp"
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/modify/MenuLayer.hpp>
using namespace geode::prelude;

static std::map<std::string, float> s_pending; // metros ainda não gravados

static std::string distKey(std::string const& uma) { return uma.empty() ? "dist-total" : "dist-" + uma; }

float Story::distance(std::string const& uma) {
    auto it = s_pending.find(uma);
    return static_cast<float>(Mod::get()->getSavedValue<double>(distKey(uma), 0.0)) + (it == s_pending.end() ? 0.f : it->second);
}

void Story::addDistance(std::string const& uma, float m) {
    if (uma.empty()) return; // correr como cubo não conta
    s_pending[""] += m;
    s_pending[uma] += m;
}

static bool memoriesDone() {
    for (auto& e : loreEntries()) if (!e.uma.empty() && !Story::unlocked(e)) return false;
    return true;
}

bool Story::unlocked(LoreEntry const& e) { return e.meters < 0 ? memoriesDone() : distance(e.uma) >= e.meters; }
bool Story::read(LoreEntry const& e) { return Mod::get()->getSavedValue<bool>("lido-" + e.key, false); }
void Story::markRead(LoreEntry const& e) { Mod::get()->setSavedValue<bool>("lido-" + e.key, true); }

int Story::unread() {
    int n = 0;
    for (auto& e : loreEntries()) n += unlocked(e) && !read(e);
    return n;
}

std::string Story::hint(LoreEntry const& e) {
    if (e.meters < 0) return "Libere as 11 memorias";
    int d = static_cast<int>(distance(e.uma));
    if (e.uma.empty()) return fmt::format("Corra {} / {} m com qualquer Uma", d, e.meters);
    auto s = Art::sheet(e.uma);
    return fmt::format("Corra {} / {} m com {}", d, e.meters, s ? s->name : e.uma);
}

void Story::flush() {
    if (s_pending.empty()) return;
    for (auto& [uma, m] : s_pending) {
        auto k = distKey(uma);
        Mod::get()->setSavedValue<double>(k, Mod::get()->getSavedValue<double>(k, 0.0) + m);
    }
    s_pending.clear();
    for (auto& e : loreEntries()) {
        auto k = "avisado-" + e.key;
        if (e.meters == 0 || !unlocked(e) || Mod::get()->getSavedValue<bool>(k, false)) continue;
        Mod::get()->setSavedValue<bool>(k, true);
        log::info("Historia liberada: {}", e.title);
        if (Mod::get()->getSettingValue<bool>("avisos"))
            Notification::create("Historia nova! " + e.title, NotificationIcon::Info, 2.5f)->show();
    }
}

// ---------- Diálogo ----------
static constexpr float DW = 400, DH = 170;

static ccColor3B colorOf(std::string const& id) {
    static std::unordered_map<std::string, ccColor3B> const c = {
        {"teio", {130, 190, 255}}, {"spe", {240, 160, 240}}, {"suzuka", {140, 235, 160}}, {"mcqueen", {205, 175, 255}},
        {"oguri", {200, 215, 235}}, {"golshi", {255, 140, 130}}, {"kitasan", {255, 200, 90}}, {"tachyon", {191, 255, 140}},
        {"cafe", {242, 209, 102}}, {"urara", {255, 153, 204}}, {"rice", {150, 160, 255}}, {"cubo", {150, 255, 90}},
    };
    auto it = c.find(id);
    return it == c.end() ? ccColor3B{205, 205, 230} : it->second;
}

DialoguePopup* DialoguePopup::create(LoreEntry const& e, geode::Function<void()> done) {
    auto r = new DialoguePopup();
    r->m_done = std::move(done);
    if (r->init(e)) { r->autorelease(); return r; }
    delete r;
    return nullptr;
}

bool DialoguePopup::init(LoreEntry const& e) {
    if (!Popup::init(DW, DH, "square01_001.png")) return false;
    m_entry = &e;
    this->setTitle(e.title, "goldFont.fnt", .55f, 16.f);
    if (float tw = m_title->getScaledContentWidth(); tw > DW - 70) m_title->setScale(m_title->getScale() * (DW - 70) / tw);
    m_nextSpr = ButtonSprite::create("Proximo", 70, true, "bigFont.fnt", "GJ_button_01.png", 24, .5f);
    auto b = CCMenuItemSpriteExtra::create(m_nextSpr, this, menu_selector(DialoguePopup::onNext));
    b->setPosition({DW - 58, 22});
    b->setID("next"_spr);
    m_buttonMenu->addChild(b);
    this->show(0);
    this->schedule(schedule_selector(DialoguePopup::tick));
    return true;
}

void DialoguePopup::show(size_t i) {
    m_index = i;
    if (m_page) m_page->removeFromParent();
    m_face = nullptr;
    m_page = CCNode::create();
    m_mainLayer->addChild(m_page);
    auto& l = m_entry->lines[i];
    float left = 24;
    std::string name;
    if (l.who == "cubo") {
        auto gm = GameManager::get();
        auto icon = SimplePlayer::create(gm->getPlayerFrame());
        icon->setColor(gm->colorForIdx(gm->getPlayerColor()));
        icon->setSecondColor(gm->colorForIdx(gm->getPlayerColor2()));
        icon->setScale(1.3f);
        icon->setPosition({58, 78});
        m_page->addChild(icon);
        name = "Cubo"; left = 104;
    } else if (auto s = UmaSprite::create(l.who)) {
        s->fit(76, false, false);
        s->setPosition({58, 40});
        m_page->addChild(s);
        m_face = s;
        name = Art::sheet(l.who)->name; left = 104;
    }
    if (!name.empty()) {
        auto n = CCLabelBMFont::create(name.c_str(), "geode.loader/mdFontB.fnt");
        n->setScale(.75f);
        n->setColor(colorOf(l.who));
        n->setAnchorPoint({0, .5f});
        n->setPosition({left, DH - 42});
        m_page->addChild(n);
    }
    constexpr float ts = .7f;
    // quebra de linha medida palavra por palavra: a do CCLabelBMFont passa da largura pedida
    auto t = CCLabelBMFont::create("", "geode.loader/mdFont.fnt");
    std::string text, line;
    for (auto& word : utils::string::split(l.text, " ")) {
        auto next = line.empty() ? word : line + " " + word;
        t->setString(next.c_str());
        if (!line.empty() && t->getContentWidth() * ts > DW - 24 - left) { text += line + "\n"; next = word; }
        line = next;
    }
    t->setString((text + line).c_str());
    t->setScale(ts);
    t->setAnchorPoint({0, 1});
    t->setPosition({left, name.empty() ? DH - 46 : DH - 54});
    if (l.who.empty()) t->setColor(colorOf(""));
    m_page->addChild(t);

    auto c = CCLabelBMFont::create(fmt::format("{}/{}", i + 1, m_entry->lines.size()).c_str(), "chatFont.fnt");
    c->setScale(.6f);
    c->setOpacity(130);
    c->setPosition({DW - 120, 22});
    m_page->addChild(c);
    m_nextSpr->setString(i + 1 < m_entry->lines.size() ? "Proximo" : "Fim");
}

void DialoguePopup::tick(float dt) {
    m_time += dt;
    if (m_face) m_face->pose("idle", m_time);
}

void DialoguePopup::onNext(CCObject* o) {
    if (m_index + 1 < m_entry->lines.size()) { this->show(m_index + 1); return; }
    this->onClose(o);
}

void DialoguePopup::onClose(CCObject* o) {
    Story::markRead(*m_entry); // fechar no meio também conta: dá para reler na lista
    auto done = std::move(m_done);
    Popup::onClose(o);
    if (done) done();
}

// ---------- Lista ----------
static constexpr float SW = 400, SH = 270, ROW = 36;

StoryPopup* StoryPopup::create() {
    auto r = new StoryPopup();
    if (r->init()) { r->autorelease(); return r; }
    delete r;
    return nullptr;
}

bool StoryPopup::init() {
    if (!Popup::init(SW, SH)) return false;
    this->setTitle("Historia");
    auto total = CCLabelBMFont::create(fmt::format("Distancia com as Umas: {} m", static_cast<int>(Story::distance(""))).c_str(), "goldFont.fnt");
    total->setScale(.45f);
    total->setPosition({SW / 2, 16});
    m_mainLayer->addChild(total);
    m_scroll = ScrollLayer::create({SW - 40, SH - 70});
    m_scroll->ignoreAnchorPointForPosition(false);
    m_scroll->setAnchorPoint({0, 0});
    m_scroll->setPosition({20, 30});
    m_mainLayer->addChild(m_scroll);
    build();
    m_scroll->moveToTop();
    return true;
}

void StoryPopup::build() {
    auto content = m_scroll->m_contentLayer;
    content->removeAllChildren();
    auto& all = loreEntries();
    float w = SW - 40, h = std::max(ROW * all.size(), SH - 70);
    content->setContentSize({w, h});
    auto menu = CCMenu::create();
    menu->setPosition({0, 0});
    menu->setContentSize({w, h});
    content->addChild(menu);
    for (size_t i = 0; i < all.size(); i++) {
        auto& e = all[i];
        bool open = Story::unlocked(e), isNew = open && !Story::read(e);
        auto row = CCNode::create();
        row->setContentSize({w - 4, ROW - 4});
        auto bg = CCScale9Sprite::create("square02b_001.png");
        bg->setScale(.35f);
        bg->setContentSize(row->getContentSize() / .35f);
        bg->setPosition(row->getContentSize() / 2);
        bg->setColor(isNew ? ccColor3B{70, 150, 80} : ccColor3B{0, 0, 0});
        bg->setOpacity(isNew ? 190 : 90);
        row->addChild(bg);
        if (auto s = UmaSprite::create(e.uma.empty() ? "tachyon" : e.uma)) {
            s->fit(26, false, false);
            s->setPosition({20, 3});
            if (!open) { s->setColor({0, 0, 0}); s->setOpacity(150); }
            row->addChild(s);
        }
        auto t = CCLabelBMFont::create(open ? e.title.c_str() : "???", "bigFont.fnt");
        t->setAnchorPoint({0, .5f});
        t->setPosition({42, open ? (ROW - 4) / 2 : 22});
        t->limitLabelWidth(w - (isNew ? 100 : 56), .42f, .1f);
        row->addChild(t);
        if (!open) {
            auto d = CCLabelBMFont::create(Story::hint(e).c_str(), "chatFont.fnt");
            d->setAnchorPoint({0, .5f});
            d->setPosition({42, 9});
            d->setScale(.55f);
            d->setOpacity(190);
            row->addChild(d);
        }
        if (isNew) {
            auto n = CCLabelBMFont::create("NOVO", "goldFont.fnt");
            n->setScale(.45f);
            n->setPosition({w - 30, (ROW - 4) / 2});
            row->addChild(n);
        }
        CCPoint at{w / 2, h - ROW * (i + .5f)};
        if (open) {
            auto b = CCMenuItemSpriteExtra::create(row, this, menu_selector(StoryPopup::onEntry));
            b->m_scaleMultiplier = 1.02f;
            b->setTag(static_cast<int>(i));
            b->setPosition(at);
            menu->addChild(b);
        } else {
            row->setAnchorPoint({.5f, .5f});
            row->setPosition(at);
            content->addChild(row);
        }
    }
    handleTouchPriority(this);
}

void StoryPopup::onEntry(CCObject* s) {
    auto& e = loreEntries()[static_cast<CCNode*>(s)->getTag()];
    if (auto d = DialoguePopup::create(e, [self = Ref(this)] { if (self->getParent()) self->build(); })) static_cast<FLAlertLayer*>(d)->show();
}

// Prólogo: uma vez, na primeira abertura do jogo com o mod
class $modify(UmaMenu, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        if (!Story::read(loreEntries().front()))
            this->runAction(CCSequence::create(CCDelayTime::create(1.f), CCCallFunc::create(this, callfunc_selector(UmaMenu::prologue)), nullptr));
        return true;
    }
    void prologue() {
        if (Story::read(loreEntries().front())) return;
        if (auto d = DialoguePopup::create(loreEntries().front())) static_cast<FLAlertLayer*>(d)->show();
    }
};
