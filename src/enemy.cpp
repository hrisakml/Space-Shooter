#include <algorithm>
#include <cmath>
#include "enemy.hpp"
#include "bullet.hpp"
#include "random.hpp"

Enemy::Enemy(RockType t, sf::Vector2f startPos)
    :type(t), rock(statsFor(t).radius), health(statsFor(t).health), 
    rockSprite(Assets::texture("/sprites/asteroid.png"))
{
    rock.setOrigin(rock.getGeometricCenter());
    rock.setPosition(startPos);
    rock.setFillColor(sf::Color(255, 255, 255, 0));

    float s = statsFor(t).size;
    rockSprite.setOrigin(rockSprite.getLocalBounds().size / 2.f);
    rockSprite.setScale({s, s});
    rockSprite.setPosition(startPos);

    driftVel = sf::Vector2f{getRandom(10, 30), 0.f}.rotatedBy(sf::degrees(getRandom(0, 360)));
    rotSpeed = getRandom(-30, 30);
}

void Enemy::update(float dt){
    driftVel *= std::exp(-rockDamper * dt);
    rotSpeed *= std::exp(-rockDamper * dt);
    knockVel *= std::exp(-knockDamper * dt);
    if (knockVel.lengthSquared() < 1.f) knockVel = {0.f, 0.f};
    rotSpeed *= std::exp(-spinDamper * dt);

    rock.move((driftVel + knockVel) * dt);
    rockSprite.setPosition(rock.getPosition());
    rockSprite.rotate(sf::degrees(rotSpeed * dt));
}

void Enemy::applyKnockBack(sf::Vector2f from, float strength){
    sf::Vector2f dif = rock.getPosition() - from;
    if (dif.lengthSquared() < 0.0001f) return;
    knockVel += dif.normalized() * strength / statsFor(type).size;
}

void Enemy::addSpin(float degrees){
    if (std::abs(rotSpeed) <= 4.f) 
        rotSpeed = std::clamp(rotSpeed + degrees, -maxSpin, maxSpin);
}

void Enemy::takeDamage(int damage){
    health -= damage;
}

void Enemy::draw(sf::RenderTarget &target) const{
    target.draw(rockSprite);
    target.draw(rock);
}