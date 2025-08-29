#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>
#include <SFML/Graphics.hpp>

#include "../../src/control/TextureManager.hpp"
#include "../../src/control/AlliedLaserController.hpp"

#include "../../src/model/AlliedLaser.hpp"

TEST(AlliedLaserControllerTest, testMoveLasers) {

    sf::Texture& texture = TextureManager::getInstance().get_allied_laser_texture();
    std::vector<AlliedLaser> alliedLasers;

    AlliedLaserController controller = AlliedLaserController(alliedLasers);

    alliedLasers.emplace_back(sf::Vector2f(0.0f, 500.0f), texture);
    alliedLasers.emplace_back(sf::Vector2f(0.0f, 500.0f), texture);

    controller.move_lasers();

    for (AlliedLaser& laser : alliedLasers) {
        EXPECT_EQ(500.0f - constants::ALLIED_LASER_SPEED, laser.get_position().y);
        EXPECT_EQ(500.0f - constants::ALLIED_LASER_SPEED, laser.get_hitbox().getPosition().y); // just to make sure that sync_visuals was called
    }

    alliedLasers.clear();

    alliedLasers.emplace_back(sf::Vector2f(0.0f, -constants::LASER_HEIGHT/2.0f + constants::ALLIED_LASER_SPEED - 2.0f), texture); // to make sure that the last move barely makes the laser travel out of bounds
    alliedLasers.emplace_back(sf::Vector2f(0.0f, -100.0f), texture); // to make sure that the laser is now out of bounds

    controller.move_lasers();

    EXPECT_EQ(0, static_cast<int>(alliedLasers.size()));
}

TEST(AlliedLaserControllerTest, testReset) {
    sf::Texture& texture = TextureManager::getInstance().get_allied_laser_texture();
    std::vector<AlliedLaser> alliedLasers;

    AlliedLaserController controller = AlliedLaserController(alliedLasers);

    alliedLasers.emplace_back(sf::Vector2f(0.0f, 0.0f), texture);
    alliedLasers.emplace_back(sf::Vector2f(0.0f, 0.0f), texture);

    controller.reset();

    EXPECT_EQ(0, static_cast<int>(alliedLasers.size()));
}