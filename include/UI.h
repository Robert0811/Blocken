#ifndef UI_H
#define UI_H

#include <SFML/Graphics.hpp>
#include <optional>

class Player; // Forward declaration

class UI
{
private:
    // Font
    sf::Font font;

    // Health bar
    sf::RectangleShape healthBarBackground;
    sf::RectangleShape healthBarFill;

    // Inventory display
    std::vector<sf::RectangleShape> inventorySlots;
    sf::RectangleShape selectionIndicator;

    // Text (optional since font may not be loaded)
    std::optional<sf::Text> debugText;
    std::optional<sf::Text> inventoryText;

    // Settings
    float scale;

public:
    UI();
    ~UI();

    // Initialization
    bool loadFont(const std::string &fontPath);
    void initialize();

    // Update
    void update(const Player *player);

    // Rendering
    void render(sf::RenderWindow &window, const Player *player);
    void renderHealthBar(sf::RenderWindow &window, const Player *player);
    void renderInventory(sf::RenderWindow &window, const Player *player);
    void renderDebugInfo(sf::RenderWindow &window, const Player *player);

    // Helpers
    void setScale(float s) { scale = s; }
};

#endif
