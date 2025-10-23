#ifndef ENEMY_H
#define ENEMY_H

#include <SFML/Graphics.hpp>

class World; // Forward declaration

enum class EnemyType
{
    SLIME,
    ZOMBIE,
    BAT
};

class Enemy
{
private:
    // Position and physics
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::RectangleShape sprite;

    // Type and stats
    EnemyType type;
    int health;
    int maxHealth;
    int damage;

    // AI state
    bool movingRight;
    float aiTimer;
    float aiChangeInterval;

    // Physics
    bool onGround;
    static constexpr float GRAVITY = 1500.0f;
    static constexpr float SPEED = 80.0f;

    // Size
    sf::Vector2f size;

public:
    Enemy(EnemyType type, float x, float y);

    // Update
    void update(float deltaTime, World *world);
    void updateAI(float deltaTime);
    void applyPhysics(float deltaTime, World *world);

    // Rendering
    void render(sf::RenderWindow &window);

    // Combat
    void takeDamage(int amount);
    bool isAlive() const { return health > 0; }
    int getDamage() const { return damage; }

    // Getters
    sf::Vector2f getPosition() const { return position; }
    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    EnemyType getType() const { return type; }

    // Collision
    bool checkPlayerCollision(const sf::FloatRect &playerBounds) const;
};

#endif
