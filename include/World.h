#ifndef WORLD_H
#define WORLD_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Tile.h"

class World
{
private:
    static const int TILE_SIZE = 32; // pixels
    int width;                       // în tiles
    int height;                      // în tiles

    std::vector<std::vector<Tile>> tiles;

    // Generation
    void generateTerrain();
    void generateFlatWorld();
    void generateSimpleHills();

public:
    World(int width = 100, int height = 50);
    ~World();

    // Getters
    int getWidth() const { return width; }
    int getHeight() const { return height; }
    static int getTileSize() { return TILE_SIZE; }

    // Tile access
    Tile *getTile(int x, int y);
    const Tile *getTile(int x, int y) const;

    // Tile operations
    void setTile(int x, int y, TileType type);
    void damageTile(int x, int y, int damage);
    bool isSolid(int x, int y) const;

    // Coordinate conversion
    sf::Vector2i worldToGrid(float worldX, float worldY) const;
    sf::Vector2f gridToWorld(int gridX, int gridY) const;

    // Rendering
    void render(sf::RenderWindow &window, const sf::View &view);

    // Save/Load
    bool saveToFile(const std::string &filename);
    bool loadFromFile(const std::string &filename);
};

#endif
