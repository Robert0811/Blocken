#ifndef TILE_H
#define TILE_H

#include <SFML/Graphics.hpp>

enum class TileType
{
    AIR = 0,
    DIRT,
    STONE,
    GRASS,
    WOOD,
    SAND
};

class Tile
{
private:
    TileType type;
    sf::Vector2i position; // Grid position
    int health;            // Durability
    int maxHealth;
    bool solid; // Can collide?

    // Visual
    sf::Color color;

public:
    Tile();
    Tile(TileType type, int x, int y);

    // Getters
    TileType getType() const { return type; }
    sf::Vector2i getPosition() const { return position; }
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    bool isSolid() const { return solid; }
    sf::Color getColor() const { return color; }

    // Setters
    void setType(TileType newType);
    void setPosition(int x, int y);

    // Methods
    void damage(int amount);
    bool isDestroyed() const { return health <= 0; }

    // Static helpers
    static int getMaxHealthForType(TileType type);
    static sf::Color getColorForType(TileType type);
    static bool isSolidType(TileType type);
};

#endif
