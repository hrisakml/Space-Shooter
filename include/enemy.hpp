#pragma once
#include "assets.hpp"
#include <SFML/Graphics.hpp>

enum class RockType {Big, Medium , Small};

class Enemy{
    public:
        Enemy(RockType t, sf::Vector2f startPos);

        void update(float dt);
        void draw(sf::RenderTarget &target) const;

        void takeDamage(int damage);
        void knockBack(sf::Vector2f pPos, float dt);
        void setKnockBackVel(int velocity) {this->velocity = velocity;}
        bool isDead() const {return health<=0.f;}

        RockType getType() const {return type;}
        sf::Vector2f getPosition() const {return rock.getPosition();}
        sf::FloatRect getBounds() const {return rock.getGlobalBounds();}
        sf::Vector2f getShootPos() const {return shootPos;}
        void setShootPos(sf::Vector2f Pos) {this->shootPos = Pos;}
        void addRotSpeed(float rotSpeed) {if (rotSpeed <= 1) this->rotSpeed += rotSpeed;}
    private:
        struct Stats { float radius; float health; };
        struct SpriteStats { float size; };
        static constexpr Stats statsFor(RockType t){
            switch(t){
                case RockType::Big:         return{40.f, 100.f};
                case RockType::Medium:      return{30.f, 70.f};
                case RockType::Small:       return{20.f, 40.f};
            }
            return {20.f, 40.f};
        }
        static constexpr SpriteStats spriteStatsFor(RockType t){
            switch(t){
                case RockType::Big: return {3.f};
                case RockType::Medium: return {2.f};
                case RockType::Small: return {1.5f};
            }
            return {1.5f};
        }

        RockType type;
        sf::CircleShape rock;
        sf::Sprite rockSprite;
        sf::Vector2f shootPos;
        float velocity = 0.f;
        float rotSpeed = 0.f;
        float damper = 0.25f, rotDamper = 0.25f;
        float health;
};