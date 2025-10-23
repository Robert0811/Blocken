#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>
#include "Inventory.h"

class World; // Forward declaration

class Player
{
private:
    // Position and physics
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::RectangleShape sprite;

    // Physics constants
    static constexpr float SPEED = 200.0f;
    static constexpr float JUMP_FORCE = -500.0f;
    static constexpr float GRAVITY = 1500.0f;
    static constexpr float MAX_FALL_SPEED = 800.0f;

    // State
    bool onGround;
    bool facingRight;

    // Stats
    int health;
    int maxHealth;

    // Inventory
    Inventory inventory;

    // Size
    sf::Vector2f size;

public:
    Player(float x, float y);

    // Update
    void update(float deltaTime, World *world);
    void handleInput(float deltaTime);

    // Physics
    void applyGravity(float deltaTime);
    void checkCollisions(World *world);

    // Rendering
    void render(sf::RenderWindow &window);

    // Getters
    sf::Vector2f getPosition() const { return position; }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    Inventory &getInventory() { return inventory; }
    const Inventory &getInventory() const { return inventory; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }

    // Actions
    void jump();
    void takeDamage(int amount);
    void heal(int amount);

    // Interaction with world
    void mineTile(World *world, int tileX, int tileY);
    void placeTile(World *world, int tileX, int tileY);
};

#endif
