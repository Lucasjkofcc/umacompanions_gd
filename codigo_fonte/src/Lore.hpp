#pragma once
#include <string>
#include <vector>

struct LoreLine { std::string who, text; }; // who = id da Uma, "cubo" ou "" (narrador)

struct LoreEntry {
    std::string key, title;  // title sem acentos: aparece nas fontes do GD
    std::string uma;         // memória desta Uma ("" = capítulo da história principal)
    int meters;              // distância necessária (com a Uma, ou no total); -1 = todas as memórias
    std::vector<LoreLine> lines;
};
std::vector<LoreEntry> const& loreEntries();
