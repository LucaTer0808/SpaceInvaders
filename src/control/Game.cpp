#include "Game.hpp"

#include <SFML/Window/Keyboard.hpp>

#include "../model/Constants.hpp"

Game::Game() : window(sf::VideoMode({constants::VIEW_WIDTH, constants::VIEW_HEIGHT}), "Space Invaders"),
    view(sf::FloatRect(sf::Vector2f({0,0}), sf::Vector2f({constants::VIEW_WIDTH,constants::VIEW_HEIGHT}))),
    game_layer(window),
    aliens(),
    alliedLasers(),
    enemyLasers(),
    powerUps(),
    player(),
    spacecraft(sf::Vector2f(constants::SPACECRAFT_START_X, constants::SPACECRAFT_START_Y), TextureManager::getInstance().get_spacecraft_texture(), sf::Vector2f(constants::SPACECRAFT_HITBOX_X, constants::SPACECRAFT_HITBOX_Y)),
    gameController(aliens, alliedLasers, enemyLasers, powerUps, player, spacecraft) {
    // limit frame rate
    window.setFramerateLimit(constants::FRAME_RATE);

    // set the view (visible area) for our game
    game_layer.set_view(view);
}

void Game::start() {
    // The clock is needed to determine the shot cooldown, shiled duration etc... -> since the framearate is limited, there is no need to make the movement depend on elapsed
    sf::Clock clock;

    while (window.isOpen()) {
        // use overall time to also determine how long the user has played
        sf::Time current_time = clock.getElapsedTime();
 
        // handle input, check if window is still open
        if (!input()) {
            // update the scene according to the passed time
            update(current_time.asSeconds());
            // draw the scene
            draw();
        }
    }
}

// returns true, if the window has been closed
bool Game::input() {
    while (std::optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            // quit
            window.close();
            return true;
        }
    }
    return false;
}

void Game::update(float current_time) {
    gameController.iteration(current_time);
}

void Game::draw() {
    window.clear();

    game_layer.clear();
    gameController.add_to_layer(game_layer);
    game_layer.draw();

    window.display();
}
