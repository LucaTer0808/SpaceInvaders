#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "../../src/model/Spacecraft.hpp"
#include "../../src/model/Constants.hpp"
#include <SFML/Graphics.hpp>
#include "../../src/control/TextureManager.hpp"

TEST(SpacecraftTest, testMoveRight) {
    sf::Texture& texture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);

    Spacecraft spacecraft = Spacecraft(vector, texture);

    spacecraft.move_right();

    EXPECT_EQ(constants::SPACECRAFT_SPEED, spacecraft.get_position().x);
}

TEST(SpacecraftTest, testMoveLeft) {
    sf::Texture& texture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);

    Spacecraft spacecraft = Spacecraft(vector, texture);

    spacecraft.move_left();

    EXPECT_EQ(constants::SPACECRAFT_SPEED * -1.0f, spacecraft.get_position().x);
}

TEST(SpacecraftTest, testCanShoot) {
    sf::Texture& texture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);

    Spacecraft spacecraft = Spacecraft(vector, texture);

    spacecraft.set_time_of_last_shot(100.0f);
    bool result = spacecraft.can_shoot(100.0f + constants::SPACECRAFT_SHOT_COOLDOWN - 0.1f);

    EXPECT_FALSE(result);

    bool result2 = spacecraft.can_shoot(100.0f + constants::SPACECRAFT_SHOT_COOLDOWN + 0.1f);

    EXPECT_TRUE(result2);

    bool result3 = spacecraft.can_shoot(100.0f + constants::SPACECRAFT_SHOT_COOLDOWN);

    EXPECT_TRUE(result3);
}

TEST(SpacecraftTest, testHasShieldRanOut) {
    sf::Texture& texture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);

    Spacecraft spacecraft = Spacecraft(vector, texture);

    spacecraft.set_time_of_shield(100.0f);
    bool result = spacecraft.has_shield_ran_out(100.0f + constants::SPACECRAFT_SHIELD_DURATION - 1.0f);

    EXPECT_FALSE(result);

    bool result2 = spacecraft.has_shield_ran_out(100.0f + constants::SPACECRAFT_SHIELD_DURATION + 1.0f);

    EXPECT_TRUE(result2);

    bool result3 = spacecraft.has_shield_ran_out(100.0f + constants::SPACECRAFT_SHIELD_DURATION);

    EXPECT_TRUE(result3);
}