#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>
#include <SFML/Graphics.hpp>

#include "../../src/control/TextureManager.hpp"
#include "../../src/control/SpacecraftController.hpp"

#include "../../src/model/AlliedLaser.hpp"
#include "../../src/model/Spacecraft.hpp"
#include "../../src/model/Alien.hpp"
#include "../../src/model/EnemyLaser.hpp"
#include "../../src/model/Constants.hpp"

/** move_spacecraft() can't be tested properly due to all Keyboard methods from SFML being static, but all the functions it orchestrates to have been. It works properly tho :)  */

TEST(SpacecraftControllerTest, testHitByLaser) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Texture& enemyLaserTexture = TextureManager::getInstance().get_enemy_laser_texture();
    sf::Vector2f position1 = sf::Vector2f(100.0, 100.0);
    sf::Vector2f position2 = sf::Vector2f(200.0, 200.0);

    Spacecraft spacecraft = Spacecraft(position1, spacecraftTexture);
    std::vector<Alien> aliens;
    std::vector<EnemyLaser> enemyLasers;
    std::vector<AlliedLaser> alliedLasers;

    SpacecraftController controller = SpacecraftController(spacecraft, aliens, enemyLasers, alliedLasers);

    enemyLasers.emplace_back(position1, enemyLaserTexture);
    enemyLasers.emplace_back(position2, enemyLaserTexture);

    spacecraft.set_shield(true);

    EXPECT_FALSE(controller.hit_by_laser()); // because of shield
    EXPECT_EQ(1, static_cast<int>(enemyLasers.size())); // hit laser should be deleted anyway, the other should stay

    enemyLasers.emplace_back(position1, enemyLaserTexture);
    spacecraft.set_shield(false);

    EXPECT_TRUE(controller.hit_by_laser()); // because no shield
    EXPECT_EQ(1, static_cast<int>(enemyLasers.size()));
}

/** 
 * Shoot() can't be tested properly without mocking interfaces due to all Keyboard methods from SFML being static.
 * It works tho :)
*/

TEST(SpacecraftControllerTest, testReset) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position1 = sf::Vector2f(constants::SPACECRAFT_START_X + 100.0f, constants::SPACECRAFT_START_Y + 100.0);
    sf::Vector2f startingPosition = sf::Vector2f(constants::SPACECRAFT_START_X, constants::SPACECRAFT_START_Y);

    Spacecraft spacecraft = Spacecraft(position1, spacecraftTexture);
    std::vector<Alien> aliens;
    std::vector<EnemyLaser> enemyLasers;
    std::vector<AlliedLaser> alliedLasers;

    SpacecraftController controller = SpacecraftController(spacecraft, aliens, enemyLasers, alliedLasers);

    spacecraft.set_time_of_last_shot(100.0f);
    spacecraft.set_shield(true);

    controller.reset();

    EXPECT_EQ(startingPosition, spacecraft.get_position());
    EXPECT_EQ(startingPosition.x, spacecraft.get_hitbox().getPosition().x);
    EXPECT_EQ(startingPosition.y, spacecraft.get_hitbox().getPosition().y);
    EXPECT_EQ(startingPosition.x, spacecraft.get_sprite().getPosition().x);
    EXPECT_EQ(startingPosition.y, spacecraft.get_sprite().getPosition().y);
    EXPECT_EQ(0.0f, spacecraft.get_time_of_last_shot());
    EXPECT_FALSE(spacecraft.has_shield());
}

TEST(SpacecraftControllerTest, testActivateShield) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(100.0f, 100.0);

    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<Alien> aliens;
    std::vector<EnemyLaser> enemyLasers;
    std::vector<AlliedLaser> alliedLasers;

    SpacecraftController controller = SpacecraftController(spacecraft, aliens, enemyLasers, alliedLasers);

    spacecraft.set_shield(false);
    spacecraft.set_time_of_shield(100.0f);

    controller.activate_shield(12345.6f);

    EXPECT_EQ(12345.6f, spacecraft.get_time_of_shield());
    EXPECT_TRUE(spacecraft.has_shield());
}

TEST(SpacecraftControllerTest, testIsShieldStillActive) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(100.0f, 100.0);

    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<Alien> aliens;
    std::vector<EnemyLaser> enemyLasers;
    std::vector<AlliedLaser> alliedLasers;

    SpacecraftController controller = SpacecraftController(spacecraft, aliens, enemyLasers, alliedLasers);

    spacecraft.set_shield(true);
    spacecraft.set_time_of_shield(100.0f);

    EXPECT_TRUE(controller.is_shield_still_active(100.0f));
    EXPECT_FALSE(controller.is_shield_still_active(100.0f + constants::SPACECRAFT_SHIELD_DURATION + 1.0f));

    spacecraft.set_shield(false);

    EXPECT_FALSE(controller.is_shield_still_active(100.0f));
}

TEST(SpacecraftControllerTest, testDeactivateShield) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(100.0f, 100.0);

    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<Alien> aliens;
    std::vector<EnemyLaser> enemyLasers;
    std::vector<AlliedLaser> alliedLasers;

    SpacecraftController controller = SpacecraftController(spacecraft, aliens, enemyLasers, alliedLasers);

    spacecraft.set_shield(true);
    spacecraft.set_time_of_shield(100.0f);

    controller.deactivate_shield();

    EXPECT_FALSE(spacecraft.has_shield());
    EXPECT_EQ(0.0f, spacecraft.get_time_of_shield());
}

/* I could not figure a way out to properly test the Textures since they dont offer a compare operator to user by EXPECT_EQ!*/