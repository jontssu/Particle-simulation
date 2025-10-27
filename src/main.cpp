#include "stdafx.h"
#include "Renderer.h"
#include "Solver.h"
#include <iostream>

int main()
{
    const unsigned int window_width = 800;
    const unsigned int window_height = 800;
    const unsigned int max_objects = 100;
    const float spawn_delay = 0.05f;
    const sf::Vector2f spawn_position = {400.f, 200.f};

    sf::Clock clock;

    sf::ContextSettings settings;
    settings.antiAliasingLevel = 1;

    sf::RenderWindow window(sf::VideoMode({window_width, window_height}), "Particle simulation",
                            sf::State::Windowed, settings);
    window.setFramerateLimit(60);

    Renderer renderer(window);

    Solver solver;
    solver.setBoundary({window_width / 2, window_height / 2}, (window_width - 20.f) / 2);

    while (window.isOpen())
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
            {
                if (keyPressed->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
            }
        }
        if (solver.getObjects().size() < max_objects && clock.getElapsedTime().asSeconds() >= spawn_delay)
        {
            clock.restart();
            auto& object = solver.addObject(spawn_position, 10.f);
            solver.setObjectVelocity(object, {500.f, 50.f});
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        {
            float ratio = 800.f / window.getSize().x;
            sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)) * ratio;
            solver.mousePull(mousePos);
        }
        
        // if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
        // {
        //     float ratio = 840.f / window.getSize().x;
        //     sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)) * ratio;
        //     solver.mousePull(mousePos);
        // }
        // if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Right))
        // {
        //     float ratio = 840.f / window.getSize().x;
        //     sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)) * ratio;
        //     solver.mousePush(mousePos);
        // }

        solver.update();
        window.clear(sf::Color::White);
        renderer.render(solver);
        window.display();
    }
}
