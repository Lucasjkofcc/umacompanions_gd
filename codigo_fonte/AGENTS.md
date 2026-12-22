# Uma Companions (Geometry Dash): notas de desenvolvimento
Textos em pt-BR. Mod Geode (C++), GD 2.2091 de Windows rodando por Proton.

| Caminho | O que é |
|---|---|
| `src/Art` | Lê `umas.json`, folhas de sprites, `UmaSprite` (pose, escala, âncora) |
| `src/PlayAs` | Esconde o desenho do jogador e põe a Uma; `poseFor` decide a pose por modo |
| `src/Companion`, `src/Lines` | Companheiras (opção `seguir`), balões e falas |
| `src/Lore` | Textos da história: capítulos, memórias e distância exigida |
| `src/Story` | Progresso, janela de diálogo, lista e prólogo no menu |
| `src/Menu` | Janela "Jogar como" e botões na pausa e na tela de ícones |
| `src/main` | Ganchos do `PlayLayer` |
| `art/render_3d.py` | (sem uso no mod) Modelo 3D (.blend) -> quadros |
| `art/import_pmx.py` | (sem uso no mod) Modelo MMD (.pmx) -> .blend |
| `art/pack_sheets.py` | Quadros -> `resources/umas/` |
| `test/autotest.cpp` | Roteiro automático com capturas (`UMA_TEST=1 ./build.sh`); não entra no pacote |

- `./build.sh` compila e copia para `../arquivos/geode/mods/`. Ferramentas em `~/.local/share/geode-toolchain`.
- Fontes do GD não têm acentos: texto com acento usa `geode.loader/mdFont.fnt`.
- Para testar fora da Steam, use uma cópia do jogo, `steam_appid.txt` e o Proton com o caminho completo do `.exe`.
