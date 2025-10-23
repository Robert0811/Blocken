#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <memory>
#include "Player.h"
#include "World.h"
#include "Camera.h"
#include "UI.h"

class Game
{
private:
    // Singleton
    static Game *instance;
    Game();

    // Window
    sf::RenderWindow window;
    sf::Clock deltaClock;

    // Game objects
    std::unique_ptr<Player> player;
    std::unique_ptr<World> world;
    std::unique_ptr<Camera> camera;
    std::unique_ptr<UI> ui;

    // Game state
    bool running;
    float deltaTime;

    // Private methods
    void processEvents();
    void update();
    void render();
    void handleInput();

public:
    // Singleton access
    static Game *getInstance();
    ~Game();

    // Main loop
    void run();

    // Getters
    sf::RenderWindow &getWindow() { return window; }
    Player *getPlayer() { return player.get(); }
    World *getWorld() { return world.get(); }
    Camera *getCamera() { return camera.get(); }
    float getDeltaTime() const { return deltaTime; }
};

#endif
