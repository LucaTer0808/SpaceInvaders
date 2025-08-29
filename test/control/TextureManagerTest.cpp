#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

#include "../../src/control/TextureManager.hpp"

TEST(TextureManagerTest, getInstanceTest) {
    TextureManager& manager = TextureManager::getInstance();

    EXPECT_NE(&manager, nullptr); // check if the first call of getInstance() gives a correct TextureManager

    TextureManager& manager2 = TextureManager::getInstance();

    EXPECT_NE(&manager2, nullptr); // check if the first second of getInstance() gives a correct TextureManager
}

/* Here again, i found no option to test whether given Textures equal each other! They work tho :)*/