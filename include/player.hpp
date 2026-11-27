#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "bullet.hpp"
#include "enemy.hpp"
#include "assets.hpp"

class Player{
    public:
        Player(sf::Vector2u winSize);
        void update(float dt);
        void spawnEnemies();
        void handleInput(float dt, sf::Vector2u winSize);
        void draw(sf::RenderTarget &target) const;
        
        sf::Vector2f getPos() const {return player.getPosition();}
    private:
        void shoot();

        std::vector<Bullet> bullets;
        std::vector<Enemy> enemies;
        float shootCD = 0.f;
        float spawnCD = 0.f;
        static constexpr float fireRate = 0.25f;

        float pSize = 25.f;
        sf::Vector2f pScale{2.f, 2.f};
        sf::Vector2f pPos;
        sf::Sprite player;
        sf::Angle pAngle = sf::degrees(0.f);
        float velocity = 0.f;
        float maxVel = 300.f;
        float damper = 1.f;
        float vSpeed = 200.f;
        float turnSpeed = 150.f;
        float pArea = 1000.f;
        int damage = 20;
};