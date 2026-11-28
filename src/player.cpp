#include <cmath>
#include <algorithm>
#include <random>
#include "player.hpp"
#include "random.hpp"

Player::Player(sf::Vector2u winSize)
    : player(Assets::texture("/sprites/ship.png"))
{
    player.setOrigin(player.getLocalBounds().size / 2.f);
    pPos = {winSize.x / 2.f, winSize.y / 2.f};
    player.setPosition(pPos);
    player.setScale(pScale);
}

void Player::handleInput(float dt, sf::Vector2u winSize){
    using K = sf::Keyboard::Key;
    if (sf::Keyboard::isKeyPressed(K::W) && velocity <= maxVel) velocity += vSpeed * dt;
    if (sf::Keyboard::isKeyPressed(K::S) && velocity >= -maxVel) velocity -= vSpeed * dt;
    if (sf::Keyboard::isKeyPressed(K::D)) pAngle += sf::degrees(turnSpeed * dt);
    if (sf::Keyboard::isKeyPressed(K::A)) pAngle -= sf::degrees(turnSpeed * dt);

    shootCD -= dt;
    spawnCD -= dt;
    if (sf::Keyboard::isKeyPressed(K::Space) && shootCD <= 0.f){
        shoot();
        shootCD = fireRate;
    }

    if (sf::Keyboard::isKeyPressed(K::R) && spawnCD <= 0.f){
        enemies.emplace_back(RockType::Big, sf::Vector2f({getRandom(getPos().x - winSize.x / 2.f, getPos().x + winSize.x / 2.f), getRandom(getPos().y - winSize.y / 2.f, getPos().y + winSize.y / 2.f)}));
        enemies.emplace_back(RockType::Medium, sf::Vector2f({getRandom(getPos().x - winSize.x / 2.f, getPos().x + winSize.x / 2.f), getRandom(getPos().y - winSize.y / 2.f, getPos().y + winSize.y / 2.f)}));
        enemies.emplace_back(RockType::Small, sf::Vector2f({getRandom(getPos().x - winSize.x / 2.f, getPos().x + winSize.x / 2.f), getRandom(getPos().y - winSize.y / 2.f, getPos().y + winSize.y / 2.f)}));
        spawnCD = 2;
    }
}

void Player::shoot(){
    sf::Vector2f foward(std::cos(pAngle.asRadians()), std::sin(pAngle.asRadians()));
    sf::Vector2f spawnPos = player.getPosition() + foward * pSize;
    bullets.emplace_back(spawnPos, pAngle);
}

void Player::update(float dt){
    velocity *= std::exp(-damper * dt);
    if (abs(velocity) <= 0.01f) velocity = 0;

    sf::Vector2f foward(std::cos(pAngle.asRadians()), std::sin(pAngle.asRadians()));
    player.move(foward * velocity * dt);
    player.setRotation(pAngle + sf::degrees(90.f));

    //Bullets
    for (auto &b:bullets) b.update(dt);
    
    //Enemies
    std::vector<Enemy> spawned;
    for (auto &e:enemies){
        e.update(dt);

        if (e.isDead()){
            if (auto next = Enemy::smallerType(e.getType())){
                sf::Vector2f p = e.getPosition();
                spawned.emplace_back(*next, p + sf::Vector2f({getRandom(-40, 40), getRandom(-40, 40)}));
                spawned.emplace_back(*next, p + sf::Vector2f({getRandom(-40, 40), getRandom(-40, 40)}));
            }
        }
    }

    enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](const Enemy &e){
        return e.isDead();
    }), enemies.end());

    enemies.insert(enemies.end(),
        std::make_move_iterator(spawned.begin()),
        std::make_move_iterator(spawned.end()));

    //Collision
    for (auto &e:enemies){
        for (auto &b:bullets){
            if (e.isDead()) continue;
            if (e.getBounds().findIntersection(b.getBounds())){
                e.takeDamage(damage);
                e.applyKnockBack(b.getPos(), getRandom(25, 75));
                e.addSpin(getRandom(-5, 5));
                b.markHit();
                break;
            }
        }
    }
    bullets.erase(std::remove_if(bullets.begin(), bullets.end(), [](const Bullet &b){
        return b.isExpired() || b.isHit();
    }), bullets.end());
}

void Player::draw(sf::RenderTarget &target) const{
    target.draw(player);
    for (const auto &b:bullets) b.draw(target);
    for (const auto &e:enemies) e.draw(target);
}