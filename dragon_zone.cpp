#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <ctime>
#include <string>
#include <algorithm>

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;
const int FPS = 60;
const int FRAME_DELAY = 1000 / FPS;

// Dragon type stats
struct DragonType {
    std::string name;
    float speed;
    int fireRate;
    float projectileSpeed;
    int maxHealth;
    SDL_Color color;
    SDL_Color projectileColor;
};

// Game entities
class Vector2 {
public:
    float x, y;
    Vector2(float x = 0, float y = 0) : x(x), y(y) {}
    
    float length() const {
        return std::sqrt(x * x + y * y);
    }
    
    Vector2 normalize() const {
        float len = length();
        if (len > 0) return Vector2(x / len, y / len);
        return Vector2(0, 0);
    }
};

class Particle {
public:
    Vector2 pos;
    Vector2 vel;
    SDL_Color color;
    int life;
    int maxLife;
    float radius;
    
    Particle(float x, float y, float vx, float vy, SDL_Color col)
        : pos(x, y), vel(vx, vy), color(col), life(30), maxLife(30), radius(3) {}
    
    void update() {
        pos.x += vel.x;
        pos.y += vel.y;
        life--;
    }
    
    bool isDead() const { return life <= 0; }
    
    void draw(SDL_Renderer* renderer) {
        Uint8 alpha = (Uint8)((float)life / maxLife * 255);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, alpha);
        
        for (int w = 0; w < radius * 2; w++) {
            for (int h = 0; h < radius * 2; h++) {
                int dx = radius - w;
                int dy = radius - h;
                if ((dx*dx + dy*dy) <= (radius * radius)) {
                    SDL_RenderDrawPoint(renderer, pos.x + dx, pos.y + dy);
                }
            }
        }
    }
};

class Projectile {
public:
    Vector2 pos;
    Vector2 vel;
    SDL_Color color;
    bool friendly;
    float radius;
    
    Projectile(float x, float y, float vx, float vy, SDL_Color col, bool friendly = true)
        : pos(x, y), vel(vx, vy), color(col), friendly(friendly), radius(5) {}
    
    void update() {
        pos.x += vel.x;
        pos.y += vel.y;
    }
    
    bool isOffScreen() const {
        return pos.x < 0 || pos.x > SCREEN_WIDTH || pos.y < 0 || pos.y > SCREEN_HEIGHT;
    }
    
    void draw(SDL_Renderer* renderer) {
        // Draw glow
        for (int i = 0; i < 3; i++) {
            SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 50);
            for (int w = 0; w < (radius + i * 3) * 2; w++) {
                for (int h = 0; h < (radius + i * 3) * 2; h++) {
                    int dx = (radius + i * 3) - w;
                    int dy = (radius + i * 3) - h;
                    if ((dx*dx + dy*dy) <= ((radius + i * 3) * (radius + i * 3))) {
                        SDL_RenderDrawPoint(renderer, pos.x + dx, pos.y + dy);
                    }
                }
            }
        }
        
        // Draw core
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
        for (int w = 0; w < radius * 2; w++) {
            for (int h = 0; h < radius * 2; h++) {
                int dx = radius - w;
                int dy = radius - h;
                if ((dx*dx + dy*dy) <= (radius * radius)) {
                    SDL_RenderDrawPoint(renderer, pos.x + dx, pos.y + dy);
                }
            }
        }
    }
};

class Enemy {
public:
    Vector2 pos;
    float width, height;
    float speed;
    int health;
    int maxHealth;
    Uint32 lastFire;
    int fireRate;
    SDL_Color color;
    int type;
    
    Enemy(int wave) : pos(rand() % (SCREEN_WIDTH - 60) + 30, -50), 
                      width(40), height(40),
                      speed(1.0f + (rand() % 100) / 50.0f),
                      health(20 + wave * 5), maxHealth(20 + wave * 5),
                      lastFire(SDL_GetTicks()), fireRate(2000),
                      type(rand() % 4) {
        SDL_Color colors[] = {
            {244, 67, 54, 255},   // Red
            {156, 39, 176, 255},  // Purple
            {33, 150, 243, 255},  // Blue
            {76, 175, 80, 255}    // Green
        };
        color = colors[type];
    }
    
    void update() {
        pos.y += speed;
    }
    
    bool isOffScreen() const {
        return pos.y > SCREEN_HEIGHT + 50;
    }
    
    bool takeDamage(int amount) {
        health -= amount;
        return health <= 0;
    }
    
    void draw(SDL_Renderer* renderer, TTF_Font* font) {
        // Draw enemy shape (triangle pointing down)
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
        
        // Simple triangle
        for (int y = 0; y < height; y++) {
            int lineWidth = (y * width) / height;
            SDL_RenderDrawLine(renderer, 
                pos.x - lineWidth/2, pos.y + y,
                pos.x + lineWidth/2, pos.y + y);
        }
        
        // Health bar
        float healthPercent = (float)health / maxHealth;
        SDL_Rect bgBar = {(int)(pos.x - 25), (int)(pos.y - 15), 50, 4};
        SDL_Rect healthBar = {(int)(pos.x - 25), (int)(pos.y - 15), (int)(50 * healthPercent), 4};
        
        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
        SDL_RenderFillRect(renderer, &bgBar);
        SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
        SDL_RenderFillRect(renderer, &healthBar);
    }
};

class Dragon {
public:
    Vector2 pos;
    float width, height;
    DragonType type;
    int health;
    float angle;
    Uint32 lastFire;
    
    Dragon(const DragonType& dragonType) 
        : pos(SCREEN_WIDTH / 2, SCREEN_HEIGHT - 100),
          width(50), height(50),
          type(dragonType),
          health(dragonType.maxHealth),
          angle(0),
          lastFire(0) {}
    
    void update(const Uint8* keystate) {
        // Movement
        if (keystate[SDL_SCANCODE_LEFT] || keystate[SDL_SCANCODE_A]) {
            pos.x = std::max(width, pos.x - type.speed);
            angle = -0.1f;
        } else if (keystate[SDL_SCANCODE_RIGHT] || keystate[SDL_SCANCODE_D]) {
            pos.x = std::min((float)SCREEN_WIDTH - width, pos.x + type.speed);
            angle = 0.1f;
        } else {
            angle = 0;
        }
        
        if (keystate[SDL_SCANCODE_UP] || keystate[SDL_SCANCODE_W]) {
            pos.y = std::max(height, pos.y - type.speed);
        }
        if (keystate[SDL_SCANCODE_DOWN] || keystate[SDL_SCANCODE_S]) {
            pos.y = std::min((float)SCREEN_HEIGHT - height, pos.y + type.speed);
        }
    }
    
    bool canFire() {
        Uint32 now = SDL_GetTicks();
        if (now - lastFire > 1000 / type.fireRate) {
            lastFire = now;
            return true;
        }
        return false;
    }
    
    void takeDamage(int amount) {
        health -= amount;
    }
    
    void draw(SDL_Renderer* renderer) {
        // Draw dragon body (diamond shape)
        SDL_SetRenderDrawColor(renderer, type.color.r, type.color.g, type.color.b, 255);
        
        // Draw diamond/dragon shape
        for (int y = 0; y < height/2; y++) {
            int lineWidth = (y * width) / (height/2);
            SDL_RenderDrawLine(renderer, 
                pos.x - lineWidth/2, pos.y - height/2 + y,
                pos.x + lineWidth/2, pos.y - height/2 + y);
        }
        for (int y = height/2; y < height; y++) {
            int lineWidth = ((height - y) * width) / (height/2);
            SDL_RenderDrawLine(renderer, 
                pos.x - lineWidth/2, pos.y - height/2 + y,
                pos.x + lineWidth/2, pos.y - height/2 + y);
        }
        
        // Draw wings
        SDL_SetRenderDrawColor(renderer, 
            type.color.r * 0.7, type.color.g * 0.7, type.color.b * 0.7, 255);
        
        // Left wing
        int wingPoints[3][2] = {
            {(int)pos.x, (int)pos.y},
            {(int)pos.x - 30, (int)pos.y + 20},
            {(int)pos.x - 15, (int)pos.y + 10}
        };
        for (int i = 0; i < 3; i++) {
            SDL_RenderDrawLine(renderer, 
                wingPoints[i][0], wingPoints[i][1],
                wingPoints[(i+1)%3][0], wingPoints[(i+1)%3][1]);
        }
        
        // Right wing
        int wingPoints2[3][2] = {
            {(int)pos.x, (int)pos.y},
            {(int)pos.x + 30, (int)pos.y + 20},
            {(int)pos.x + 15, (int)pos.y + 10}
        };
        for (int i = 0; i < 3; i++) {
            SDL_RenderDrawLine(renderer, 
                wingPoints2[i][0], wingPoints2[i][1],
                wingPoints2[(i+1)%3][0], wingPoints2[(i+1)%3][1]);
        }
        
        // Health bar
        float healthPercent = (float)health / type.maxHealth;
        SDL_Rect bgBar = {(int)(pos.x - 30), (int)(pos.y - 40), 60, 5};
        SDL_Rect healthBar = {(int)(pos.x - 30), (int)(pos.y - 40), (int)(60 * healthPercent), 5};
        
        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
        SDL_RenderFillRect(renderer, &bgBar);
        
        if (healthPercent > 0.5) SDL_SetRenderDrawColor(renderer, 76, 175, 80, 255);
        else if (healthPercent > 0.25) SDL_SetRenderDrawColor(renderer, 255, 152, 0, 255);
        else SDL_SetRenderDrawColor(renderer, 244, 67, 54, 255);
        SDL_RenderFillRect(renderer, &healthBar);
    }
};

class Star {
public:
    float x, y;
    float size;
    float speed;
    
    Star() : x(rand() % SCREEN_WIDTH), y(rand() % SCREEN_HEIGHT),
             size(1 + (rand() % 100) / 50.0f),
             speed(0.1f + (rand() % 100) / 200.0f) {}
    
    void update() {
        y += speed;
        if (y > SCREEN_HEIGHT) {
            y = 0;
            x = rand() % SCREEN_WIDTH;
        }
    }
    
    void draw(SDL_Renderer* renderer) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 200);
        for (int i = 0; i < size; i++) {
            SDL_RenderDrawPoint(renderer, x + i, y);
            SDL_RenderDrawPoint(renderer, x, y + i);
        }
    }
};

class Game {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
    TTF_Font* titleFont;
    bool running;
    bool playing;
    int selectedDragon;
    
    DragonType dragonTypes[4];
    Dragon* player;
    std::vector<Enemy> enemies;
    std::vector<Projectile> projectiles;
    std::vector<Projectile> enemyProjectiles;
    std::vector<Particle> particles;
    std::vector<Star> stars;
    
    int score;
    int wave;
    
public:
    Game() : window(nullptr), renderer(nullptr), font(nullptr), titleFont(nullptr),
             running(false), playing(false), selectedDragon(0), player(nullptr),
             score(0), wave(1) {
        
        // Initialize dragon types
        dragonTypes[0] = {"Fire Drake", 5.0f, 10, 8.0f, 100, {255, 111, 0, 255}, {211, 47, 47, 255}};
        dragonTypes[1] = {"Frost Wyrm", 3.0f, 15, 6.0f, 150, {0, 188, 212, 255}, {179, 229, 252, 255}};
        dragonTypes[2] = {"Storm Dragon", 7.0f, 8, 12.0f, 75, {255, 235, 59, 255}, {255, 213, 79, 255}};
        dragonTypes[3] = {"Shadow Wing", 6.0f, 12, 9.0f, 110, {123, 31, 162, 255}, {156, 39, 176, 255}};
    }
    
    bool init() {
        if (SDL_Init(SDL_INIT_VIDEO) < 0) {
            std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
            return false;
        }
        
        if (TTF_Init() < 0) {
            std::cerr << "TTF initialization failed: " << TTF_GetError() << std::endl;
            return false;
        }
        
        window = SDL_CreateWindow("Dragon Zone", 
                                   SDL_WINDOWPOS_CENTERED, 
                                   SDL_WINDOWPOS_CENTERED,
                                   SCREEN_WIDTH, SCREEN_HEIGHT, 
                                   SDL_WINDOW_SHOWN);
        if (!window) {
            std::cerr << "Window creation failed: " << SDL_GetError() << std::endl;
            return false;
        }
        
        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (!renderer) {
            std::cerr << "Renderer creation failed: " << SDL_GetError() << std::endl;
            return false;
        }
        
        // Try to load fonts, use default if not available
        font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 24);
        if (!font) {
            std::cerr << "Font loading warning: " << TTF_GetError() << std::endl;
            // Continue without font - we'll draw text differently
        }
        
        titleFont = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 48);
        
        // Create stars
        for (int i = 0; i < 200; i++) {
            stars.push_back(Star());
        }
        
        running = true;
        return true;
    }
    
    void handleEvents() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    if (playing) {
                        playing = false;
                    } else {
                        running = false;
                    }
                }
                
                if (!playing && event.key.keysym.sym == SDLK_RETURN) {
                    startGame();
                }
                
                if (!playing && event.key.keysym.sym == SDLK_1) selectedDragon = 0;
                if (!playing && event.key.keysym.sym == SDLK_2) selectedDragon = 1;
                if (!playing && event.key.keysym.sym == SDLK_3) selectedDragon = 2;
                if (!playing && event.key.keysym.sym == SDLK_4) selectedDragon = 3;
            }
        }
    }
    
    void update() {
        if (!playing) return;
        
        const Uint8* keystate = SDL_GetKeyboardState(NULL);
        
        // Update player
        if (player) {
            player->update(keystate);
            
            // Fire projectile
            if (keystate[SDL_SCANCODE_SPACE] && player->canFire()) {
                projectiles.push_back(Projectile(
                    player->pos.x, player->pos.y - 20,
                    0, -player->type.projectileSpeed,
                    player->type.projectileColor, true
                ));
                
                // Fire particles
                for (int i = 0; i < 5; i++) {
                    float vx = ((rand() % 100) / 50.0f - 1.0f) * 2;
                    float vy = -(rand() % 100) / 33.0f;
                    particles.push_back(Particle(
                        player->pos.x + vx * 10, player->pos.y - 20,
                        vx, vy, player->type.color
                    ));
                }
            }
            
            if (player->health <= 0) {
                gameOver();
            }
        }
        
        // Update stars
        for (auto& star : stars) {
            star.update();
        }
        
        // Update enemies
        for (auto& enemy : enemies) {
            enemy.update();
            
            // Enemy fires
            if (SDL_GetTicks() - enemy.lastFire > enemy.fireRate && rand() % 100 < 2) {
                Vector2 dir(player->pos.x - enemy.pos.x, player->pos.y - enemy.pos.y);
                dir = dir.normalize();
                enemyProjectiles.push_back(Projectile(
                    enemy.pos.x, enemy.pos.y + 20,
                    dir.x * 4, dir.y * 4,
                    enemy.color, false
                ));
                enemy.lastFire = SDL_GetTicks();
            }
        }
        
        // Remove off-screen enemies
        enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
            [](const Enemy& e) { return e.isOffScreen(); }), enemies.end());
        
        // Update projectiles
        for (auto& proj : projectiles) proj.update();
        for (auto& proj : enemyProjectiles) proj.update();
        
        // Remove off-screen projectiles
        projectiles.erase(std::remove_if(projectiles.begin(), projectiles.end(),
            [](const Projectile& p) { return p.isOffScreen(); }), projectiles.end());
        enemyProjectiles.erase(std::remove_if(enemyProjectiles.begin(), enemyProjectiles.end(),
            [](const Projectile& p) { return p.isOffScreen(); }), enemyProjectiles.end());
        
        // Update particles
        for (auto& particle : particles) particle.update();
        particles.erase(std::remove_if(particles.begin(), particles.end(),
            [](const Particle& p) { return p.isDead(); }), particles.end());
        
        // Check collisions
        checkCollisions();
        
        // Spawn new wave
        if (enemies.empty()) {
            wave++;
            spawnEnemies();
        }
    }
    
    void checkCollisions() {
        // Player projectiles vs enemies
        for (auto pIt = projectiles.begin(); pIt != projectiles.end(); ) {
            bool projRemoved = false;
            for (auto eIt = enemies.begin(); eIt != enemies.end(); ) {
                float dx = pIt->pos.x - eIt->pos.x;
                float dy = pIt->pos.y - eIt->pos.y;
                float dist = std::sqrt(dx * dx + dy * dy);
                
                if (dist < pIt->radius + eIt->width / 2) {
                    if (eIt->takeDamage(25)) {
                        score += 100;
                        
                        // Explosion particles
                        for (int i = 0; i < 10; i++) {
                            float vx = ((rand() % 100) / 50.0f - 1.0f) * 5;
                            float vy = ((rand() % 100) / 50.0f - 1.0f) * 5;
                            particles.push_back(Particle(
                                eIt->pos.x, eIt->pos.y, vx, vy, eIt->color
                            ));
                        }
                        
                        eIt = enemies.erase(eIt);
                    } else {
                        ++eIt;
                    }
                    pIt = projectiles.erase(pIt);
                    projRemoved = true;
                    break;
                }
                ++eIt;
            }
            if (!projRemoved) ++pIt;
        }
        
        // Enemy projectiles vs player
        if (player) {
            for (auto pIt = enemyProjectiles.begin(); pIt != enemyProjectiles.end(); ) {
                float dx = pIt->pos.x - player->pos.x;
                float dy = pIt->pos.y - player->pos.y;
                float dist = std::sqrt(dx * dx + dy * dy);
                
                if (dist < pIt->radius + player->width / 2) {
                    player->takeDamage(10);
                    pIt = enemyProjectiles.erase(pIt);
                } else {
                    ++pIt;
                }
            }
            
            // Enemies vs player
            for (auto eIt = enemies.begin(); eIt != enemies.end(); ) {
                float dx = eIt->pos.x - player->pos.x;
                float dy = eIt->pos.y - player->pos.y;
                float dist = std::sqrt(dx * dx + dy * dy);
                
                if (dist < eIt->width / 2 + player->width / 2) {
                    player->takeDamage(20);
                    eIt = enemies.erase(eIt);
                } else {
                    ++eIt;
                }
            }
        }
    }
    
    void render() {
        // Clear screen with gradient background
        SDL_SetRenderDrawColor(renderer, 13, 17, 23, 255);
        SDL_RenderClear(renderer);
        
        // Draw stars
        for (auto& star : stars) {
            star.draw(renderer);
        }
        
        if (playing) {
            // Draw game entities
            if (player) player->draw(renderer);
            
            for (auto& enemy : enemies) enemy.draw(renderer, font);
            for (auto& proj : projectiles) proj.draw(renderer);
            for (auto& proj : enemyProjectiles) proj.draw(renderer);
            for (auto& particle : particles) particle.draw(renderer);
            
            // Draw HUD
            drawHUD();
        } else {
            // Draw menu
            drawMenu();
        }
        
        SDL_RenderPresent(renderer);
    }
    
    void drawHUD() {
        if (!font) return;
        
        // HUD background
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 78, 52, 46, 200);
        SDL_Rect hudRect = {10, 10, 250, 150};
        SDL_RenderFillRect(renderer, &hudRect);
        SDL_SetRenderDrawColor(renderer, 255, 111, 0, 255);
        SDL_RenderDrawRect(renderer, &hudRect);
        
        // Draw text
        SDL_Color white = {255, 255, 255, 255};
        SDL_Color yellow = {255, 215, 79, 255};
        
        std::string dragonText = "Dragon: " + dragonTypes[selectedDragon].name;
        std::string healthText = "Health: " + std::to_string(player ? player->health : 0);
        std::string scoreText = "Score: " + std::to_string(score);
        std::string waveText = "Wave: " + std::to_string(wave);
        
        renderText(dragonText, 20, 20, yellow);
        renderText(healthText, 20, 50, white);
        renderText(scoreText, 20, 80, white);
        renderText(waveText, 20, 110, white);
        
        // Controls
        SDL_Rect controlsRect = {SCREEN_WIDTH - 260, SCREEN_HEIGHT - 110, 250, 100};
        SDL_SetRenderDrawColor(renderer, 78, 52, 46, 200);
        SDL_RenderFillRect(renderer, &controlsRect);
        SDL_SetRenderDrawColor(renderer, 255, 111, 0, 255);
        SDL_RenderDrawRect(renderer, &controlsRect);
        
        renderText("WASD/Arrows: Move", SCREEN_WIDTH - 250, SCREEN_HEIGHT - 100, white, 16);
        renderText("Space: Fire", SCREEN_WIDTH - 250, SCREEN_HEIGHT - 75, white, 16);
        renderText("ESC: Menu", SCREEN_WIDTH - 250, SCREEN_HEIGHT - 50, white, 16);
    }
    
    void drawMenu() {
        // Title
        SDL_Color orange = {255, 111, 0, 255};
        SDL_Color yellow = {255, 215, 79, 255};
        SDL_Color white = {255, 255, 255, 255};
        
        renderText("DRAGON ZONE", SCREEN_WIDTH / 2 - 200, 100, orange, 64);
        renderText("The ancient dragons defend their nest", SCREEN_WIDTH / 2 - 250, 180, yellow, 20);
        
        // Dragon selection
        renderText("Select Your Dragon (Press 1-4):", SCREEN_WIDTH / 2 - 200, 250, white, 24);
        
        const char* stats[] = {
            "1. Fire Drake   - High Power, Balanced",
            "2. Frost Wyrm   - Tank, High Defense",
            "3. Storm Dragon - Lightning Fast",
            "4. Shadow Wing  - Balanced Fighter"
        };
        
        for (int i = 0; i < 4; i++) {
            SDL_Color color = (i == selectedDragon) ? orange : white;
            renderText(stats[i], SCREEN_WIDTH / 2 - 250, 300 + i * 40, color, 20);
        }
        
        renderText("Press ENTER to Start", SCREEN_WIDTH / 2 - 150, 500, yellow, 28);
        renderText("Press ESC to Quit", SCREEN_WIDTH / 2 - 130, 550, white, 20);
    }
    
    void renderText(const std::string& text, int x, int y, SDL_Color color, int size = 24) {
        if (!font) return;
        
        TTF_Font* useFont = font;
        if (size > 32 && titleFont) useFont = titleFont;
        
        SDL_Surface* surface = TTF_RenderText_Blended(useFont, text.c_str(), color);
        if (surface) {
            SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
            if (texture) {
                SDL_Rect destRect = {x, y, surface->w, surface->h};
                SDL_RenderCopy(renderer, texture, NULL, &destRect);
                SDL_DestroyTexture(texture);
            }
            SDL_FreeSurface(surface);
        }
    }
    
    void startGame() {
        playing = true;
        score = 0;
        wave = 1;
        
        if (player) delete player;
        player = new Dragon(dragonTypes[selectedDragon]);
        
        enemies.clear();
        projectiles.clear();
        enemyProjectiles.clear();
        particles.clear();
        
        spawnEnemies();
    }
    
    void spawnEnemies() {
        int enemyCount = 3 + wave * 2;
        for (int i = 0; i < enemyCount; i++) {
            enemies.push_back(Enemy(wave));
        }
    }
    
    void gameOver() {
        playing = false;
    }
    
    void run() {
        Uint32 frameStart;
        int frameTime;
        
        while (running) {
            frameStart = SDL_GetTicks();
            
            handleEvents();
            update();
            render();
            
            frameTime = SDL_GetTicks() - frameStart;
            if (frameTime < FRAME_DELAY) {
                SDL_Delay(FRAME_DELAY - frameTime);
            }
        }
    }
    
    void cleanup() {
        if (player) delete player;
        if (font) TTF_CloseFont(font);
        if (titleFont) TTF_CloseFont(titleFont);
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
    }
    
    ~Game() {
        cleanup();
    }
};

int main(int argc, char* argv[]) {
    srand(time(NULL));
    
    Game game;
    if (!game.init()) {
        std::cerr << "Failed to initialize game!" << std::endl;
        return 1;
    }
    
    game.run();
    
    return 0;
}
