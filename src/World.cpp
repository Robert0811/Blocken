#include "World.h"
#include <fstream>
#include <cmath>
#include <iostream>

World::World(int width, int height)
    : width(width), height(height)
{
    // Initialize grid
    tiles.resize(height);
    for (int y = 0; y < height; y++)
    {
        tiles[y].resize(width);
        for (int x = 0; x < width; x++)
        {
            tiles[y][x] = Tile(TileType::AIR, x, y);
        }
    }

    // Generate terrain
    generateTerrain();
}

World::~World()
{
}

void World::generateTerrain()
{
    generateSimpleHills();
}

void World::generateFlatWorld()
{
    int groundLevel = height / 2;

    for (int y = groundLevel; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (y == groundLevel)
            {
                tiles[y][x].setType(TileType::GRASS);
            }
            else if (y < groundLevel + 5)
            {
                tiles[y][x].setType(TileType::DIRT);
            }
            else
            {
                tiles[y][x].setType(TileType::STONE);
            }
        }
    }
}

void World::generateSimpleHills()
{
    // Simple sine wave terrain
    for (int x = 0; x < width; x++)
    {
        float noise = std::sin(x * 0.1f) * 5.0f + std::sin(x * 0.05f) * 3.0f;
        int groundLevel = height / 2 + static_cast<int>(noise);

        for (int y = 0; y < height; y++)
        {
            if (y == groundLevel)
            {
                tiles[y][x].setType(TileType::GRASS);
            }
            else if (y > groundLevel && y < groundLevel + 5)
            {
                tiles[y][x].setType(TileType::DIRT);
            }
            else if (y >= groundLevel + 5)
            {
                tiles[y][x].setType(TileType::STONE);
            }
            else
            {
                tiles[y][x].setType(TileType::AIR);
            }
        }
    }
}

Tile *World::getTile(int x, int y)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
    {
        return nullptr;
    }
    return &tiles[y][x];
}

const Tile *World::getTile(int x, int y) const
{
    if (x < 0 || x >= width || y < 0 || y >= height)
    {
        return nullptr;
    }
    return &tiles[y][x];
}

void World::setTile(int x, int y, TileType type)
{
    if (Tile *tile = getTile(x, y))
    {
        tile->setType(type);
    }
}

void World::damageTile(int x, int y, int damage)
{
    if (Tile *tile = getTile(x, y))
    {
        tile->damage(damage);
        if (tile->isDestroyed())
        {
            tile->setType(TileType::AIR);
        }
    }
}

bool World::isSolid(int x, int y) const
{
    const Tile *tile = getTile(x, y);
    return tile && tile->isSolid();
}

sf::Vector2i World::worldToGrid(float worldX, float worldY) const
{
    return sf::Vector2i(
        static_cast<int>(worldX / TILE_SIZE),
        static_cast<int>(worldY / TILE_SIZE));
}

sf::Vector2f World::gridToWorld(int gridX, int gridY) const
{
    return sf::Vector2f(
        gridX * TILE_SIZE,
        gridY * TILE_SIZE);
}

void World::render(sf::RenderWindow &window, const sf::View &view)
{
    // Calculate visible tiles
    sf::Vector2f viewCenter = view.getCenter();
    sf::Vector2f viewSize = view.getSize();

    int startX = std::max(0, static_cast<int>((viewCenter.x - viewSize.x / 2) / TILE_SIZE) - 1);
    int endX = std::min(width, static_cast<int>((viewCenter.x + viewSize.x / 2) / TILE_SIZE) + 1);
    int startY = std::max(0, static_cast<int>((viewCenter.y - viewSize.y / 2) / TILE_SIZE) - 1);
    int endY = std::min(height, static_cast<int>((viewCenter.y + viewSize.y / 2) / TILE_SIZE) + 1);

    // Render visible tiles
    sf::RectangleShape tileShape(sf::Vector2f(TILE_SIZE, TILE_SIZE));

    for (int y = startY; y < endY; y++)
    {
        for (int x = startX; x < endX; x++)
        {
            const Tile &tile = tiles[y][x];
            if (tile.getType() != TileType::AIR)
            {
                tileShape.setPosition(sf::Vector2f(x * TILE_SIZE, y * TILE_SIZE));
                tileShape.setFillColor(tile.getColor());
                window.draw(tileShape);
            }
        }
    }
}

bool World::saveToFile(const std::string &filename)
{
    std::ofstream file(filename, std::ios::binary);
    if (!file)
    {
        std::cerr << "Failed to save world to " << filename << std::endl;
        return false;
    }

    // Write dimensions
    file.write(reinterpret_cast<const char *>(&width), sizeof(width));
    file.write(reinterpret_cast<const char *>(&height), sizeof(height));

    // Write tiles
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            TileType type = tiles[y][x].getType();
            file.write(reinterpret_cast<const char *>(&type), sizeof(type));
        }
    }

    file.close();
    std::cout << "World saved to " << filename << std::endl;
    return true;
}

bool World::loadFromFile(const std::string &filename)
{
    std::ifstream file(filename, std::ios::binary);
    if (!file)
    {
        std::cerr << "Failed to load world from " << filename << std::endl;
        return false;
    }

    // Read dimensions
    int loadedWidth, loadedHeight;
    file.read(reinterpret_cast<char *>(&loadedWidth), sizeof(loadedWidth));
    file.read(reinterpret_cast<char *>(&loadedHeight), sizeof(loadedHeight));

    // Resize if needed
    if (loadedWidth != width || loadedHeight != height)
    {
        width = loadedWidth;
        height = loadedHeight;
        tiles.resize(height);
        for (auto &row : tiles)
        {
            row.resize(width);
        }
    }

    // Read tiles
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            TileType type;
            file.read(reinterpret_cast<char *>(&type), sizeof(type));
            tiles[y][x] = Tile(type, x, y);
        }
    }

    file.close();
    std::cout << "World loaded from " << filename << std::endl;
    return true;
}
