#include "TextController.hpp"

TextController::TextController(Player& player) : player(player) {}

sf::Text TextController::assemble_start_text() {
    sf::Font& font = TextureManager::getInstance().get_font();
    sf::Text text(font);
    text.setFillColor(sf::Color::White);

    std::string string = "Press SPACE to Start\nmove and shoot with the ARROW KEYS";

    text.setString(string);
    text.setCharacterSize(constants::START_AND_END_CHARACTER_SIZE);
    return text;
}

sf::Text TextController::assemble_playing_text() {
    sf::Font& font = TextureManager::getInstance().get_font();
    sf::Text text(font);
    text.setFillColor(sf::Color::White);

    std::string lives = std::to_string(player.get_lives());
    std::string level = std::to_string(player.get_level());
    std::string score = std::to_string(player.get_score());
    std::string string_to_display = "Lives: " + lives + " / Level: " + level + " / Score: " + score;

    text.setString(string_to_display);
    text.setCharacterSize(constants::PLAYING_CHARACTER_SIZE);
    return text;
}

sf::Text TextController::assemble_end_text() {
    sf::Font& font = TextureManager::getInstance().get_font();
    sf::Text text(font);
    text.setFillColor(sf::Color::White);

    std::string level = std::to_string(player.get_level());
    std::string score = std::to_string(player.get_score());

    std::string string = "You made it to level " + level + "\nand managed to score " + score + " points!\nPress SPACE to play again!";

    text.setString(string);
    text.setCharacterSize(constants::START_AND_END_CHARACTER_SIZE);
    return text;
}


void TextController::add_to_start_layer(Layer& layer) {
    sf::Text text = assemble_start_text();
    sf::FloatRect bounds = text.getGlobalBounds();
    text.setOrigin(sf::Vector2f(bounds.size.x / 2.0f, bounds.size.y / 2.0f));
    text.setPosition(sf::Vector2f(constants::VIEW_WIDTH/2.0f, constants::VIEW_HEIGHT/2.0f));
    layer.add_to_layer(text);
}

void TextController::add_to_playing_layer(Layer& layer) {
    sf::Text text = assemble_playing_text();
    text.setPosition(sf::Vector2f(0.0f,0.0f));
    layer.add_to_layer(text);
}

void TextController::add_to_end_layer(Layer& layer) {
    sf::Text text = assemble_end_text();
    sf::FloatRect bounds = text.getGlobalBounds();
    text.setOrigin(sf::Vector2f(bounds.size.x / 2.0f, bounds.size.y / 2.0f));
    text.setPosition(sf::Vector2f(constants::VIEW_WIDTH/2.0f, constants::VIEW_HEIGHT/2.0f));
    layer.add_to_layer(text);
}