#include "UI.h"
#include "Player.h"
#include "Tile.h"
#include <sstream>

UI::UI() : scale(1.0f)
{
    initialize();
}

UI::~UI()
{
}

void UI::initialize()
{
    // Health bar setup
    healthBarBackground.setSize(sf::Vector2f(200, 20));
    healthBarBackground.setPosition(sf::Vector2f(20, 20));
    healthBarBackground.setFillColor(sf::Color(50, 50, 50));
    healthBarBackground.setOutlineThickness(2);
    healthBarBackground.setOutlineColor(sf::Color::White);

    healthBarFill.setSize(sf::Vector2f(200, 20));
    healthBarFill.setPosition(sf::Vector2f(20, 20));
    healthBarFill.setFillColor(sf::Color::Red);

    // Inventory slots setup
    inventorySlots.resize(10);
    for (int i = 0; i < 10; i++)
    {
        inventorySlots[i].setSize(sf::Vector2f(40, 40));
        inventorySlots[i].setPosition(sf::Vector2f(20 + i * 45, 60));
        inventorySlots[i].setFillColor(sf::Color(100, 100, 100, 150));
        inventorySlots[i].setOutlineThickness(2);
        inventorySlots[i].setOutlineColor(sf::Color::White);
    }

    // Selection indicator
    selectionIndicator.setSize(sf::Vector2f(40, 40));
    selectionIndicator.setFillColor(sf::Color::Transparent);
    selectionIndicator.setOutlineThickness(3);
    selectionIndicator.setOutlineColor(sf::Color::Yellow);
}

bool UI::loadFont(const std::string &fontPath)
{
    bool success = font.openFromFile(fontPath);
    if (success)
    {
        // Initialize text objects now that font is loaded
        debugText.emplace(font, "", 14);
        debugText->setFillColor(sf::Color::White);
        debugText->setPosition(sf::Vector2f(20, 110));

        inventoryText.emplace(font, "", 12);
        inventoryText->setFillColor(sf::Color::White);
    }
    return success;
}

void UI::update(const Player *player)
{
    if (!player)
        return;

    // Update health bar
    float healthPercent = static_cast<float>(player->getHealth()) / player->getMaxHealth();
    healthBarFill.setSize(sf::Vector2f(200 * healthPercent, 20));

    // Update selection indicator
    int selectedSlot = player->getInventory().getSelectedSlot();
    selectionIndicator.setPosition(inventorySlots[selectedSlot].getPosition());
}

void UI::render(sf::RenderWindow &window, const Player *player)
{
    if (!player)
        return;

    renderHealthBar(window, player);
    renderInventory(window, player);
    renderDebugInfo(window, player);
}

void UI::renderHealthBar(sf::RenderWindow &window, const Player *player)
{
    window.draw(healthBarBackground);
    window.draw(healthBarFill);

    // Health text (if font loaded)
    if (font.getInfo().family != "")
    {
        std::stringstream ss;
        ss << player->getHealth() << "/" << player->getMaxHealth();
        sf::Text healthText(font, ss.str(), 14);
        healthText.setFillColor(sf::Color::White);
        healthText.setPosition(sf::Vector2f(25, 22));
        window.draw(healthText);
    }
}

void UI::renderInventory(sf::RenderWindow &window, const Player *player)
{
    // Draw slots
    for (size_t i = 0; i < inventorySlots.size(); i++)
    {
        window.draw(inventorySlots[i]);

        // Draw item in slot
        const auto &slot = player->getInventory().getSlot(i);
        if (slot.count > 0)
        {
            // Draw colored square representing item
            sf::RectangleShape itemRect(sf::Vector2f(30, 30));
            itemRect.setPosition(sf::Vector2f(
                inventorySlots[i].getPosition().x + 5,
                inventorySlots[i].getPosition().y + 5));
            itemRect.setFillColor(Tile::getColorForType(slot.type));
            window.draw(itemRect);

            // Draw count (if font loaded)
            if (font.getInfo().family != "")
            {
                sf::Text countText(font, std::to_string(slot.count), 12);
                countText.setFillColor(sf::Color::White);
                countText.setPosition(sf::Vector2f(
                    inventorySlots[i].getPosition().x + 25,
                    inventorySlots[i].getPosition().y + 25));
                window.draw(countText);
            }
        }

        // Draw slot number
        if (font.getInfo().family != "")
        {
            sf::Text slotText(font, std::to_string(i + 1), 10);
            slotText.setFillColor(sf::Color::White);
            slotText.setPosition(sf::Vector2f(
                inventorySlots[i].getPosition().x + 2,
                inventorySlots[i].getPosition().y + 2));
            window.draw(slotText);
        }
    }

    // Draw selection indicator
    window.draw(selectionIndicator);
}

void UI::renderDebugInfo(sf::RenderWindow &window, const Player *player)
{
    if (debugText.has_value())
    {
        std::stringstream ss;
        ss << "Position: (" << static_cast<int>(player->getPosition().x)
           << ", " << static_cast<int>(player->getPosition().y) << ")\n";
        ss << "Health: " << player->getHealth() << "/" << player->getMaxHealth() << "\n";
        ss << "Total Items: " << player->getInventory().getTotalItems();

        debugText->setString(ss.str());
        window.draw(*debugText);
    }
}
