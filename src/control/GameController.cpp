#include "GameController.hpp"

GameController::GameController(std::vector<Alien>& aliens, 
        std::vector<AlliedLaser>& alliedLasers, 
        std::vector<EnemyLaser>& enemyLasers, 
        std::vector<PowerUp>& powerUps,
        Player& player,
        Spacecraft& spacecraft
        ) : state(GameState::START),
            prepared(false),
            alienController(aliens, alliedLasers, enemyLasers,powerUps, player),
            alliedLaserController(alliedLasers),
            enemyLaserController(enemyLasers, player),
            playerController(player, spacecraft, aliens),
            powerUpController(powerUps, spacecraft, alliedLasers),
            spacecraftController(spacecraft, aliens, enemyLasers, alliedLasers),
            textController(player)
            {}

void GameController::iteration(float current_time) {
    switch(state) {
        case GameState::START:
            iteration_start();
            break;
        
        case GameState::PLAYING:
            iteration_playing(current_time);
            break;

        case GameState::END:
            iteration_end();
            break;
    }
}

void GameController::add_to_layer(Layer& layer) {
    switch (state) {
        case GameState::START:
            add_to_start_layer(layer);
            break;
        
        case GameState::PLAYING:
            add_to_playing_layer(layer);
            break;

        case GameState::END:
            add_to_end_layer(layer);
            break;
    }
}

void GameController::iteration_start() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) {
        if (!prepared) {
        prepare_game();
        prepared = true;
    }
        state = GameState::PLAYING;
        prepared = false;
    }
}

void GameController::iteration_playing(float current_time) {
    move_all_figures();
    shoot(current_time);
    hit(current_time);
    spawn();
    prepare_next_level();
    game_still_active();
}

void GameController::iteration_end() {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space)) { // hit space to play again!
        if (!prepared) {
        prepare_game();
        prepared = true;
    }
        state = GameState::PLAYING;
        prepared = false;
    }

}

void GameController::add_to_start_layer(Layer& layer) {
    textController.add_to_start_layer(layer);
}

void GameController::add_to_playing_layer(Layer& layer) { // the first think to be added is also the thing to be displayed on the bottom layer
    enemyLaserController.add_all_to_layer(layer);
    alliedLaserController.add_all_to_layer(layer);
    powerUpController.add_all_to_layer(layer);
    alienController.add_all_to_layer(layer);
    spacecraftController.add_to_layer(layer);
    textController.add_to_playing_layer(layer);
}

void GameController::add_to_end_layer(Layer& layer) {
    textController.add_to_end_layer(layer);
}

void GameController::move_all_figures() {
    alienController.move();
    alliedLaserController.move_lasers();
    enemyLaserController.move_lasers();
    powerUpController.move();
    spacecraftController.move_spacecraft();
}

void GameController::shoot(float current_time) {
    alienController.shoot();
    spacecraftController.shoot(current_time);
}

void GameController::hit(float current_time) {
    alienController.has_been_hit();
    if (spacecraftController.hit_by_laser()) {
        playerController.decrease_lives();
    }
    if (powerUpController.hit()) {
        spacecraftController.activate_shield(current_time);
    }
    if (!spacecraftController.is_shield_still_active(current_time)) {
        spacecraftController.deactivate_shield();
    }
}

void GameController::spawn() {
    powerUpController.spawn_powerup();
}

void GameController::prepare_next_level() {
    if (playerController.has_beaten_level()) {
        alienController.reset();
        alliedLaserController.reset();
        enemyLaserController.reset();
        powerUpController.reset();
        playerController.increase_level();
        playerController.reset_lives();
    }
}

void GameController::game_still_active() {
    if (playerController.has_lost()) {
        state = GameState::END;
    }
}

void GameController::prepare_game() {
        alienController.reset();
        alliedLaserController.reset();
        enemyLaserController.reset();
        powerUpController.reset();
        spacecraftController.reset();
        playerController.reset();
}
