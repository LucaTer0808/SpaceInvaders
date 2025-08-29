#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include "GameState.hpp"
#include "AlienController.hpp"
#include "AlliedLaserController.hpp"
#include "EnemyLaserController.hpp"
#include "PlayerController.hpp"
#include "PowerUpController.hpp"
#include "SpacecraftController.hpp"
#include "TextController.hpp"

#include <SFML/Graphics.hpp>
#include "../model/Alien.hpp"
#include "../model/AlliedLaser.hpp"
#include "../model/EnemyLaser.hpp"
#include "../model/PowerUp.hpp"
#include "../model/Player.hpp"
#include "../model/Spacecraft.hpp"

#include "../view/Layer.hpp"

/**
 * This class represents a GameController. A GameController is defined by its GameState, its preparation status as well as
 * an Controller for each argument passed in the constructor. It works as the main logic unit of the game and
 * orchestrates pieces of work to each subcontroller.
*/
class GameController {
    public:
        /**
         * Constructor for a GameController
         * @param aliens the vector of aliens
         * @param alliedLasers the vector of AlliedLasers
         * @param enemyLasers the vector of EnemyLasers
         * @param powerUps the vector of PowerUps
         * @param player the player currently playing the game
         * @param spacecraft the spacecraft 
         */
        GameController(std::vector<Alien>& aliens, 
        std::vector<AlliedLaser>& alliedLasers, 
        std::vector<EnemyLaser>& enemyLasers, 
        std::vector<PowerUp>& powerUps,
        Player& player,
        Spacecraft& spacecraft
        );

        /**
         * Performs an iteration of the game loop. An iteration is subdivided into smaller units of logic,
         * such as collision checks, moving objects on the screen, spawning new PowerUps or Lasers and
         * checking if the running condition of the game is still active
         * @param current_time the current time elapsed. It is used to calculate different times, e.g. the shield
         *                     timer of the spacecraft
        */
        void iteration(float current_time);
    
        /**
         * Performs an iteration before the Game has started. Includes logic to start the game
         * by pressing space
        */
        void iteration_start();

        /**
         * Performs an Iteration while playing the game. Contains the whole game logic.
         * @param current_time the current time elapsed after the start of the Game
        */
        void iteration_playing(float current_time);

        /**
         * Performs an Iteration before the game after the game has ended. Includes logic to restart
         * the game by pressing space and also to prepare a new instance of the game 
        */
        void iteration_end();
    
        /**
         * Prepares the game for a new run by resetting the stage and the player (setting lives to 3, level to 1 and score to 0)
        */
        void prepare_game();

        /**
         * Adds all drawable 
        */
        void add_to_layer(Layer& layer);

    private:
        GameState state;
        bool prepared;
        AlienController alienController;
        AlliedLaserController alliedLaserController;
        EnemyLaserController enemyLaserController;
        PlayerController playerController;
        PowerUpController powerUpController;
        SpacecraftController spacecraftController;
        TextController textController;

        /**
         * Adds all needed drawables to the start screen, such as the text that explains how to start
         * and controll the game
         * @param layer the game layer to draw all the drawables on
        */
        void add_to_start_layer(Layer& layer);

        /**
         * Adds all the needed drawables to the playing screen, to be specific all lasers, aliens, powerups
         * and the spacecraft
         * @param layer the game layer to draw all drawables on
         */
        void add_to_playing_layer(Layer& layer);

        /**
         * Adds all needed drawables to the end screen, such as the text that explains how to restart
         * and how much points the player scored. It also displays the reached level
         * @param layer the game layer to draw all the drawables on
        */
        void add_to_end_layer(Layer& layer);

        /**
         * Moves all figures on the screen. While the movement of the spacecraft depends on the key input,
         * all other figures on screen move in a scematic way on their own each iteration.
        */
        void move_all_figures();

        /**
         * Handles the shooting logic of the spacecraft and the aliens. 
         * @param current_time the current time elapsed in the game to calculate the shot cooldown of the spacecraft
        */
        void shoot(float current_time);

        /**
         * Handles the collision checks, such as Lasers hitting the Alien, the spacecraft or the PowerUps.
         * @param current_time the current time elapsed in the game to calculate the shield duration
        */
        void hit(float current_time);

        /**
         * Handles all random spawning such as the spawning of PowerUps
        */
        void spawn();

        /**
         * Prepare the next level by incrementing the players level and resetting the stage and the lives of the spacecraft
        */
        void prepare_next_level();

        /**
         * Checks the condition for the game to still be active. The player has to have at least 1 live and no alien is allowed
         * to touch the spacecraft
        */
        void game_still_active();
};

#endif