#include "Lines.hpp"

// Mesmas três companheiras do mod de Hollow Knight, com falas adaptadas ao Geometry Dash
std::vector<CompanionDef> const& companionDefs() {
    static std::vector<CompanionDef> const defs = {
        {"urara", "Urara", "comp-urara", {255, 153, 204},
            {"Urara~! Essa pista é cheia de espinho!", "Vamos correr mais! Mais! MAIS!", "Será que tem cenoura no fim da fase?",
             "Eu vou ganhar uma corrida um dia, você vai ver!", "Essa música dá vontade de pular!"},
            {"Ai! O espinho!", "Doeu até em mim!", "Uaaa! Cuidado!"},
            {"De novo! De novo!", "Caiu, mas levantou! Igualzinho à Urara!", "Ninguém desiste nessa corrida!"},
            {"Recorde! Recorde! Urara~!", "Você foi mais longe que nunca!"},
            {"GANHAMOS! Primeiro lugar! Urara~!", "Vitória! Isso merece uma cenoura gigante!"}},
        {"tachyon", "Tachyon", "comp-tachyon", {191, 255, 140},
            {"Fascinante... correr no ritmo da música melhora o rendimento.", "Ei, cobaia~ quer testar uma fórmula nova?",
             "Os limites da velocidade... preciso ver além deles!", "Um portal que inverte a gravidade? Quero uma amostra."},
            {"Impacto registrado. Anotado.", "Hm! Espinho: 1, cobaia: 0.", "Cuidado com o meu espécime!"},
            {"Fascinante! Você se recompôs de novo.", "Mais uma tentativa, mais um dado.", "Repetir é a base do método científico."},
            {"Novo recorde! Os dados não mentem.", "Resultado acima das projeções!"},
            {"Hahaha! Experimento concluído com sucesso!", "Excelente! Isso vai para a minha tese!"}},
        {"cafe", "Cafe", "comp-cafe", {242, 209, 102},
            {"...Café. Preciso de café.", "A Amiga está correndo bem na sua frente.", "Tachyon-san, pare de anotar.",
             "Não olhe agora... mas tem alguém nos seguindo. É só a Amiga."},
            {"...!", "A Amiga avisou.", "...Esse espinho não estava aí antes."},
            {"Bem-vindo de volta.", "A Amiga segurou a sua mão no caminho.", "Respire. Tome um café. De novo."},
            {"...Você foi mais longe. A Amiga sorriu.", "Recorde. Isso pede um café duplo."},
            {"A Amiga bateu palmas. Eu também.", "Vitória. ...Agora, café."}},
    };
    return defs;
}
