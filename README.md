# Video Game C++

## 🕹️ Sobre o Jogo:

Este jogo é um shoot 'em up 2D inspirado em jogos clássicos
e ambientado no universo de **Futurama**. Abaixo estão
 os principais pontos implementados neste projeto:

 ✅ Estrutura do jogo:
 - Organização orientada a objetos (Player, Enemy, Bullet, Explosion)
 - Vetores para gerenciamento dinâmico de balas, inimigos e explosões

 ✅ Jogador:
 - Movimento com teclas W/A/S/D
 - Disparo com tecla Espaço
 - Detecção de colisão com inimigos e balas inimigas
 - Sistema de vidas representado por corações no HUD

 ✅ Inimigos:
 - Movimento horizontal com inversão nas bordas
 - Spawn automático com aumento progressivo da dificuldade
 - Disparo automático de balas para baixo

 ✅ Balas:
 - Diferenciação entre balas do jogador e dos inimigos
 - Cores distintas para cada tipo de bala
 - Deteção de colisão e remoção ao sair da tela

 ✅ Explosões:
 - Animação visual com crescimento e mudança de cor
 - Geração de explosão ao atingir inimigo ou ser atingido

 ✅ Áudio:
 - Música de fundo (musica_de_fundo.ogg)
 - Efeito sonoro de explosão (explosao.wav) com volume ajustado

 ✅ HUD:
 - Exibição de corações representando vidas
 - Contador de pontos via console

 ✅ Dificuldade progressiva:
 - Aumento da velocidade e frequência de spawn dos inimigos a cada 10 segundosdddd, visível na console

 ✅ Encerramento:
 - Exibição de “Game Over” e pontuação final no console
 - Liberação adequada de todos os recursos (texturas, áudios)

---

🎥 Demonstração

Abaixo encontra a demonstração em vídeo do jogo em funcionamento.

### Demonstração do jogo
[🎬 **Ver vídeo da demonstração** (MP4)](Demo/demo.mp4)

---

## 🎨 Assets

Os seguintes ficheiros devem estar na mesma pasta do executável:

- `planet_express_building.png` → Fundo  
- `bender.png` → Inimigo  
- `planet-express-ship.png` → Jogador  
- `musica_de_fundo.ogg` → Música de fundo  
- `explosao.wav` → Efeito de explosão  

> ⚠️ **Aviso:** Estes assets são propriedade de terceiros. Este projeto é **apenas uma demo de curriculo**, não comercial e sem fins lucrativos.

---

## 🛠️ Tecnologias Usadas

Este projeto foi desenvolvido utilizando as seguintes tecnologias e bibliotecas:

- **C++ (C++11 ou superior)** – Linguagem principal do jogo  
- **SDL2** – Biblioteca para gráficos, janelas e eventos  
- **SDL2_image** – Carregamento de imagens em formato PNG  
- **SDL2_mixer** – Reprodução de música e efeitos sonoros  
- **Code::Blocks + MinGW** – IDE e compilador recomendados  
- **STL (Standard Template Library)** – Uso de vetores (`std::vector`) e algoritmos (`std::remove_if`) para gestão dinâmica de objetos  
- **Chrono (std::chrono)** – Controle de tempo para dificuldade progressiva e spawn de inimigos  
- **Matemática 2D** – Vetores, cálculos de movimento, colisões e animações de explosão

---

## 🛠️ Requisitos

- Windows / Linux / macOS  
- [SDL2](https://github.com/libsdl-org/SDL/releases/tag/release-2.32.6)  
- [SDL2_image](https://github.com/libsdl-org/SDL_image/releases/tag/release-2.8.8)  
- [SDL2_mixer](https://github.com/libsdl-org/SDL_mixer/releases/tag/release-2.8.1)  
- Code::Blocks + MinGW (opcional, mas recomendado)  
- Compilador C++ compatível com C++11 ou superior

---

## 💻 Compilar com Code::Blocks

1. Abrir o projeto `Video Game C++.cbp` no Code::Blocks.
2. Configurar **Build Options**:
   - **Search directories → Compiler:** adicionar `SDL2/include`, `SDL2_image/include`, `SDL2_mixer/include`  
   - **Search directories → Linker:** adicionar `SDL2/lib`, `SDL2_image/lib`, `SDL2_mixer/lib`  
   - **Linker settings:** adicionar `SDL2`, `SDL2main`, `SDL2_image`, `SDL2_mixer`
3. Build & Run (F9).

---

## 🎮 Como Jogar

- **Movimento:** W (cima), A (esquerda), S (baixo), D (direita)  
- **Disparo:** Tecla Espaço  
- **Objetivo:** Destruir os inimigos e sobreviver o máximo possível  
- **Pontuação:** Cada inimigo destruído dá 100 pontos, visível no console  
- **Vidas:** Representadas por corações no canto superior direito da tela  
- **Dificuldade:** Aumenta a cada 10 segundos, com inimigos mais rápidos e spawn mais frequente  
- **Fim de jogo:** Quando todas as vidas forem perdidas, aparece "Game Over" no console