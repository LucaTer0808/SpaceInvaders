#ifndef ALIENCONTROLLER_H
#define ALIENCONTROLLER_H

#include <vector>
#include <random>
#include <SFML/Graphics.hpp>
#include "TextureManager.hpp"
#include "../model/Alien.hpp"
#include "../model/AlliedLaser.hpp"
#include "../model/EnemyLaser.hpp"
#include "../model/PowerUp.hpp"
#include "../model/Player.hpp"
#include "../model/Direction.hpp"
#include "../model/Constants.hpp"

#include "../view/Layer.hpp"

/**
 * This class represents an AlienController. It is described by the Aliens, AlliedLasers, EnemyLasers, PowerUps and the Player playing the game. It offers methods to
 * move all aliens, let them shoot, determine wheter an Alien has been hit and to reset the stage in order to start the next level. It also offers a way to add all Aliens
 * to the displayed scene.
*/
class AlienController {
    public:
        /**
         * Constructor for the AlienController
         * @param aliens the vector of Aliens used by the game
         * @param alliedLasers the vector of AlliedLasers used by the game
         * @param enemyLasers the vector of EnemyLasers used by the game
         * @param powerUps the vector of PowerUps used by the game
         * @param player the Player playing the game
        */
        AlienController(std::vector<Alien>& aliens, std::vector<AlliedLaser>& alliedLasers, std::vector<EnemyLaser>& enemyLasers, std::vector<PowerUp>& powerUps, Player& player);
        
        /**
         * Moves all Aliens based on their current direction and whether they already hit the frame of the scene or not.
        */
        void move();

        /**
         * Decides for all Aliens whether they have been hit by an AlliedLaser and removes them from the vector
        */
        void has_been_hit();

        /**
         * Decides for all Aliens whether they are allowed to shoot and adds an EnemyLaser to the enemyLasers vector
        */
        void shoot();

        /**
         * Initiates the original array with all aliens from the beginning and places them in the original position
        */
        void reset();

        /**
         * Adds all Aliens to the layer
         * @param layer the layer of the game to display the aliens on
        */
        void add_all_to_layer(Layer& layer);
    
    private:
        std::vector<Alien>& aliens;
        std::vector<AlliedLaser>& alliedLasers;
        std::vector<EnemyLaser>& enemyLasers;
        std::vector<PowerUp>& powerUps;
        Player& player;
        Direction direction;
    
        /** Helper Methods to determine directions */

        /**
         * Evaluated wheter an aliens has hit the right border of the screen
         * @returns true, if a alien hit the border, false otherwise
        */
        bool hit_right_border();

        /**
         * Evaluates wheter an Alien has hit the left border of the screen
         * @return true, if an Alien hit the border, false otherwise
        */
        bool hit_left_border();
    
        /** Helper Methods to move aliens */

        /**
         * Moves all Aliens to the right. The distance is covered is based on the current level of the game
        */
        void move_aliens_right();

        /**
         * Moves all Aliens to the left. The distance is covered is based on the current level of the game
        */
        void move_aliens_left();

        /**
         * Moves all Aliens down
        */
        void move_aliens_down();
    
        /** More helper methods */

        /**
         * Populates the aliens vector and resets the position of each alien
        */
        void populate_vector();

        /**
         * Increases the points of the player if an Alien has been hit and destroyed
        */
        void increase_points();

        /**
         * Determines if an Alien is allowed to shoot. The propability increases by the speedup
         * @param speedup the value to increase the propability by.
        */
        bool should_alien_shoot(float speedup) const;

        /**
         * Calculated the speeedup. It doubles all 10 levels
        */
        float calculate_speedup() const;
};

#endif