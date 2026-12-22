#include "Art.hpp"
using namespace geode::prelude;

static std::vector<UmaInfo> s_roster;
static std::unordered_map<std::string, UmaSheet> s_sheets;

static void loadIndex() {
    static bool done = false;
    if (done) return;
    done = true;
    auto res = file::readJson(Mod::get()->getResourcesDir() / "umas.json");
    if (!res) {
        log::error("umas.json: {}", res.unwrapErr());
        return;
    }
    auto json = std::move(res).unwrap();
    for (auto& u : json) {
        UmaSheet s;
        s.id = u["id"].asString().unwrapOrDefault();
        s.name = u["name"].asString().unwrapOrDefault();
        s.cell = u["cell"].asInt().unwrapOr(64);
        s.cols = u["cols"].asInt().unwrapOr(1);
        s.base = u["base"].asInt().unwrapOr(0);
        s.height = u["height"].asInt().unwrapOr(50);
        s.pixel = u["pixel"].asBool().unwrapOr(true);
        for (auto& a : u["states"]) {
            Anim an;
            an.start = a["start"].asInt().unwrapOr(0);
            an.count = a["count"].asInt().unwrapOr(1);
            an.cx = a["cx"].asDouble().unwrapOr(s.cell / 2.0);
            an.cy = a["cy"].asDouble().unwrapOr(s.cell / 2.0);
            s.states[a.getKey().value_or("")] = an;
        }
        if (s.id.empty() || !s.states.contains("idle")) continue;
        s_roster.push_back({s.id, s.name});
        s_sheets[s.id] = std::move(s);
    }
    log::info("Uma Companions carregado! {} Umas. Urara~!", s_roster.size());
}

std::vector<UmaInfo> const& Art::roster() { loadIndex(); return s_roster; }

UmaSheet* Art::sheet(std::string const& id) {
    loadIndex();
    auto it = s_sheets.find(id);
    if (it == s_sheets.end()) return nullptr;
    auto& s = it->second;
    if (!s.tex) {
        auto file = fmt::format("{}/{}.png", Mod::get()->getID(), id);
        auto tex = CCTextureCache::sharedTextureCache()->addImage(file.c_str(), false);
        if (!tex) { log::error("Textura ausente: {}", file); return nullptr; }
        if (s.pixel) tex->setAliasTexParameters(); // pixel art nítida
        else tex->setAntiAliasTexParameters();
        s.tex = tex;
    }
    return &s;
}

std::pair<std::string, Anim> UmaSheet::find(std::string const& state) const {
    static std::unordered_map<std::string, std::string> const fallback = {
        {"death", "hurt"}, {"hurt", "peak"}, {"cheer", "jump"}, {"spin", "peak"}, {"ball", "spin"},
        {"peak", "jump"}, {"fall", "jump"}, {"jump", "run"}, {"dash", "run"}, {"sit", "idle"}, {"run", "idle"},
    };
    std::string s = state;
    for (int i = 0; i < 8; i++) {
        if (auto it = states.find(s); it != states.end()) return {s, it->second};
        auto f = fallback.find(s);
        if (f == fallback.end()) break;
        s = f->second;
    }
    return {"idle", states.at("idle")};
}

UmaSprite* UmaSprite::create(std::string const& id) {
    auto sheet = Art::sheet(id);
    if (!sheet) return nullptr;
    auto r = new UmaSprite();
    r->m_sheet = sheet;
    if (r->initWithTexture(sheet->tex)) {
        r->autorelease();
        r->pose("idle", 0);
        return r;
    }
    delete r;
    return nullptr;
}

void UmaSprite::pose(std::string const& state, float time, bool centered) {
    static std::unordered_map<std::string, float> const fps = {
        {"idle", 5.f}, {"run", 14.f}, {"dash", 16.f}, {"spin", 16.f}, {"cheer", 8.f}, {"hurt", 10.f}, {"death", 9.f},
    };
    auto [name, a] = m_sheet->find(state);
    auto f = fps.find(name);
    int n = std::max(0, static_cast<int>(time * (f == fps.end() ? 10.f : f->second)));
    bool once = name == "hurt" || name == "death";
    n = once ? std::min(n, a.count - 1) : n % a.count;
    // Uma sem quadro de pulo: usa a passada mais aberta da corrida
    if (name == "run" && state != "run") n = std::min(2, a.count - 1);

    int i = a.start + n;
    float csf = CCDirector::sharedDirector()->getContentScaleFactor(); // rect é em pontos; a folha, em pixels
    float c = m_sheet->cell / csf;
    this->setTextureRect({(i % m_sheet->cols) * c, (i / m_sheet->cols) * c, c, c});
    if (centered) this->setAnchorPoint({a.cx / m_sheet->cell, a.cy / m_sheet->cell});
    else this->setAnchorPoint({.5f, static_cast<float>(m_sheet->base) / m_sheet->cell});
}

void UmaSprite::fit(float worldHeight, bool flipX, bool flipY) {
    float csf = CCDirector::sharedDirector()->getContentScaleFactor();
    float s = worldHeight / (m_sheet->height / csf);
    // escala negativa (e não setFlip) para espelhar em torno da âncora
    this->setScaleX(flipX ? -s : s);
    this->setScaleY(flipY ? -s : s);
}
