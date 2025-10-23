#include "Tile.h"

Tile::Tile()
    : type(TileType::AIR),
      position(0, 0),
      health(0),
      maxHealth(0),
      solid(false),
      color(sf::Color::Transparent)
{
}

Tile::Tile(TileType type, int x, int y)
    : type(type),
      position(x, y)
{
    setType(type);
}

void Tile::setType(TileType newType)
{
    type = newType;
    maxHealth = getMaxHealthForType(type);
    health = maxHealth;
    solid = isSolidType(type);
    color = getColorForType(type);
}

void Tile::setPosition(int x, int y)
{
    position.x = x;
    position.y = y;
}

void Tile::damage(int amount)
{
    health -= amount;
    if (health < 0)
        health = 0;
}

int Tile::getMaxHealthForType(TileType type)
{
    switch (type)
    {
    case TileType::AIR:
        return 0;
    case TileType::DIRT:
        return 3;
    case TileType::GRASS:
        return 3;
    case TileType::STONE:
        return 8;
    case TileType::WOOD:
        return 5;
    case TileType::SAND:
        return 2;
    default:
        return 1;
    }
}

sf::Color Tile::getColorForType(TileType type)
{
    switch (type)
    {
    case TileType::AIR:
        return sf::Color::Transparent;
    case TileType::DIRT:
        return sf::Color(139, 69, 19); // Brown
    case TileType::GRASS:
        return sf::Color(34, 139, 34); // Green
    case TileType::STONE:
        return sf::Color(128, 128, 128); // Gray
    case TileType::WOOD:
        return sf::Color(160, 82, 45); // Saddle brown
    case TileType::SAND:
        return sf::Color(238, 214, 175); // Tan
    default:
        return sf::Color::White;
    }
}

bool Tile::isSolidType(TileType type)
{
    return type != TileType::AIR;
}
