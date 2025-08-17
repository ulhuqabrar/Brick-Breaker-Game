#include <SDL.h>
#include <vector>
#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int FPS = 60;

struct Vector2 {
    float x, y;
    Vector2(float x = 0, float y = 0) : x(x), y(y) {}
    Vector2 operator+(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
    Vector2 operator*(float scalar) const { return Vector2(x * scalar, y * scalar); }
    float length() const { return sqrt(x * x + y * y); }
    Vector2 normalize() const {
        float len = length();
        if (len > 0) return Vector2(x / len, y / len);
        return Vector2(0, 0);
    }
};

class GameObject {
public:
    float x, y;
    float width, height;
    bool active;

    GameObject(float x, float y, float w, float h) : x(x), y(y), width(w), height(h), active(true) {}

    bool checkCollision(const GameObject& other) const {
        return x < other.x + other.width &&
               x + width > other.x &&
               y < other.y + other.height &&
               y + height > other.y;
    }

    virtual void update(float deltaTime) {}
    virtual void render(SDL_Renderer* renderer) = 0;
};

class Ball : public GameObject {
public:
    Vector2 velocity;
    float speed;

    Ball(float x, float y, float size) : GameObject(x, y, size, size), speed(300) {
        velocity = Vector2(1, -1).normalize();
    }

    void update(float deltaTime) override {
        x += velocity.x * speed * deltaTime;
        y += velocity.y * speed * deltaTime;

        if (x <= 0) {
            x = 0;
            velocity.x = -velocity.x;
        }
        if (x + width >= SCREEN_WIDTH) {
            x = SCREEN_WIDTH - width;
            velocity.x = -velocity.x;
        }
        if (y <= 0) {
            y = 0;
            velocity.y = -velocity.y;
        }
    }

    void render(SDL_Renderer* renderer) override {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect rect = {(int)x, (int)y, (int)width, (int)height};
        SDL_RenderFillRect(renderer, &rect);
    }

    void bounceOffPaddle(float paddleX, float paddleWidth) {
        float paddleCenter = paddleX + paddleWidth / 2;
        float ballCenter = x + width / 2;
        float difference = ballCenter - paddleCenter;
        float normalizedDiff = difference / (paddleWidth / 2);

        if (normalizedDiff > 1) normalizedDiff = 1;
        if (normalizedDiff < -1) normalizedDiff = -1;

        velocity.x = normalizedDiff;
        velocity.y = -1;
        velocity = velocity.normalize();
    }

    void reset() {
        x = SCREEN_WIDTH / 2 - width / 2;
        y = SCREEN_HEIGHT / 2;
        velocity = Vector2(1, -1).normalize();
    }

    bool isOutOfBounds() {
        return y > SCREEN_HEIGHT;
    }
};

class Paddle : public GameObject {
public:
    float speed;

    Paddle(float x, float y, float w, float h) : GameObject(x, y, w, h), speed(500) {}

    void moveLeft(float deltaTime) {
        x -= speed * deltaTime;
        if (x < 0) x = 0;
    }

    void moveRight(float deltaTime) {
        x += speed * deltaTime;
        if (x + width > SCREEN_WIDTH) x = SCREEN_WIDTH - width;
    }

    void render(SDL_Renderer* renderer) override {
        SDL_SetRenderDrawColor(renderer, 100, 150, 255, 255);
        SDL_Rect rect = {(int)x, (int)y, (int)width, (int)height};
        SDL_RenderFillRect(renderer, &rect);
    }
};

class Brick : public GameObject {
public:
    int health;
    int points;

    Brick(float x, float y, float w, float h, int hp) : GameObject(x, y, w, h), health(hp), points(hp * 10) {}

    void hit() {
        health--;
        if (health <= 0) active = false;
    }

    void render(SDL_Renderer* renderer) override {
        if (!active) return;

        if (health == 3) SDL_SetRenderDrawColor(renderer, 255, 100, 100, 255);
        else if (health == 2) SDL_SetRenderDrawColor(renderer, 100, 255, 100, 255);
        else SDL_SetRenderDrawColor(renderer, 100, 100, 255, 255);

        SDL_Rect rect = {(int)x, (int)y, (int)width, (int)height};
        SDL_RenderFillRect(renderer, &rect);
    }
};

class Game {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    bool running;
    bool gameStarted;
    bool gameWon;
    bool gameLost;

    Ball ball;
    Paddle paddle;
    std::vector<Brick> bricks;

    int score;
    int lives;
    Uint32 lastTime;

public:
    Game() : window(nullptr), renderer(nullptr), running(false), gameStarted(false),
             gameWon(false), gameLost(false), ball(SCREEN_WIDTH/2, SCREEN_HEIGHT/2, 15),
             paddle(SCREEN_WIDTH/2 - 60, SCREEN_HEIGHT - 40, 120, 20),
             score(0), lives(3), lastTime(0) {
        srand(time(nullptr));
    }

    bool init() {
        if (SDL_Init(SDL_INIT_VIDEO) != 0) {
            std::cout << "SDL Error: " << SDL_GetError() << std::endl;
            return false;
        }

        window = SDL_CreateWindow("Brick Breaker Game",
                                  SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                  SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);

        if (!window) {
            std::cout << "Window Error: " << SDL_GetError() << std::endl;
            SDL_Quit();
            return false;
        }

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
        if (!renderer) {
            std::cout << "Renderer Error: " << SDL_GetError() << std::endl;
            SDL_DestroyWindow(window);
            SDL_Quit();
            return false;
        }

        setupBricks();
        running = true;
        lastTime = SDL_GetTicks();
        return true;
    }

    void setupBricks() {
        bricks.clear();
        int rows = 5;
        int cols = 10;
        float brickWidth = (SCREEN_WIDTH - 20) / cols;
        float brickHeight = 25;

        for (int row = 0; row < rows; row++) {
            for (int col = 0; col < cols; col++) {
                float x = 10 + col * brickWidth;
                float y = 60 + row * (brickHeight + 5);
                int health = (row / 2) + 1;
                bricks.push_back(Brick(x, y, brickWidth - 2, brickHeight, health));
            }
        }
    }

    void handleInput() {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_SPACE) {
                    if (!gameStarted) {
                        gameStarted = true;
                    } else if (gameLost || gameWon) {
                        restart();
                    }
                }
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
            }
        }

        if (gameStarted && !gameLost && !gameWon) {
            const Uint8* keys = SDL_GetKeyboardState(nullptr);
            Uint32 currentTime = SDL_GetTicks();
            float deltaTime = (currentTime - lastTime) / 1000.0f;

            if (keys[SDL_SCANCODE_LEFT] || keys[SDL_SCANCODE_A]) {
                paddle.moveLeft(deltaTime);
            }
            if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) {
                paddle.moveRight(deltaTime);
            }
        }
    }

    void update() {
        Uint32 currentTime = SDL_GetTicks();
        float deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        if (!gameStarted || gameLost || gameWon) return;

        ball.update(deltaTime);

        if (ball.checkCollision(paddle) && ball.velocity.y > 0) {
            ball.bounceOffPaddle(paddle.x, paddle.width);
        }

        for (auto& brick : bricks) {
            if (brick.active && ball.checkCollision(brick)) {
                brick.hit();
                score += brick.points;
                ball.velocity.y = -ball.velocity.y;

                float randomX = (rand() % 20 - 10) / 100.0f;
                ball.velocity.x += randomX;
                ball.velocity = ball.velocity.normalize();
                break;
            }
        }

        if (ball.isOutOfBounds()) {
            lives--;
            if (lives <= 0) {
                gameLost = true;
            } else {
                ball.reset();
            }
        }

        bool allDestroyed = true;
        for (const auto& brick : bricks) {
            if (brick.active) {
                allDestroyed = false;
                break;
            }
        }
        if (allDestroyed) {
            gameWon = true;
        }
    }

    void render() {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        if (!gameStarted) {
            drawStartScreen();
        } else if (gameLost) {
            drawGameOver();
        } else if (gameWon) {
            drawWinScreen();
        } else {
            ball.render(renderer);
            paddle.render(renderer);

            for (auto& brick : bricks) {
                brick.render(renderer);
            }

            drawUI();
        }

        SDL_RenderPresent(renderer);
    }

    void drawStartScreen() {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect titleRect = {SCREEN_WIDTH/2 - 150, 200, 300, 60};
        SDL_RenderFillRect(renderer, &titleRect);

        SDL_Rect startRect = {SCREEN_WIDTH/2 - 100, 320, 200, 30};
        SDL_RenderFillRect(renderer, &startRect);
    }

    void drawGameOver() {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_Rect rect = {SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 - 30, 200, 60};
        SDL_RenderFillRect(renderer, &rect);
    }

    void drawWinScreen() {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_Rect rect = {SCREEN_WIDTH/2 - 100, SCREEN_HEIGHT/2 - 30, 200, 60};
        SDL_RenderFillRect(renderer, &rect);
    }

    void drawUI() {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        SDL_Rect scoreRect = {10, 10, 80 + score/10, 25};
        SDL_RenderFillRect(renderer, &scoreRect);

        for (int i = 0; i < lives; i++) {
            SDL_Rect lifeRect = {SCREEN_WIDTH - 30 - i * 25, 10, 20, 20};
            SDL_RenderFillRect(renderer, &lifeRect);
        }
    }

    void restart() {
        gameStarted = false;
        gameLost = false;
        gameWon = false;
        score = 0;
        lives = 3;
        ball.reset();
        paddle.x = SCREEN_WIDTH/2 - paddle.width/2;
        setupBricks();
    }

    void run() {
        while (running) {
            handleInput();
            update();
            render();
            SDL_Delay(1000/FPS);
        }
    }

    void cleanup() {
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
    }

    ~Game() {
        cleanup();
    }
};

int main(int argc, char* argv[]) {
    Game game;

    if (!game.init()) {
        return 1;
    }

    game.run();
    return 0;
}
