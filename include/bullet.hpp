#pragma once
#include <SFML/Graphics.hpp>

class Bullet{
    public:
        Bullet(sf::Vector2f startPos, sf::Angle angle);
        void update(float dt);
        void draw(sf::RenderTarget &target) const;

        bool isHit() const {return hit;}
        void markHit() {hit = true;}
        bool isExpired() const {return deSpawn <= 0.f;}

        sf::FloatRect getBounds() const {return bullet.getGlobalBounds();}
        sf::Vector2f getPos() const {return bullet.getPosition();}
    private:
        sf::RectangleShape bullet;
        static constexpr sf::Vector2f bulletSize{8.f, 8.f};
        sf::Vector2f velocity;

        static constexpr float lifeTime = 5.f;
        static constexpr float bulletSpeed = 500.f;
        float deSpawn = lifeTime;
        bool hit = false;
};