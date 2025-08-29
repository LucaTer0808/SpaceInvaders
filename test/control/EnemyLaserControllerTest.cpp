#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>
#include <SFML/Graphics.hpp>

#include "../../src/control/TextureManager.hpp"
#include "../../src/control/EnemyLaserController.hpp"

#include "../../src/model/EnemyLaser.hpp"

TEST(EnemyLaserControllerTest, testMoveLasers) {
    
    sf::Texture& texture = TextureManager::getInstance().get_enemy_laser_texture();
    std::vector<EnemyLaser> enemyLasers;
    Player player = Player();

    EnemyLaserController controller = EnemyLaserController(enemyLasers, player);

    enemyLasers.emplace_back(sf::Vector2f(0.0f, 0.0f), texture);
    enemyLasers.emplace_back(sf::Vector2f(0.0f, 0.0f), texture);

    controller.move_lasers();

    for (EnemyLaser& laser : enemyLasers) {
        EXPECT_EQ(constants::ENEMY_LASER_SPEED, laser.get_position().y);
        EXPECT_EQ(constants::ENEMY_LASER_SPEED, laser.get_hitbox().getPosition().y);
    }

    player.set_level(11); // should double the speed of the laser

    controller.move_lasers();

    for (EnemyLaser& laser : enemyLasers) {
        EXPECT_EQ(constants::ENEMY_LASER_SPEED * 3.0f, laser.get_position().y);
        EXPECT_EQ(constants::ENEMY_LASER_SPEED * 3.0f, laser.get_hitbox().getPosition().y);
    }

    enemyLasers.clear();
    player.set_level(0);

    enemyLasers.emplace_back(sf::Vector2f(0.0f, 700.0f), texture); // should be deleted right away
    enemyLasers.emplace_back(sf::Vector2f(0.0f, constants::VIEW_HEIGHT - constants::ENEMY_LASER_SPEED + constants::LASER_HEIGHT/2.0f + 2.0f), texture);

    controller.move_lasers();

    EXPECT_EQ(0, static_cast<int>(enemyLasers.size()));
}

TEST(EnemyLaserControllerTest, testReset) {
    sf::Texture& texture = TextureManager::getInstance().get_enemy_laser_texture();
    std::vector<EnemyLaser> enemyLasers;
    Player player = Player();

    EnemyLaserController controller = EnemyLaserController(enemyLasers, player);

    enemyLasers.emplace_back(sf::Vector2f(0.0f, 0.0f), texture);
    enemyLasers.emplace_back(sf::Vector2f(0.0f, 0.0f), texture);

    controller.reset();

    EXPECT_EQ(0, static_cast<int>(enemyLasers.size()));
}