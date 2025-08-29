#include "TextureManager.hpp"
#include <stdexcept>

TextureManager& TextureManager::getInstance() {
    static TextureManager instance; // Creates an instance if it does not exist yet
    return instance;
}

TextureManager::TextureManager() { // when constructing a TextureManager, all fonts and textures are immediately loaded
    if (!alien_texture.loadFromFile("assets/sprites/alien.png")) {
        throw std::runtime_error("Fehler beim Laden: assets/alien.png");
    }
    if (!spacecraft_texture.loadFromFile("assets/sprites/spacecraft.png")) {
        throw std::runtime_error("Fehler beim Laden: assets/spacecraft.png");
    }
    if (!allied_laser_texture.loadFromFile("assets/sprites/allied_laser.png")) {
        throw std::runtime_error("Fehler beim Laden: assets/laser.png");
    }
    if (!enemy_laser_texture.loadFromFile("assets/sprites/enemy_laser.png")) {
        throw std::runtime_error("Fehler beim Laden: assets/enemy_laser.png");
    }
    if (!spacecraft_with_shield_texture.loadFromFile("assets/sprites/spacecraft_with_shield.png")) {
        throw std::runtime_error("Fehler beim Laden: assets/spacecraft_with_shield.png");
    }
    if(!powerup_texture.loadFromFile("assets/sprites/powerup.png")) {
        throw std::runtime_error("Fehler beim Laden: assets/powerup.png");
    }
    if(!font.openFromFile("assets/fonts/DejaVuSansMono.ttf")) {
        throw std::runtime_error("Fehler beim Laden: fonts/DejaVuSansMono.ttf");
    }
}

sf::Texture& TextureManager::get_alien_texture() {
    return alien_texture;
}

sf::Texture& TextureManager::get_spacecraft_texture() {
    return spacecraft_texture;
}

sf::Texture& TextureManager::get_allied_laser_texture() {
    return allied_laser_texture;
}

sf::Texture& TextureManager::get_enemy_laser_texture() {
    return enemy_laser_texture;
}

sf::Texture& TextureManager::get_spacecraft_with_shield_texture() {
    return spacecraft_with_shield_texture;
}
sf::Texture& TextureManager::get_powerup_texture() {
    return powerup_texture;
}
sf::Font& TextureManager::get_font() {
    return font;
}
