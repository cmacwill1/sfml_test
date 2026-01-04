#include <SFML/Graphics.hpp>
#include <cmath>
#include <algorithm>
#include <cstdint>

int main()
{
    auto window = sf::RenderWindow(sf::VideoMode({1920u, 1080u}), "CMake SFML Project");
    window.setFramerateLimit(144);
    // Create a circle
    sf::CircleShape circle(50.f);
    circle.setFillColor(sf::Color::Green);
    // Position and velocity
    sf::Vector2f position(960.f, 540.f);
    sf::Vector2f velocity(300.f, 200.f);
    sf::Clock clock;
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }
        // Update
        float dt = clock.restart().asSeconds();
        position += velocity * dt;
        // Bounce off walls
        if (position.x < 0 || position.x + 100.f > 1920.f)
            velocity.x = -velocity.x;
        if (position.y < 0 || position.y + 100.f > 1080.f)
            velocity.y = -velocity.y;
        // Keep in bounds
        position.x = std::clamp(position.x, 0.f, 1820.f);
        position.y = std::clamp(position.y, 0.f, 980.f);
        circle.setPosition(position);
        // Cycle color based on time
        float time = clock.getElapsedTime().asSeconds();
        circle.setFillColor(sf::Color(
            static_cast<std::uint8_t>(127 + 127 * std::sin(time)),
            static_cast<std::uint8_t>(127 + 127 * std::sin(time + 2.0)),
            static_cast<std::uint8_t>(127 + 127 * std::sin(time + 4.0))
        ));
        // Draw
        window.clear(sf::Color::Black);
        window.draw(circle);
        window.display();
    }
}
