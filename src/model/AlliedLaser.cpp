#include "AlliedLaser.hpp"

AlliedLaser::AlliedLaser(const sf::Vector2f& position, const sf::Texture& texture) : Laser(position, texture) {}

void AlliedLaser::move() {
    position.y -= constants::ALLIED_LASER_SPEED;
}
