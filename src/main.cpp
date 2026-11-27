#include <SFML/Graphics.hpp>
#include "player.hpp"

sf::Vector2u winSize({800, 600});

int main(){
    sf::RenderWindow window(sf::VideoMode(winSize), "Game");
    window.setFramerateLimit(60);

    Player player(winSize);

    sf::View camera(sf::FloatRect({0.f, 0.f}, {800.f, 600.f}));

    sf::Clock clock;
    while (window.isOpen()){
        float dt = clock.restart().asSeconds();
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
        }
        player.handleInput(dt, winSize);
        player.update(dt);
        camera.setCenter(player.getPos());

        window.clear();
        window.setView(camera);
        player.draw(window);
        window.display();
    }
}