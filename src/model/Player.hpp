#ifndef PLAYER_H
#define PLAYER_H
#include <string>

/**
 * This class describes a Player of our game. A player is defined by the current lives (starts with 3), his current score and the current level.
 * It offers methods to get and set the lives, score and level as well as methods to increaese and d
*/
class Player {
    
public:     
        /**
         * Constructor for a player. Sets the lives to 3, the score to 0 and the level to 1
        */
        Player();
        
        /**
         * Sets the lives of the player
         * @param lives the lives to set
        */
        void set_lives(int lives);

        /**
         * Gets the lives of the player
         * @returns lives as int
        */
        int get_lives() const;

        /**
         * Icreases the lives by 1
        */
        void increase_lives();

        /**
         * Decreases the lives by 1
        */
        void decrease_lives();
    
        /**
         * Sets the score of the player
         * @param score the score as int
        */
        void set_score(int score);

        /**
         * Gets the score of the player
         * @return the score of the player as int
        */
        int get_score() const;

        /**
         * Increases the score by a certain amount
         * @param score_to_add the amount to add onto the score as int
        */
        void add_to_score(int score_to_add);

        /**
         * Decreases the score by a certain amount
         * @param score_to_subtract the amount to subtract from the score as int
        */
        void subtract_from_score(int score_to_subtract);
    
        /**
         * Sets the level of the player
         * @param level the level to set as int
        */
        void set_level(int level);

        /**
         * Gets the level of the player
         * @return the level as int
        */
        int get_level() const;

        /**
         * Increases the level by 1
        */
        void increase_level();

        /**
         * Decreases the level by 1
        */
        void decrease_level();
    
    
        private:
        int lives;
        int score;
        int level;
};

#endif
    