#include <algorithm>
#include <cmath>
#include "enemy.hpp"
#include "bullet.hpp"

Enemy::Enemy(RockType t, sf::Vector2f startPos)
    :type(t), rock(statsFor(t).radius), health(statsFor(t).health)
{
    rock.setOrigin(rock.getGeometricCenter());
    rock.setPosition(startPos);
    rock.setFillColor(sf::Color::White);
}

void Enemy::update(float dt){
    velocity *= std::exp(-damper * dt);
    if (std::abs(velocity) <= 0.01f) velocity = 0.f;
}

void Enemy::takeDamage(int damage){
    health -= damage;
}

void Enemy::knockBack(sf::Vector2f pPos, float dt){
    sf::Vector2f ePos = rock.getPosition();
    sf::Vector2f posDif = pPos - ePos;
    float angRad = std::atan2(posDif.y, posDif. x);

    sf::Vector2f foward(std::cos(angRad), std::sin(angRad));
    rock.move(-foward*velocity*dt);
}

void Enemy::draw(sf::RenderTarget &target) const{
    target.draw(rock);
}