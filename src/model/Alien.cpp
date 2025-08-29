// Alien.cpp
#include "Alien.hpp"
#include <random>

Alien::Alien(const sf::Vector2f& position, const sf::Texture& texture) : ObjectOnScreen(position, texture) {}

void Alien::move_right(float speedup) {
    position.x += constants::ALIEN_HORIZONTAL_SPEED * speedup;
}

void Alien::move_left(float speedup) {
    position.x -= constants::ALIEN_HORIZONTAL_SPEED * speedup;
}

void Alien::move_down() {
    position.y += constants::ALIEN_VERTICAL_SPEED;
}


