#include "Camera.h"
#include "Player.h"

Camera::Camera(float width, float height)
    : smoothing(5.0f),
      zoom(1.0f),
      useBounds(false)
{
    view.setSize(sf::Vector2f(width, height));
    view.setCenter(sf::Vector2f(width / 2, height / 2));
    targetPosition = view.getCenter();
}

void Camera::update(float deltaTime, const sf::Vector2f &playerPos)
{
    targetPosition = playerPos;

    // Smooth camera movement (lerp)
    sf::Vector2f currentPos = view.getCenter();
    sf::Vector2f newPos = currentPos + (targetPosition - currentPos) * smoothing * deltaTime;

    // Apply bounds if enabled
    if (useBounds)
    {
        sf::Vector2f halfSize = view.getSize() / 2.0f;

        if (newPos.x - halfSize.x < bounds.position.x)
            newPos.x = bounds.position.x + halfSize.x;
        if (newPos.x + halfSize.x > bounds.position.x + bounds.size.x)
            newPos.x = bounds.position.x + bounds.size.x - halfSize.x;
        if (newPos.y - halfSize.y < bounds.position.y)
            newPos.y = bounds.position.y + halfSize.y;
        if (newPos.y + halfSize.y > bounds.position.y + bounds.size.y)
            newPos.y = bounds.position.y + bounds.size.y - halfSize.y;
    }

    view.setCenter(newPos);
}

void Camera::followPlayer(const Player *player, float deltaTime)
{
    if (player)
    {
        update(deltaTime, player->getPosition());
    }
}

void Camera::setPosition(float x, float y)
{
    view.setCenter(sf::Vector2f(x, y));
    targetPosition = sf::Vector2f(x, y);
}

void Camera::setSize(float width, float height)
{
    view.setSize(sf::Vector2f(width, height));
}

void Camera::setZoom(float z)
{
    zoom = z;
    view.zoom(z);
}

void Camera::setBounds(const sf::FloatRect &b)
{
    bounds = b;
    useBounds = true;
}

sf::Vector2f Camera::screenToWorld(const sf::Vector2i &screenPos, const sf::RenderWindow &window) const
{
    return window.mapPixelToCoords(screenPos, view);
}
