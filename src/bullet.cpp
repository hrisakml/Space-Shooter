#include <cmath>
#include "bullet.hpp"

Bullet::Bullet(sf::Vector2f startPos, sf::Angle angle)
    :bullet(bulletSize),
    velocity(std::cos(angle.asRadians()) * bulletSpeed,
            std::sin(angle.asRadians()) * bulletSpeed)
{
    bullet.setOrigin(bulletSize / 2.f);
    bullet.setPosition(startPos);
    bullet.setRotation(angle);
    bullet.setFillColor(sf::Color(255, 0, 0));
}

void Bullet::update(float dt){
    bullet.move(velocity * dt);
    deSpawn -= dt;
}

void Bullet::draw(sf::RenderTarget &target) const{
    target.draw(bullet);
}