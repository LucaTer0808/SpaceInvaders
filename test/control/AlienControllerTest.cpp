#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>
#include <SFML/Graphics.hpp>

#include "../../src/control/TextureManager.hpp"
#include "../../src/control/AlienController.hpp"

#include "../../src/model/Alien.hpp"
#include "../../src/model/AlliedLaser.hpp"
#include "../../src/model/EnemyLaser.hpp"
#include "../../src/model/PowerUp.hpp"
#include "../../src/model/Player.hpp"
#include "../../src/model/Constants.hpp"

TEST(AlienControllerTest, testMove) {
    sf::Texture& alienTexture = TextureManager::getInstance().get_alien_texture();
    sf::Vector2f position = sf::Vector2f(0.0f, 0.0f);

    std::vector<Alien> aliens;
    std::vector<AlliedLaser> alliedLasers;
    std::vector<EnemyLaser> enemyLasers;
    std::vector<PowerUp> powerUps;
    Player player = Player();

    AlienController controller = AlienController(aliens, alliedLasers, enemyLasers, powerUps, player);

    aliens.emplace_back(position, alienTexture);
    aliens.emplace_back(position, alienTexture);

    controller.move();

    for (Alien& alien : aliens) {
        EXPECT_EQ(constants::ALIEN_HORIZONTAL_SPEED, alien.get_position().x); // Tests whether the right movement is corretcly initiated
    }

    aliens.clear();
    aliens.emplace_back(sf::Vector2f(constants::VIEW_WIDTH + 100.0f, 0.0f), alienTexture);
    aliens.emplace_back(sf::Vector2f(constants::VIEW_WIDTH + 100.0f, 0.0f), alienTexture);

    controller.move(); // now they should have moved down and the next move should go left

    for (Alien& alien : aliens) {
        EXPECT_EQ(constants::ALIEN_VERTICAL_SPEED, alien.get_position().y);
    }

    aliens.clear();
    aliens.emplace_back(sf::Vector2f(300.0f, 0.0f), alienTexture);
    aliens.emplace_back(sf::Vector2f(300.0f, 0.0f), alienTexture);

    controller.move();

    for (Alien& alien : aliens) {
        EXPECT_EQ(300.0f - constants::ALIEN_HORIZONTAL_SPEED, alien.get_position().x);
    }

    aliens.clear();
    aliens.emplace_back(sf::Vector2f(-300.0f, 0.0f), alienTexture);
    aliens.emplace_back(sf::Vector2f(-300.0f, 0.0f), alienTexture); // should make the aliens hit the left bound and make them move down

    controller.move();

    for (Alien& alien : aliens) {
        EXPECT_EQ(constants::ALIEN_VERTICAL_SPEED, alien.get_position().y);
    }

    aliens.clear();
    aliens.emplace_back(position, alienTexture);
    aliens.emplace_back(position, alienTexture);

    controller.move(); // should move right again now

    for (Alien& alien : aliens) {
        EXPECT_EQ(constants::ALIEN_HORIZONTAL_SPEED, alien.get_position().x);
    }
}

TEST(AlienControllerTest, testReset) {
    sf::Texture& alienTexture = TextureManager::getInstance().get_alien_texture();

    std::vector<Alien> aliens;
    std::vector<AlliedLaser> alliedLasers;
    std::vector<EnemyLaser> enemyLasers;
    std::vector<PowerUp> powerUps;
    Player player = Player();

    AlienController controller = AlienController(aliens, alliedLasers, enemyLasers, powerUps, player);

    aliens.emplace_back(sf::Vector2f(constants::VIEW_WIDTH + 100.0f, 0.0f), alienTexture);
    controller.move(); // makes DIRECTION equal left

    controller.reset();

    EXPECT_EQ(constants::ALIEN_COLS * constants::ALIEN_ROWS, static_cast<int>(aliens.size())); // size normally gives a long unsigned int -> static cast to surpress warning while building

    EXPECT_EQ(constants::ALIEN_START_X, aliens[0].get_position().x);
    EXPECT_EQ(constants::ALIEN_START_Y, aliens[0].get_position().y);

    controller.move(); // moving direction should be right again after the reset

    EXPECT_EQ(constants::ALIEN_START_X + constants::ALIEN_HORIZONTAL_SPEED, aliens[0].get_position().x);
}

/* Since add to layer only calls layer.add_to_layer for every item, there is no need to test it in this setup */