#ifndef CAMERA_H
#define CAMERA_H

#include <SFML/Graphics.hpp>

class Player; // Forward declaration

class Camera
{
private:
    sf::View view;
    sf::Vector2f targetPosition;

    // Camera settings
    float smoothing;
    float zoom;

    // Bounds (optional - pentru a nu ieși din hartă)
    sf::FloatRect bounds;
    bool useBounds;

public:
    Camera(float width, float height);

    // Update
    void update(float deltaTime, const sf::Vector2f &playerPos);
    void followPlayer(const Player *player, float deltaTime);

    // Setters
    void setPosition(float x, float y);
    void setSize(float width, float height);
    void setZoom(float z);
    void setSmoothing(float s) { smoothing = s; }
    void setBounds(const sf::FloatRect &b);

    // Getters
    const sf::View &getView() const { return view; }
    sf::Vector2f getPosition() const { return view.getCenter(); }
    sf::Vector2f getSize() const { return view.getSize(); }

    // Screen to world conversion
    sf::Vector2f screenToWorld(const sf::Vector2i &screenPos, const sf::RenderWindow &window) const;
};

#endif
