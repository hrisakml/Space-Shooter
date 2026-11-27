#include <algorithm>
#include <cmath>
#include <random>
#include "enemy.hpp"
#include "bullet.hpp"

float getRandomAngle(int x, int y){
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(x, y);

    return dist(gen);
}

Enemy::Enemy(RockType t, sf::Vector2f startPos)
    :type(t), rock(statsFor(t).radius), health(statsFor(t).health), 
    rockSprite(Assets::texture("/sprites/asteroid.png"))
{
    rock.setOrigin(rock.getGeometricCenter());
    rock.setPosition(startPos);
    rock.setFillColor(sf::Color(255, 255, 255, 0));

    float s = spriteStatsFor(t).size;
    rockSprite.setOrigin(rockSprite.getLocalBounds().size / 2.f);
    rockSprite.setScale({s, s});
    rockSprite.setPosition(startPos);
    rockSprite.setRotation(sf::degrees(getRandomAngle(0, 180)));
}

void Enemy::update(float dt){
    velocity *= std::exp(-damper * dt);
    rotSpeed *= std::exp(-rotDamper * dt);
    if (std::abs(velocity) <= 0.01f) velocity = 0.f;
    if (std::abs(rotSpeed) <= 0.01f) rotSpeed = 0.f;

    rockSprite.setPosition(rock.getPosition());
    rockSprite.rotate(sf::degrees(rotSpeed));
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
    target.draw(rockSprite);
    target.draw(rock);
}