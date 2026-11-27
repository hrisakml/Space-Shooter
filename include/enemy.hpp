#pragma once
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
    private:
        struct Stats { float radius; float health; };
        static constexpr Stats statsFor(RockType t){
            switch(t){
                case RockType::Big:         return{30.f, 100.f};
                case RockType::Medium:      return{20.f, 70.f};
                case RockType::Small:       return{10.f, 40.f};
            }
            return {10.f, 40.f};
        }

        RockType type;
        sf::CircleShape rock;
        sf::Vector2f shootPos;
        float velocity = 0.f;
        float damper = 0.5f;
        float health;
};