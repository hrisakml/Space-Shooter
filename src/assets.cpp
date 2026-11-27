#include "assets.hpp"
#include <map>
#include <stdexcept>

namespace Assets {

const sf::Texture& texture(const std::string& name){
    static std::map<std::string, sf::Texture> cache;

    auto it = cache.find(name);
    if (it == cache.end()){
        sf::Texture t;
        if (!t.loadFromFile("assets/" + name))
            throw std::runtime_error("Cannot load texture " + name);
        it = cache.emplace(name, std::move(t)).first;
    }
    return it->second;
}
}