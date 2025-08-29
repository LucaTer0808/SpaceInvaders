#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "../../src/model/Alien.hpp"
#include "../../src/model/Constants.hpp"
#include <SFML/Graphics.hpp>
#include "../../src/control/TextureManager.hpp"

TEST(AlienTest, testMoveRight) {
    TextureManager& manager = TextureManager::getInstance();
    sf::Texture& texture = manager.get_alien_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);
    Alien alien = Alien(vector, texture);

    alien.move_right(0.0f);

    EXPECT_EQ(alien.get_position().x, 0.0f);

    alien.move_right(1.0f);

    EXPECT_EQ(alien.get_position().x, constants::ALIEN_HORIZONTAL_SPEED);

    alien.move_right(2.0f);

    EXPECT_EQ(alien.get_position().x, constants::ALIEN_HORIZONTAL_SPEED * 3.0f);
}

TEST(AlienTest, testMoveLeft) {
    TextureManager& manager = TextureManager::getInstance();
    sf::Texture& texture = manager.get_alien_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);
    Alien alien = Alien(vector, texture);

    alien.move_left(0.0f);

    EXPECT_EQ(alien.get_position().x, 0.0f);

    alien.move_left(1.0f);

    EXPECT_EQ(alien.get_position().x, constants::ALIEN_HORIZONTAL_SPEED * -1.0f);

    alien.move_left(2.0f);

    EXPECT_EQ(alien.get_position().x, constants::ALIEN_HORIZONTAL_SPEED * -3.0f);
}

TEST(AlienTest, testMoveDown) {
    TextureManager& manager = TextureManager::getInstance();
    sf::Texture& texture = manager.get_alien_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);
    Alien alien = Alien(vector, texture);

    alien.move_down();

    EXPECT_EQ(alien.get_position().y, constants::ALIEN_VERTICAL_SPEED);
}

TEST(ObjectOnScreenTest, testSyncVisuals) { // only method of ObjectOnScreen that deserves testing
    TextureManager& manager = TextureManager::getInstance();
    sf::Texture& texture = manager.get_alien_texture();
    sf::Vector2f vector = sf::Vector2f(0.0f, 0.0f);
    Alien alien = Alien(vector, texture);

    alien.move_down();

    EXPECT_EQ(alien.get_sprite().getPosition().y, 0.0f);
    EXPECT_EQ(alien.get_hitbox().getPosition().y, 0.0f);

    alien.sync_visuals();

    EXPECT_EQ(alien.get_sprite().getPosition().y, constants::ALIEN_VERTICAL_SPEED);
    EXPECT_EQ(alien.get_hitbox().getPosition().y, constants::ALIEN_VERTICAL_SPEED);
}