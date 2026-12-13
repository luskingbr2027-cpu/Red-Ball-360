# Guia de Build - Red Ball 360

## Estado Atual
- Código-fonte modular em C++17 organizado em `include/` e `src/`, junto com `CMakeLists.txt` e workflow `.github/workflows/build.yml`.
- **Limitação atual:** Nenhum `default.xex` foi compilado ou testado neste ambiente porque o toolchain `powerpc-xsdk-elf` e o SDK `xsdk` não estão presentes aqui.

## Teste Local de Simulação
```bash
cmake -S . -B build_sim
cmake --build build_sim
./build_sim/red_ball_360_sim
```

## Compilação para Xbox 360 RGH (`default.xex`)
Use um ambiente Debian 13 (Linux/WSL ou GitHub Actions) com `xenosworks/xsdk` (commit `9e6de98f6b5d737bce0fecd2864edae94bdd2637`), toolchain `powerpc-xsdk-elf-`, CMake e Ninja, gerando `build/default.xex` para execução no Aurora Dashboard / Xbox 360 RGH.
