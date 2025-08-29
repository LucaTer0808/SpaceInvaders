#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "../../src/model/Player.hpp"

TEST(PlayerTest, testAddToScore) {
    Player player = Player(); // initialized with 0 as score

    player.add_to_score(0);

    EXPECT_EQ(player.get_score(), 0);

    player.add_to_score(100);

    EXPECT_EQ(player.get_score(), 100);

    player.add_to_score(500);

    EXPECT_EQ(player.get_score(), 600);
}

TEST(PlayerTest, testSubtractFromScore) {
    Player player = Player();
    player.subtract_from_score(100);

    EXPECT_EQ(player.get_score(), -100);

    player.add_to_score(300);
    player.subtract_from_score(100);

    EXPECT_EQ(player.get_score(), 100);

    player.subtract_from_score(100);
    
    EXPECT_EQ(player.get_score(), 0);
}