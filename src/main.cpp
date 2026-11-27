#include <SFML/Graphics.hpp>
#include "player.hpp"

sf::Vector2u winSize({800, 600});

int main(){
    sf::RenderWindow window(sf::VideoMode(winSize), "Game");
    window.setFramerateLimit(60);

    Player player(winSize);

    sf::Clock clock;
    while (window.isOpen()){
        float dt = clock.restart().asSeconds();
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
        }
        player.handleInput(dt);
        player.update(dt);

        window.clear();
        player.draw(window);
        window.display();
    }
}