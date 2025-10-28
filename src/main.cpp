#include "stdafx.h"
#include "Renderer.h"
#include "Solver.h"
#include <iostream>

float getRandom() 
{
    return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

static sf::Color getColor(float t)
{
    const float r = sin(t);
    const float g = sin(t + 0.33f * 2.f * M_PI);
    const float b = sin (t + 0.66f * 2.f * M_PI);
    return {static_cast<uint8_t>(255.f * r * r),
            static_cast<uint8_t>(255.f * g * g),
            static_cast<uint8_t>(255.f * b * b)};

}

int main()
{
    const unsigned int window_width = static_cast<int>(WindowSize);
    const unsigned int window_height = static_cast<int>(WindowSize);
    const unsigned int max_objects = 8000;
    const float spawn_delay = 0.005f;
    const float min_radius = 5.f;
    const float max_radius = 5.f;
    const float spawn_velocity = 600.f;
    const float max_angle = M_PI / 2.f;
    const sf::Vector2f spawn_position = {WindowSize / 2, 100.f};

    sf::Clock clock, timer, fpsTimer;

    sf::ContextSettings settings;
    settings.antiAliasingLevel = 1;

    sf::RenderWindow window(sf::VideoMode({window_width, window_height}), "Particle simulation",
                            sf::State::Windowed, settings);
    window.setFramerateLimit(60);

    Renderer renderer(window);

    Solver solver;
    solver.setBoundary({static_cast<float>(window_width) / 2, static_cast<float>(window_height) / 2}, (static_cast<float>(window_width) - 20.f) / 2);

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
            float t = timer.getElapsedTime().asSeconds();
            float radius = min_radius + (max_radius - min_radius) * getRandom();
            auto& object = solver.addObject(spawn_position, radius);

            object.setColor(getColor(t));
            float angle = M_PI * 0.5f + max_angle * sin(3 * t);
            solver.setObjectVelocity(object, spawn_velocity * sf::Vector2f{cos(angle), sin(angle)});
            clock.restart();
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        {
            // float ratio = 1360.f / window.getSize().x;
            sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)) * WindowSize;
            solver.mousePull(mousePos);
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) solver.toggleGravityUp();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) solver.toggleGravityDown();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) solver.toggleGravityLeft();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) solver.toggleGravityRight();

        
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
        window.clear(sf::Color::Black);
        renderer.render(solver);
        renderer.renderFps(fpsTimer, solver.getObjects().size());
        window.display();
    }
}
