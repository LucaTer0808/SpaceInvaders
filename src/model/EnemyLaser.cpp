#include "EnemyLaser.hpp"

EnemyLaser::EnemyLaser(const sf::Vector2f& position, const sf::Texture& texture) : Laser(position, texture) {}

void EnemyLaser::move() {
    position.y += constants::ENEMY_LASER_SPEED;
}

void EnemyLaser::move(float speedup) {
    position.y += constants::ENEMY_LASER_SPEED * speedup;
}