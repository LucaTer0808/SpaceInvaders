#ifndef PLAYERCONTROLLER_H
#define PLAYERCONTROLLER_H

#include <vector>
#include <SFML/Graphics.hpp>
#include "../model/Alien.hpp"
#include "../model/Player.hpp"
#include "../model/Spacecraft.hpp"

/**
 * This class represents a PlayerController. It is defined by the player, the spacecraft and all Aliens and provides
 * logic to check if the player lost or has beaten the level. It also can increase, decrease or reset the lives of the player
 * or reset the player as a whole
*/
class PlayerController {
    public:

        /**
         * Constructor for a PlayerController
         * @param player the player currently playing the game
         * @param spacecarft the spacecraft 
         * @param aliens the aliens currently alive in the game
        */
        PlayerController(Player& player, Spacecraft& spacecraft, std::vector<Alien>& aliens);

        /**
         * Checks if the player has lost the game. He either has to be out of lives or the
         * spacecraft has to be hit by an alien
        */
        bool has_lost();

        /**
         * Checks if the player has beaten the level. The vector for aliens has to be empty
        */
        bool has_beaten_level();

        /**
         * Increases the players level
        */
        void increase_level();

        /**
         * Decreses the players level
        */
        void decrease_lives();

        /**
         * Sets the players lives to 3
        */
        void reset_lives();

        /**
         * Resets the player as a whole by setting his score to 0, his lives to 3 and his level to 1
        */
        void reset();

    private:
        Player& player;
        Spacecraft& spacecraft;
        std::vector<Alien>& aliens;

        /**
         * Checks if the player his out of lives
        */
        bool out_of_lives();

        /**
         * Checks if the spacecraft has been hit by an alien
        */
        bool hit_by_alien();
};

#endif