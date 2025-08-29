#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "../../src/model/PowerUp.hpp"
#include "../../src/model/Constants.hpp"
#include <SFML/Graphics.hpp>
#include "../../src/control/TextureManager.hpp"

TEST(PowerUpTest, testMove) {
    sf::Texture& texture = TextureManager::getInstance().get_powerup_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);

    PowerUp powerUp = PowerUp(vector, texture);

    powerUp.move();

    EXPECT_EQ(powerUp.get_position().y, constants::POWERUP_SPEED);
}