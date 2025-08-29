#ifndef GAME_H
#define GAME_H

#include <SFML/Graphics.hpp>
#include <vector>

#include "GameController.hpp"

#include "../model/Alien.hpp"
#include "../model/AlliedLaser.hpp"
#include "../model/EnemyLaser.hpp"
#include "../model/PowerUp.hpp"
#include "../model/Player.hpp"
#include "../model/Spacecraft.hpp"

#include "../view/Layer.hpp"

// Game class
class Game {

public:
    //initialize the game (window and controls)
    Game();

    // start the game
    void start();

private:
    // processes user input, returns true if window has been closed
    bool input();

    // updates all game elements
    void update(float time_passed);

    // draws the scene
    void draw();

    sf::RenderWindow window;
    sf::View view;
    Layer game_layer;

    std::vector<Alien> aliens;
    std::vector<AlliedLaser> alliedLasers; 
    std::vector<EnemyLaser> enemyLasers;
    std::vector<PowerUp> powerUps;
    Player player;
    Spacecraft spacecraft;

    GameController gameController;
};

#endif