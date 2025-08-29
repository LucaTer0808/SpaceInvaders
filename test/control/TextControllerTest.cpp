#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

#include "../../src/model/Player.hpp"
#include "../../src/control/TextController.hpp"

TEST(TextControllerTest, testAssembleStartText) {
    Player player = Player();

    TextController controller = TextController(player);

    sf::Text text = controller.assemble_start_text();

    std::string string = "Press SPACE to Start\nmove and shoot with the ARROW KEYS";

    EXPECT_EQ(string, text.getString().toAnsiString());
}

TEST(TextControllerTest, testAssemblePlayingTest) {
    Player player = Player();
    player.set_level(0);
    player.set_lives(0);
    player.set_score(0);

    TextController controller = TextController(player);

    sf::Text text1 = controller.assemble_playing_text();
    std::string string1 = "Lives: 0 / Level: 0 / Score: 0";

    player.set_level(255);

    sf::Text text2 = controller.assemble_playing_text();
    std::string string2 = "Lives: 0 / Level: 255 / Score: 0";

    player.set_lives(1234);

    sf::Text text3 = controller.assemble_playing_text();
    std::string string3 = "Lives: 1234 / Level: 255 / Score: 0";

    player.set_score(15236);

    sf::Text text4 = controller.assemble_playing_text();
    std::string string4 = "Lives: 1234 / Level: 255 / Score: 15236";

    EXPECT_EQ(string1, text1.getString().toAnsiString());
    EXPECT_EQ(string2, text2.getString().toAnsiString());
    EXPECT_EQ(string3, text3.getString().toAnsiString());
    EXPECT_EQ(string4, text4.getString().toAnsiString());
}

TEST(TextControllerTest, testAssembleEndTest) {
    Player player = Player();
    player.set_level(0);
    player.set_lives(0);
    player.set_score(0);

    TextController controller = TextController(player);

    sf::Text text1 = controller.assemble_end_text();
    std::string string1 = "You made it to level 0\nand managed to score 0 points!\nPress SPACE to play again!";

    player.set_level(25);

    sf::Text text2 = controller.assemble_end_text();
    std::string string2 = "You made it to level 25\nand managed to score 0 points!\nPress SPACE to play again!";

    player.set_score(12345);

    sf::Text text3 = controller.assemble_end_text();
    std::string string3 = "You made it to level 25\nand managed to score 12345 points!\nPress SPACE to play again!";

    EXPECT_EQ(string1, text1.getString().toAnsiString());
    EXPECT_EQ(string2, text2.getString().toAnsiString());
    EXPECT_EQ(string3, text3.getString().toAnsiString());
}