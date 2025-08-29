#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <SFML/Graphics.hpp>

#include "../../src/model/AlliedLaser.hpp"
#include "../../src/model/EnemyLaser.hpp"
#include "../../src/model/Constants.hpp"

#include "../../src/control/TextureManager.hpp"

TEST(AlliedLaserTest, testMove) {
    sf::Texture& texture = TextureManager::getInstance().get_allied_laser_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);
    AlliedLaser laser = AlliedLaser(vector, texture);

    laser.move();

    EXPECT_EQ(laser.get_position().y, constants::ALLIED_LASER_SPEED * -1.0f);
}

TEST(EnemyLaserTest, testMove) {
    sf::Texture& texture = TextureManager::getInstance().get_allied_laser_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);
    EnemyLaser laser = EnemyLaser(vector, texture);

    laser.move(0.0f);

    EXPECT_EQ(laser.get_position().y, 0.0f);

    laser.move();

    EXPECT_EQ(laser.get_position().y, constants::ENEMY_LASER_SPEED);

    laser.move(2.0f);

    EXPECT_EQ(laser.get_position().y, constants::ENEMY_LASER_SPEED * 3.0f);
}