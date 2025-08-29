#include "PowerUp.hpp"

PowerUp::PowerUp(const sf::Vector2f& position, const sf::Texture& texture)
    : ObjectOnScreen(position, texture) {}

void PowerUp::move() {
    position.y += constants::POWERUP_SPEED;
}