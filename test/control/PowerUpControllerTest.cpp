#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>
#include <SFML/Graphics.hpp>

#include "../../src/control/TextureManager.hpp"
#include "../../src/control/PowerUpController.hpp"

#include "../../src/model/AlliedLaser.hpp"
#include "../../src/model/Spacecraft.hpp"
#include "../../src/model/PowerUp.hpp"
#include "../../src/model/Player.hpp"
#include "../../src/model/Constants.hpp"

TEST(PowerUpControllerTest, testMove) {
    sf::Texture& powerUpTexture = TextureManager::getInstance().get_powerup_texture();
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    std::vector<PowerUp> powerUps;
    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<AlliedLaser> alliedLasers;

    PowerUpController controller = PowerUpController(powerUps, spacecraft, alliedLasers);

    powerUps.emplace_back(position, powerUpTexture);
    powerUps.emplace_back(position, powerUpTexture);

    controller.move();

    for (PowerUp& powerUp : powerUps) {
        EXPECT_EQ(constants::POWERUP_SPEED, powerUp.get_position().y);
    }    

    powerUps.clear();
    powerUps.emplace_back(sf::Vector2f(0.0f, 1000.0f), powerUpTexture);
    powerUps.emplace_back(sf::Vector2f(0.0f, constants::VIEW_HEIGHT + constants::POWERUP_HEIGHT/2.0f - constants::POWERUP_SPEED + 2.0f), powerUpTexture); // should barely move out of bounds

    controller.move();

    EXPECT_EQ(0, static_cast<int>(powerUps.size()));
}

TEST(PowerUpControllerTest, testHit) {
    sf::Texture& powerUpTexture = TextureManager::getInstance().get_powerup_texture();
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Texture& alliedLaserTexture = TextureManager::getInstance().get_allied_laser_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    std::vector<PowerUp> powerUps;
    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<AlliedLaser> alliedLasers;

    PowerUpController controller = PowerUpController(powerUps, spacecraft, alliedLasers);

    powerUps.emplace_back(position, powerUpTexture);

    EXPECT_TRUE(controller.hit()); // because the PowerUp intersects the spacecraft
    EXPECT_EQ(0, static_cast<int>(powerUps.size()));

    sf::Vector2f position2 = sf::Vector2f(100.0f, 100.0f);
    sf::Vector2f position3 = sf::Vector2f(200.0f, 200.0f);

    powerUps.emplace_back(position3, powerUpTexture); // should NOT be deleted since there is no collision with laser or spacecraft!
    powerUps.emplace_back(position2, powerUpTexture);
    alliedLasers.emplace_back(position2, alliedLaserTexture);

    EXPECT_TRUE(controller.hit());
    EXPECT_EQ(1, static_cast<int>(powerUps.size()));
}

/* spawn_powerup can not be tested properly since it is based on propability! It works tho :)*/

TEST(PowerUpControllerTest, testReset) {
    sf::Texture& powerUpTexture = TextureManager::getInstance().get_powerup_texture();
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    std::vector<PowerUp> powerUps;
    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<AlliedLaser> alliedLasers;

    PowerUpController controller = PowerUpController(powerUps, spacecraft, alliedLasers);

    powerUps.emplace_back(position, powerUpTexture);
    powerUps.emplace_back(position, powerUpTexture);
    powerUps.emplace_back(position, powerUpTexture);

    controller.reset();

    EXPECT_EQ(0, static_cast<int>(powerUps.size()));

}