#pragma once
#include "assets.hpp"
#include <SFML/Graphics.hpp>

enum class RockType {Big, Medium , Small, Attacker};

class Enemy{
    public:
        Enemy(RockType t, sf::Vector2f startPos);

        void update(float dt);
        void draw(sf::RenderTarget &target) const;

        void takeDamage(int damage);
        bool isDead() const {return health<=0.f;}
        void applyKnockBack(sf::Vector2f from, float strength);
        void addSpin (float degrees);

        RockType getType() const {return type;}
        static std::optional<RockType> smallerType(RockType t) {
            switch(t){
                case::RockType::Big:        return RockType::Medium;
                case::RockType::Medium:     return RockType::Small;
                default:                    return std::nullopt;
            }
        }

        sf::Vector2f getPosition() const {return rock.getPosition();}
        sf::FloatRect getBounds() const {return rock.getGlobalBounds();}
        
        void setColor(sf::Color color) {rockSprite.setColor(sf::Color(color)); }
    private:
        struct Stats { float radius; float health; float size; bool isAttack; };
        static constexpr Stats statsFor(RockType t){
            switch(t){
                case RockType::Attacker:    return{30.f, 100.f, 2.f, true};
                case RockType::Big:         return{40.f, 100.f, 3.f, false};
                case RockType::Medium:      return{30.f, 70.f, 2.f, false};
                case RockType::Small:       return{20.f, 40.f, 1.5f, false};
            }
            return {20.f, 40.f, 1.5f, false};
        }

        RockType type;
        sf::CircleShape rock;
        sf::Sprite rockSprite;

        sf::Vector2f driftVel;
        sf::Vector2f knockVel;
        float rotSpeed = 0.f;
        float health;
        static constexpr float rockDamper = 0.01f;
        static constexpr float knockDamper = 1.f;
        static constexpr float spinDamper = 0.1f;
        static constexpr float maxSpin = 120.f;
};