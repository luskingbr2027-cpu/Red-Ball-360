# Guia de Build - Red Ball 360

## Conteudo Montado
- Estruturas, estados e configuracoes em `include/game_types.h`.
- Fisica de movimento, rolagem, pulo, caixas empurraveis e plataformas moveis em `src/physics.cpp`.
- Inimigos com patrulha, movimento em plataforma e perseguicao em `src/enemies.cpp`.
- Chefes de fim de mundo com padroes e janelas de vulnerabilidade em `src/bosses.cpp`.
- Gerador de mundos (Campo Verde, Fabrica e Montanhas) e fases (1 a 10 por mundo, com chefe na fase 10) em `src/levels.cpp`.
- Salvamento offline de progresso, moedas, estrelas e volumes em `src/save.cpp`.
- Navegacao de telas e menus em `src/menu.cpp` e audio em `src/audio.cpp`.
- **Nota:** Nenhum `default.xex` foi compilado ou testado neste ambiente por ausencia da toolchain `powerpc-xsdk-elf` e do SDK `xsdk`.

## Compilacao de Teste Local
```bash
cmake -S . -B build_sim
cmake --build build_sim
./build_sim/red_ball_360_sim
```
