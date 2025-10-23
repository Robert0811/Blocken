#include "Enemy.h"
#include "World.h"
#include <cmath>

Enemy::Enemy(EnemyType type, float x, float y)
    : position(x, y),
      velocity(0, 0),
      type(type),
      movingRight(true),
      aiTimer(0),
      aiChangeInterval(2.0f),
      onGround(false),
      size(32, 32)
{
    // Set stats based on type
    switch (type)
    {
    case EnemyType::SLIME:
        maxHealth = 20;
        damage = 5;
        sprite.setFillColor(sf::Color::Green);
        break;
    case EnemyType::ZOMBIE:
        maxHealth = 40;
        damage = 10;
        sprite.setFillColor(sf::Color(100, 100, 100));
        break;
    case EnemyType::BAT:
        maxHealth = 15;
        damage = 3;
        sprite.setFillColor(sf::Color(50, 50, 50));
        break;
    }

    health = maxHealth;
    sprite.setSize(size);
    sprite.setPosition(position);
}

void Enemy::update(float deltaTime, World *world)
{
    updateAI(deltaTime);
    applyPhysics(deltaTime, world);
    sprite.setPosition(position);
}

void Enemy::updateAI(float deltaTime)
{
    aiTimer += deltaTime;

    // Simple AI: change direction periodically
    if (aiTimer >= aiChangeInterval)
    {
        movingRight = !movingRight;
        aiTimer = 0;
    }

    // Move
    if (movingRight)
    {
        velocity.x = SPEED;
    }
    else
    {
        velocity.x = -SPEED;
    }
}

void Enemy::applyPhysics(float deltaTime, World *world)
{
    // Apply gravity
    velocity.y += GRAVITY * deltaTime;

    // Update position
    position += velocity * deltaTime;

    // Simple collision detection (similar to player)
    onGround = false;
    sf::FloatRect bounds = sprite.getGlobalBounds();
    int tileSize = World::getTileSize();

    int startX = static_cast<int>(bounds.position.x / tileSize);
    int endX = static_cast<int>((bounds.position.x + bounds.size.x) / tileSize) + 1;
    int startY = static_cast<int>(bounds.position.y / tileSize);
    int endY = static_cast<int>((bounds.position.y + bounds.size.y) / tileSize) + 1;

    for (int y = startY; y <= endY; y++)
    {
        for (int x = startX; x <= endX; x++)
        {
            if (world->isSolid(x, y))
            {
                sf::FloatRect tileBounds(
                    sf::Vector2f(x * tileSize, y * tileSize),
                    sf::Vector2f(tileSize, tileSize));

                if (bounds.findIntersection(tileBounds))
                {
                    // Resolve vertical collision
                    if (velocity.y > 0)
                    {
                        position.y = tileBounds.position.y - bounds.size.y;
                        velocity.y = 0;
                        onGround = true;
                    }

                    // Change direction on wall hit
                    if (velocity.x > 0 || velocity.x < 0)
                    {
                        movingRight = !movingRight;
                    }

                    sprite.setPosition(position);
                    bounds = sprite.getGlobalBounds();
                }
            }
        }
    }
}

void Enemy::render(sf::RenderWindow &window)
{
    window.draw(sprite);

    // Draw health bar above enemy
    sf::RectangleShape healthBg(sf::Vector2f(size.x, 4));
    healthBg.setPosition(sf::Vector2f(position.x, position.y - 8));
    healthBg.setFillColor(sf::Color(50, 50, 50));

    sf::RectangleShape healthBar(sf::Vector2f(size.x * (health / static_cast<float>(maxHealth)), 4));
    healthBar.setPosition(sf::Vector2f(position.x, position.y - 8));
    healthBar.setFillColor(sf::Color::Red);

    window.draw(healthBg);
    window.draw(healthBar);
}

void Enemy::takeDamage(int amount)
{
    health -= amount;
    if (health < 0)
        health = 0;
}

bool Enemy::checkPlayerCollision(const sf::FloatRect &playerBounds) const
{
    return sprite.getGlobalBounds().findIntersection(playerBounds).has_value();
}
