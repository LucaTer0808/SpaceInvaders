#ifndef ENEMYLASERCONTROLLER_H
#define ENEMYLASERCONTROLLER_H

#include <SFML/Graphics.hpp>
#include <vector>

#include "../model/EnemyLaser.hpp"
#include "../model/Constants.hpp"
#include "../model/Player.hpp"
#include "../view/Layer.hpp"

/**
 * This class represents an EnemyLaserContorller and is defined by the EnemyLasers and the Player playign the game. It offers methods to move all the lasers down the screen,
 * free the stage of all EnemyLasers and add all living EnemyLasers to the layer
*/
class EnemyLaserController {
    public:

        /**
         * Constructor for the EnemyLaserController
         * @param enemyLasers the vector of EnemyLasers used by the game
         * @param player the Player currently playing the game
        */
        EnemyLaserController(std::vector<EnemyLaser>& enemyLasers, Player& player);

        /**
         * Moves all EnemyLasers down the screen in a pace depending on the level of the Player
        */
        void move_lasers();

        /**
         * Clears enemyLaseres and removes all EnemyLasers from the screen
        */
        void reset();

        /**
         * Adds all living EnemyLasers to the layer
         * @param layer the layer to add the lasers to
        */
        void add_all_to_layer(Layer& layer);

        /**
         * Calculates the speedup based on the level of the Player. the speedup doubles every 10 levels
        */
        float calculate_speedup();

    private:
        std::vector<EnemyLaser>& enemyLasers;
        Player& player;
};

#endif