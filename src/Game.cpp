#include "Game.h"
#include <iostream>

// Initialize singleton
Game *Game::instance = nullptr;

Game::Game()
    : window(sf::VideoMode({1280, 720}), "Mini-Terraria 2D - BlockQuest"),
      running(true),
      deltaTime(0.0f)
{
    window.setFramerateLimit(60);

    // Initialize game objects
    world = std::make_unique<World>(100, 50);
    player = std::make_unique<Player>(400.0f, 100.0f);
    camera = std::make_unique<Camera>(1280, 720);
    ui = std::make_unique<UI>();

    std::cout << "Game initialized successfully!" << std::endl;
}

Game::~Game()
{
    std::cout << "Game shutting down..." << std::endl;
}

Game *Game::getInstance()
{
    if (instance == nullptr)
    {
        instance = new Game();
    }
    return instance;
}

void Game::run()
{
    while (window.isOpen() && running)
    {
        deltaTime = deltaClock.restart().asSeconds();

        processEvents();
        update();
        render();
    }
}

void Game::processEvents()
{
    while (std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
            running = false;
        }

        if (const auto *keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            if (keyPressed->code == sf::Keyboard::Key::Escape)
            {
                window.close();
                running = false;
            }

            // Inventory selection (keys 1-5)
            if (keyPressed->code >= sf::Keyboard::Key::Num1 &&
                keyPressed->code <= sf::Keyboard::Key::Num5)
            {
                int slot = static_cast<int>(keyPressed->code) - static_cast<int>(sf::Keyboard::Key::Num1);
                player->getInventory().selectSlot(slot);
            }
        }

        // Mouse input for mining/placing
        if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
        {
            sf::Vector2i mousePos = sf::Mouse::getPosition(window);
            sf::Vector2f worldPos = camera->screenToWorld(mousePos, window);
            sf::Vector2i gridPos = world->worldToGrid(worldPos.x, worldPos.y);

            if (mousePressed->button == sf::Mouse::Button::Left)
            {
                // Mine tile
                player->mineTile(world.get(), gridPos.x, gridPos.y);
            }
            else if (mousePressed->button == sf::Mouse::Button::Right)
            {
                // Place tile
                player->placeTile(world.get(), gridPos.x, gridPos.y);
            }
        }
    }
}

void Game::update()
{
    // Update player
    player->update(deltaTime, world.get());

    // Update camera to follow player
    camera->followPlayer(player.get(), deltaTime);

    // Update UI
    ui->update(player.get());
}

void Game::render()
{
    window.clear(sf::Color(135, 206, 235)); // Sky blue

    // Set camera view
    window.setView(camera->getView());

    // Render world
    world->render(window, camera->getView());

    // Render player
    player->render(window);

    // Reset to default view for UI
    window.setView(window.getDefaultView());

    // Render UI
    ui->render(window, player.get());

    window.display();
}
