#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>
#include <SFML/Graphics.hpp>

#include "../../src/control/TextureManager.hpp"
#include "../../src/control/PlayerController.hpp"

#include "../../src/model/Player.hpp"
#include "../../src/model/Spacecraft.hpp"
#include "../../src/model/Alien.hpp"

TEST(PlayerControllerTest, testHasLost) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Texture& alienTexture = TextureManager::getInstance().get_spacecraft_texture();

    sf::Vector2f position1 = sf::Vector2f(0.0f, 0.0f);
    sf::Vector2f position2 = sf::Vector2f(100.0f, 100.0f);

    Player player = Player();
    Spacecraft spacecraft = Spacecraft(position1, spacecraftTexture);
    std::vector<Alien> aliens;
    aliens.emplace_back(position2, alienTexture);

    PlayerController controller = PlayerController(player, spacecraft, aliens);

    EXPECT_FALSE(controller.has_lost());

    spacecraft.set_position(position2);
    spacecraft.sync_visuals();

    EXPECT_TRUE(controller.has_lost());

    spacecraft.set_position(position1);
    spacecraft.sync_visuals();
    player.set_lives(0);

    EXPECT_TRUE(controller.has_lost());
}

TEST(PlayerControllerTest, testHasBeatenLevel) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Texture& alienTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    Player player = Player();
    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<Alien> aliens;
    aliens.emplace_back(position, alienTexture);

    PlayerController controller = PlayerController(player, spacecraft, aliens);

    EXPECT_FALSE(controller.has_beaten_level());

    aliens.clear();

    EXPECT_TRUE(controller.has_beaten_level());
}

TEST(PlayerControllerTest, testIncreaseLevel) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    Player player = Player();
    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<Alien> aliens;

    PlayerController controller = PlayerController(player, spacecraft, aliens);

    controller.increase_level();

    EXPECT_EQ(2, player.get_level());
}

TEST(PlayerControllerTest, testDecreaseLives) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    Player player = Player();
    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<Alien> aliens;

    PlayerController controller = PlayerController(player, spacecraft, aliens);

    controller.decrease_lives();

    EXPECT_EQ(2, player.get_lives());
}

TEST(PlayerControllerTest, testResetLives) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    Player player = Player();
    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<Alien> aliens;

    PlayerController controller = PlayerController(player, spacecraft, aliens);

    player.set_lives(35);
    controller.reset_lives();

    EXPECT_EQ(3, player.get_lives());
}

TEST(PlayerController, testReset) {
    sf::Texture& spacecraftTexture = TextureManager::getInstance().get_spacecraft_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    Player player = Player();
    Spacecraft spacecraft = Spacecraft(position, spacecraftTexture);
    std::vector<Alien> aliens;

    PlayerController controller = PlayerController(player, spacecraft, aliens);  

    player.set_level(254);
    player.set_lives(24);
    player.set_score(252525225);

    controller.reset();

    EXPECT_EQ(3, player.get_lives());
    EXPECT_EQ(1, player.get_level());
    EXPECT_EQ(0, player.get_score());
}

