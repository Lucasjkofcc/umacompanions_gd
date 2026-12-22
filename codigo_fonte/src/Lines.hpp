#pragma once
#include <string>
#include <vector>
#include <Geode/Geode.hpp>

struct CompanionDef {
    std::string id, name, setting;
    cocos2d::ccColor3B color;
    std::vector<char const*> idle, hurt, revive, best, victory;
};
std::vector<CompanionDef> const& companionDefs();
