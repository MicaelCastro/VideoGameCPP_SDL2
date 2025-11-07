/*
 ============================================================================
 Jogo: Bender’s Invasion!!!
 Autor: [Micael Castro]
 Descrição:

 Este jogo é um shoot 'em up 2D inspirado em jogos clássicos
 e ambientado no universo de Futurama. Abaixo estão
 os principais pontos implementados neste projeto:

 ✅ Estrutura do jogo:
 - Organização orientada a objetos (Player, Enemy, Bullet, Explosion)
 - Vetores para gerenciamento dinâmico de balas, inimigos e explosões

 ✅ Jogador:
 - Movimento com teclas W/A/S/D
 - Disparo com tecla Espaço
 - Textura personalizada (Planet Express Ship)
 - Detecção de colisão com inimigos e balas inimigas
 - Sistema de vidas representado por corações no HUD

 ✅ Inimigos:
 - Movimento horizontal com inversão nas bordas
 - Spawn automático com aumento progressivo da dificuldade
 - Disparo automático de balas para baixo
 - Textura personalizada (Bender)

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

 ============================================================================
*/
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_mixer.h>  // Biblioteca para efeitos sonoros
#include <vector>       // Biblioteca para armazenar dinamicamente listas como balas, inimigos e explosões.
#include <cmath>        // Biblioteca para operações matemáticas como round (arredondamento de float).
#include <algorithm>    // Biblioteca para funções como std::remove_if, que ajudam na remoção de elementos em vetores.
#include <iostream>     // Biblioteca para imprimir mensagens via console, útil para debug e pontuação.
#include <chrono>       // Biblioteca para medir tempo e controlar a progressão de dificuldade e spawns.
#include <cstdlib>      // Biblioteca para funções como std::rand(), que gera números aleatórios para spawn.

/* ============================================================
 Estrutura vetorial simples para posicionamento e movimentação
 ============================================================ */
struct MyVec2D {
    float x = 0.f, y = 0.f;
    MyVec2D operator+(const MyVec2D& o) const { return {x + o.x, y + o.y}; }
    MyVec2D operator*(float s)        const { return {x * s, y * s}; }
};

/* ============================================================
 Classe base abstrata para todos os objetos do jogo
 (jogador, inimigos, etc)
 ============================================================ */
class GameObject {
public:
    MyVec2D pos{0,0}, velocity{0,0}, speed{0,0}; // posição, vetor de movimento e velocidade
    virtual ~GameObject() = default;
    virtual void update(SDL_Window* win) = 0; // função para atualizar lógica do objeto
    virtual void draw(SDL_Renderer* renderer) = 0;   // função para desenhar objeto na tela

    // Retorna um retângulo representando a área do objeto (para colisão, por exemplo)
    SDL_Rect getRect(int w = 50,int h = 50) const {
        return {int(std::round(pos.x)), int(std::round(pos.y)), w, h};
    }
};

/* ============================================================
 Classe representando um inimigo do jogo
 ============================================================ */
class Enemy : public GameObject {
    static constexpr int size = 50;
    SDL_Texture* tex;  // textura usada para desenhar o inimigo, neste caso o Bender do Futurama
public:
    bool alive = true;
    int shootTimer = 0; // contador de tempo para decidir quando o inimigo dispara

    Enemy(int x,int y, SDL_Texture* t) : tex(t) {
        pos = {float(x), float(y)};
        velocity = {1,0};
        speed = {1,0};
    }

    void update(SDL_Window* win) override {
        int w, h; SDL_GetWindowSize(win, &w, &h); // obtém tamanho da janela
        // Move o inimigo horizontalmente e inverte a direção ao atingir as bordas
        pos = pos + (velocity * speed.x);
        if(pos.x <= 0) { pos.x = 0; velocity.x = 1; }
        if(pos.x + size >= w) { pos.x = float(w - size); velocity.x = -1; }
        shootTimer++; // incrementa o temporizador de disparo
    }

    void draw(SDL_Renderer* renderer) override {
        if(!alive) return; // não desenha se o inimigo estiver morto
        SDL_Rect dst{int(pos.x), int(pos.y), size, size};
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
    }

    SDL_Rect getHitbox() const { return getRect(size, size); } // retorna a área de colisão
    static int getSize() { return size; } // tamanho fixo do inimigo
};

/* ============================================================
 Classe representando uma bala (do jogador ou do inimigo)
 ============================================================ */
class Bullet {
    MyVec2D pos, velocity, speed;
    static constexpr int size = 10;
public:
    bool fromEnemy;  // se true, a bala foi disparada por um inimigo

    Bullet(float x,float y, bool fromEnemy_ = false) : fromEnemy(fromEnemy_) {
        pos = {x, y};
        velocity = {0.f, fromEnemy_ ? 1.f : -1.f}; // A bala sobe se for do jogador, desce se for do inimigo
        speed = {0, 6};
    }

    void update() { pos = pos + (velocity * speed.y); }

    void draw(SDL_Renderer* renderer) const {
        // Define a cor dependendo de quem disparou a bala
        SDL_Rect r{int(pos.x), int(pos.y), size, size};
        if(fromEnemy) SDL_SetRenderDrawColor(renderer, 255, 100, 0, 255); // laranja para inimigos
        else SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // amarelo para jogador
        SDL_RenderFillRect(renderer, &r);
    }

    SDL_Rect getRect() const { return {int(pos.x), int(pos.y), size, size}; }

    // Verifica se a bala saiu da tela
    bool offScreen(int h) const { return (pos.y + size < 0 || pos.y > h); }

    static int getSize() { return size; }
};

/* ============================================================
 Classe representando o jogador
 ============================================================ */
class Player : public GameObject {
    static constexpr int size = 50;
    SDL_Texture* tex; // textura usada para desenhar o jogador, neste caso a Planet Express Ship do Futurama
public:
    bool collided = false; // marca se colidiu nesse frame

    Player(int x, int y, SDL_Texture* t) : tex(t) {
        pos = {float(x), float(y)};
        speed = {3, 3};
    }

    void update(SDL_Window* win) override {
        // Lê as teclas pressionadas e ajusta o vetor de movimento
        const Uint8* state = SDL_GetKeyboardState(nullptr);
        velocity = {0, 0};
        if(state[SDL_SCANCODE_W]) velocity.y = -1;
        if(state[SDL_SCANCODE_S]) velocity.y = 1;
        if(state[SDL_SCANCODE_A]) velocity.x = -1;
        if(state[SDL_SCANCODE_D]) velocity.x = 1;

        // Aplica o movimento
        pos = pos + (velocity * speed.x);

        // Restringe movimento dentro da janela
        int w,h; SDL_GetWindowSize(win,&w,&h);
        if(pos.x < 0) pos.x = 0;
        if(pos.y < 0) pos.y = 0;
        if(pos.x + size > w) pos.x = float(w - size);
        if(pos.y + size > h) pos.y = float(h - size);
    }

    void draw(SDL_Renderer* renderer) override {
        SDL_Rect dst{int(pos.x), int(pos.y), size, size};
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
    }

    SDL_Rect getHitbox() const { return getRect(size, size); }
    static int getSize() { return size; }
};

/* ============================================================
 Função para desenhar um coração (representando uma vida) no HUD
 ============================================================ */
void drawHeart(SDL_Renderer* renderer, int x, int y, int size) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    int half = size / 2;
    int quarter = size / 4;

    // Cada retângulo do coração agora é uma variável separada
    SDL_Rect r;

    r = {x + quarter, y, quarter, quarter};
    SDL_RenderFillRect(renderer, &r);

    r = {x, y + quarter, quarter, quarter};
    SDL_RenderFillRect(renderer, &r);

    r = {x + half, y, quarter, quarter};
    SDL_RenderFillRect(renderer, &r);

    r = {x + half + quarter, y + quarter, quarter, quarter};
    SDL_RenderFillRect(renderer, &r);

    for(int i = 0; i < half + quarter; ++i) {
        int startX = x + i;
        int width = size - 2*i;
        if(width > 0){
            r = {startX, y + quarter + i, width, 1};
            SDL_RenderFillRect(renderer, &r);
        }
    }
}

/* ============================================================
 Classe para representar uma explosão visual animada
 ============================================================ */
struct Explosion {
    MyVec2D pos;
    int lifetime = 15; // duração da animação em frames
    int frame = 0;     // frame actual

    Explosion(float x, float y) : pos{x, y} {}

    bool isDone() const { return frame >= lifetime; }
    void update() { frame++; }

    void draw(SDL_Renderer* renderer) const {
        float progress = float(frame) / lifetime;
        int radius = int(10 + 40 * progress); // raio da explosão cresce ao longo do tempo
        Uint8 green = static_cast<Uint8>(200 * (1.f - progress));
        SDL_SetRenderDrawColor(renderer, 255, green, 0, 255); // animação de explosão em tons de laranja
        int size = radius * 2;
        SDL_Rect r = {int(pos.x - radius), int(pos.y - radius), size, size};
        SDL_RenderFillRect(renderer, &r);
    }
};

/* ============================================================
 Função principal
 ============================================================ */
int SDL_main(int, char**) {
    // Inicializa SDL (vídeo e áudio)
    if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0){
        std::cerr << "Erro ao inicializar SDL: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Inicializa SDL_image (PNG)
    if(IMG_Init(IMG_INIT_PNG) == 0){
        std::cerr << "Erro ao inicializar SDL_image: " << IMG_GetError() << std::endl;
        return 1;
    }

    // Cria janela 800x600 centralizada
    SDL_Window* window = SDL_CreateWindow("Bender’s Invasion!!!",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          800, 600, SDL_WINDOW_SHOWN);
    if(!window){
        std::cerr << "Erro ao criar janela: " << SDL_GetError() << std::endl;
        return 1;
    }

    // Cria renderer acelerado
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(!renderer){
        std::cerr << "Erro ao criar renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        return 1;
    }

    // ==================== Carrega texturas ====================
    SDL_Surface* tempSurface = nullptr;

    // Fundo
    tempSurface = IMG_Load("planet_express_building.png"); // Carrega imagem de fundo
    if(!tempSurface){
        std::cerr << "Erro ao carregar planet_express_building.png: " << IMG_GetError() << std::endl;
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }
    SDL_Texture* backgroundTex = SDL_CreateTextureFromSurface(renderer, tempSurface); // Cria textura
    SDL_FreeSurface(tempSurface); // Liberta superfície temporária
    if(!backgroundTex){
        std::cerr << "Erro ao criar textura do fundo: " << SDL_GetError() << std::endl;
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }

    // Inimigo
    tempSurface = IMG_Load("bender.png"); // Carrega imagem do inimigo
    if(!tempSurface){
        std::cerr << "Erro ao carregar bender.png: " << IMG_GetError() << std::endl;
        SDL_DestroyTexture(backgroundTex);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }
    SDL_Texture* enemyTex = SDL_CreateTextureFromSurface(renderer, tempSurface); // Cria textura inimigo
    SDL_FreeSurface(tempSurface); // Liberta superfície temporária
    if(!enemyTex){
        std::cerr << "Erro ao criar textura do inimigo: " << SDL_GetError() << std::endl;
        SDL_DestroyTexture(backgroundTex);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }

    // Jogador
    tempSurface = IMG_Load("planet-express-ship.png"); // Carrega imagem do jogador
    if(!tempSurface){
        std::cerr << "Erro ao carregar planet-express-ship.png: " << IMG_GetError() << std::endl;
        SDL_DestroyTexture(enemyTex);
        SDL_DestroyTexture(backgroundTex);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }
    SDL_Texture* playerTex = SDL_CreateTextureFromSurface(renderer, tempSurface); // Cria textura jogador
    SDL_FreeSurface(tempSurface); // Liberta superfície temporária
    if(!playerTex){
        std::cerr << "Erro ao criar textura do jogador: " << SDL_GetError() << std::endl;
        SDL_DestroyTexture(enemyTex);
        SDL_DestroyTexture(backgroundTex);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }

    // ==================== Inicializa áudio ====================
    if(Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0){ // Inicializa SDL_mixer
        std::cerr << "Erro ao inicializar SDL_mixer: " << Mix_GetError() << std::endl;
        SDL_DestroyTexture(playerTex);
        SDL_DestroyTexture(enemyTex);
        SDL_DestroyTexture(backgroundTex);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }

    Mix_Music* musicaFundo = Mix_LoadMUS("musica_de_fundo.ogg"); // Carrega música de fundo
    if(!musicaFundo){
        std::cerr << "Erro ao carregar musica_de_fundo.ogg: " << Mix_GetError() << std::endl;
        Mix_CloseAudio();
        SDL_DestroyTexture(playerTex);
        SDL_DestroyTexture(enemyTex);
        SDL_DestroyTexture(backgroundTex);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }
    Mix_PlayMusic(musicaFundo, -1); // Reproduz música em loop

    Mix_Chunk* somExplosao = Mix_LoadWAV("explosao.wav"); // Carrega efeito de explosão
    if(!somExplosao){
        std::cerr << "Erro ao carregar explosao.wav: " << Mix_GetError() << std::endl;
        Mix_FreeMusic(musicaFundo);
        Mix_CloseAudio();
        SDL_DestroyTexture(playerTex);
        SDL_DestroyTexture(enemyTex);
        SDL_DestroyTexture(backgroundTex);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        return 1;
    }
    Mix_VolumeChunk(somExplosao, 35); // Ajusta volume da explosão

    // ==================== Inicializa objetos ====================
    Player player(400, 500, playerTex); // Instancia jogador
    std::vector<Enemy> enemies{ Enemy(100,100,enemyTex), Enemy(300,150,enemyTex) }; // Inimigos iniciais
    std::vector<Bullet> bullets;       // Vetor de balas ativas
    std::vector<Explosion> explosions; // Vetor de explosões ativas

    int pontos = 0;   // Pontuação inicial
    int vidas = 3;    // Vidas do jogador
    bool spaceLast = false; // Estado anterior da tecla espaço
    const int frameDelayMs = 16; // Delay para ~60 FPS

    using clock = std::chrono::steady_clock;
    auto lastEnemySpawn = clock::now(); // Tempo do último spawn
    int difficultyLevel = 1; // Nível de dificuldade
    auto lastDifficultyIncrease = clock::now();
    const int difficultyIntervalMs = 10000; // Intervalo de aumento de dificuldade (10s)
    int enemyIntervalMs = 2000; // Intervalo inicial de spawn
    float enemySpeedMultiplier = 1.0f; // Multiplicador de velocidade inimiga

    // ==================== Loop principal ====================
    bool quit = false;
    SDL_Event e;
    while(!quit){
        // ==================== Eventos ====================
        while(SDL_PollEvent(&e)){
            if(e.type == SDL_QUIT) quit = true; // Fecha janela
        }

        int winW, winH;
        SDL_GetWindowSize(window, &winW, &winH); // Pega tamanho da janela

        // ==================== Disparo do jogador ====================
        const Uint8* keystates = SDL_GetKeyboardState(NULL);
        bool spaceNow = keystates[SDL_SCANCODE_SPACE];
        if(spaceNow && !spaceLast){ // Apenas quando a tecla for pressionada
            bullets.emplace_back(player.pos.x + Player::getSize()/2 - Bullet::getSize()/2,
                                 player.pos.y,
                                 false); // Bala do jogador
        }
        spaceLast = spaceNow;

        // ==================== Atualiza dificuldade ====================
        auto now = clock::now();
        int msSinceDifficulty = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastDifficultyIncrease).count();
        if(msSinceDifficulty >= difficultyIntervalMs){
            difficultyLevel++;
            lastDifficultyIncrease = now;
            enemySpeedMultiplier += 0.2f;
            enemyIntervalMs = std::max(500, enemyIntervalMs - 200);
            std::cout << "Nivel de dificuldade: " << difficultyLevel
                      << " | Velocidade inimiga: " << enemySpeedMultiplier
                      << " | Intervalo spawn: " << enemyIntervalMs << " ms\n";
        }

        // ==================== Spawn automático de inimigos ====================
        int msSinceSpawn = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastEnemySpawn).count();
        if(msSinceSpawn >= enemyIntervalMs){
            int randX = std::rand() % (winW - Enemy::getSize());
            enemies.emplace_back(randX, 0, enemyTex); // Spawn inimigo no topo
            lastEnemySpawn = now;
        }

        // ==================== Atualiza objetos ====================
        player.update(window); // Atualiza jogador
        for(auto& en : enemies) if(en.alive){ en.speed.x = enemySpeedMultiplier; en.update(window); }
        for(auto& b : bullets) b.update(); // Atualiza balas
        for(auto& ex : explosions) ex.update(); // Atualiza explosões
        explosions.erase(std::remove_if(explosions.begin(), explosions.end(),
                                        [](const Explosion& ex){ return ex.isDone(); }),
                         explosions.end()); // Remove explosões concluídas

        // ==================== Colisões ====================
        SDL_Rect pRect = player.getHitbox(); // Retângulo do jogador
        for(auto& en : enemies){
            if(!en.alive) continue;
            SDL_Rect eRect = en.getHitbox(); // Retângulo inimigo
            for(auto it = bullets.begin(); it != bullets.end(); ){
                SDL_Rect bRect = it->getRect(); // Retângulo bala
                if(it->fromEnemy){ // Bala inimiga
                    if(SDL_HasIntersection(&bRect, &pRect)){
                        player.collided = true;
                        vidas--;
                        explosions.emplace_back(player.pos.x + Player::getSize()/2, player.pos.y + Player::getSize()/2);
                        Mix_PlayChannel(-1, somExplosao, 0);
                        player.pos = {400.f, 500.f}; // Reinicia posição
                        it = bullets.erase(it); // Remove bala
                    } else ++it;
                } else { // Bala jogador
                    if(SDL_HasIntersection(&bRect, &eRect)){
                        en.alive = false;
                        pontos += 100;
                        std::cout << "Pontos: " << pontos << std::endl;
                        explosions.emplace_back(en.pos.x + Enemy::getSize()/2, en.pos.y + Enemy::getSize()/2);
                        Mix_PlayChannel(-1, somExplosao, 0);
                        it = bullets.erase(it);
                    } else ++it;
                }
            }
        }

        enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const Enemy& en){ return !en.alive; }), enemies.end());

        // Inimigos disparam
        for(auto& en : enemies){
            if(!en.alive) continue;
            if(en.shootTimer >= 120){
                bullets.emplace_back(en.pos.x + Enemy::getSize()/2, en.pos.y + Enemy::getSize(), true);
                en.shootTimer = 0;
            }
        }

        // Remove balas fora da tela
        bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                                     [winH](const Bullet& b){ return b.offScreen(winH); }),
                      bullets.end());

        // ==================== Render ====================
        SDL_SetRenderDrawColor(renderer, 0,0,0,255); // Limpa fundo preto
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, backgroundTex, nullptr, nullptr); // Desenha background

        for(auto& en : enemies) en.draw(renderer); // Desenha inimigos
        for(auto& b : bullets) b.draw(renderer); // Desenha balas
        for(auto& ex : explosions) ex.draw(renderer); // Desenha explosões
        player.draw(renderer); // Desenha jogador

        // HUD: corações representando vidas
        for(int i = 0; i < vidas; ++i) drawHeart(renderer, winW - (i+1)*40, 10, 30);

        SDL_RenderPresent(renderer); // Atualiza tela
        SDL_Delay(frameDelayMs); // Mantém FPS ~60

        // Fim de jogo
        if(vidas <= 0){
            std::cout << "Game Over! Pontos finais: " << pontos << std::endl;
            break;
        }
    }

    // ==================== Cleanup ====================
    Mix_FreeChunk(somExplosao);
    Mix_FreeMusic(musicaFundo);
    Mix_CloseAudio();

    SDL_DestroyTexture(playerTex);
    SDL_DestroyTexture(enemyTex);
    SDL_DestroyTexture(backgroundTex);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
