#include "Player.h"
#include "World.h"
#include <SFML/Window/Keyboard.hpp>
#include <cmath>

Player::Player(float x, float y)
    : position(x, y),
      velocity(0, 0),
      onGround(false),
      facingRight(true),
      health(100),
      maxHealth(100),
      size(32, 64)
{
    sprite.setSize(size);
    sprite.setFillColor(sf::Color::Blue);
    sprite.setPosition(position);

    // Initialize inventory with some items
    inventory.addItem(TileType::DIRT, 50);
    inventory.addItem(TileType::STONE, 30);
    inventory.addItem(TileType::WOOD, 20);
}

void Player::update(float deltaTime, World *world)
{
    handleInput(deltaTime);
    applyGravity(deltaTime);

    // Update position
    position += velocity * deltaTime;

    // Check collisions
    checkCollisions(world);

    // Update sprite
    sprite.setPosition(position);
}

void Player::handleInput(float deltaTime)
{
    // Horizontal movement
    velocity.x = 0;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        velocity.x = -SPEED;
        facingRight = false;
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        velocity.x = SPEED;
        facingRight = true;
    }

    // Jump
    if ((sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
         sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) &&
        onGround)
    {
        jump();
    }
}

void Player::applyGravity(float deltaTime)
{
    velocity.y += GRAVITY * deltaTime;

    // Limit fall speed
    if (velocity.y > MAX_FALL_SPEED)
    {
        velocity.y = MAX_FALL_SPEED;
    }

    // Check if player fell off the map (death zone)
    int tileSize = World::getTileSize();
    int worldHeight = 50;                              // World height in tiles (from World constructor)
    float deathZone = worldHeight * tileSize + 100.0f; // 100 pixels below map

    if (position.y > deathZone)
    {
        // Player fell off the map - instant death
        health = 0;
    }
}

void Player::checkCollisions(World *world)
{
    onGround = false;

    sf::FloatRect bounds = sprite.getGlobalBounds();
    int tileSize = World::getTileSize();

    // Check tiles around player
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
                    // Calculate overlap
                    float overlapLeft = bounds.position.x + bounds.size.x - tileBounds.position.x;
                    float overlapRight = tileBounds.position.x + tileBounds.size.x - bounds.position.x;
                    float overlapTop = bounds.position.y + bounds.size.y - tileBounds.position.y;
                    float overlapBottom = tileBounds.position.y + tileBounds.size.y - bounds.position.y;

                    // Find minimum overlap
                    float minOverlap = std::min({overlapLeft, overlapRight, overlapTop, overlapBottom});

                    // Resolve collision
                    if (minOverlap == overlapTop && velocity.y > 0)
                    {
                        position.y = tileBounds.position.y - bounds.size.y;
                        velocity.y = 0;
                        onGround = true;
                    }
                    else if (minOverlap == overlapBottom && velocity.y < 0)
                    {
                        position.y = tileBounds.position.y + tileBounds.size.y;
                        velocity.y = 0;
                    }
                    else if (minOverlap == overlapLeft)
                    {
                        position.x = tileBounds.position.x - bounds.size.x;
                        velocity.x = 0;
                    }
                    else if (minOverlap == overlapRight)
                    {
                        position.x = tileBounds.position.x + tileBounds.size.x;
                        velocity.x = 0;
                    }

                    sprite.setPosition(position);
                    bounds = sprite.getGlobalBounds();
                }
            }
        }
    }
}

void Player::render(sf::RenderWindow &window)
{
    window.draw(sprite);
}

void Player::jump()
{
    velocity.y = JUMP_FORCE;
}

void Player::takeDamage(int amount)
{
    health -= amount;
    if (health < 0)
        health = 0;
}

void Player::heal(int amount)
{
    health += amount;
    if (health > maxHealth)
        health = maxHealth;
}

void Player::mineTile(World *world, int tileX, int tileY)
{
    Tile *tile = world->getTile(tileX, tileY);
    if (tile && tile->getType() != TileType::AIR)
    {
        // Check distance (can only mine nearby tiles)
        sf::Vector2f tilePos = world->gridToWorld(tileX, tileY);
        float distance = std::sqrt(
            std::pow(tilePos.x - position.x, 2) +
            std::pow(tilePos.y - position.y, 2));

        if (distance < 150.0f)
        { // Max reach
            TileType type = tile->getType();
            world->damageTile(tileX, tileY, 10);

            // If destroyed, add to inventory
            if (tile->getType() == TileType::AIR)
            {
                inventory.addItem(type, 1);
            }
        }
    }
}

void Player::placeTile(World *world, int tileX, int tileY)
{
    Tile *tile = world->getTile(tileX, tileY);
    if (tile && tile->getType() == TileType::AIR)
    {
        // Check distance
        sf::Vector2f tilePos = world->gridToWorld(tileX, tileY);
        float distance = std::sqrt(
            std::pow(tilePos.x - position.x, 2) +
            std::pow(tilePos.y - position.y, 2));

        if (distance < 150.0f)
        { // Max reach
            TileType selectedType = inventory.getSelectedType();
            if (selectedType != TileType::AIR && inventory.hasItem(selectedType, 1))
            {
                world->setTile(tileX, tileY, selectedType);
                inventory.removeItem(selectedType, 1);
            }
        }
    }
}
