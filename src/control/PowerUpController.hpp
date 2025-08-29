#ifndef POWERUPCONTROLLER_H
#define POWERUPCONTROLLER_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include "TextureManager.hpp"
#include "../model/PowerUp.hpp"
#include "../model/AlliedLaser.hpp"
#include "../model/Spacecraft.hpp"

#include "../view/Layer.hpp"

/**
 * This class represents a PowerUpController. It is defined by the PowerUps, the spacecraft and the allied lasers
 * and offers methods to move and spawn powerups, check for hits, reset the powerup vector and add all powerups to the drawing layer
*/
class PowerUpController {
    public:

        /**
         * Constructor for the PowerUpController
         * @param powerUps the power ups 
         * @param spacecraft the spacecraft 
         * @param alliedLasers all AlliedLasers currently on the screen
        */
        PowerUpController(std::vector<PowerUp>& powerUps, Spacecraft& spacecraft, std::vector<AlliedLaser>& alliedLasers);

        /**
         * Moves all living PowerUps down the screen
        */
        void move();

        /**
         * Checks for collision of the PowerUps between PowerUp, Spacecraft and AlliedLasers
        */
        bool hit();

        /**
         * Checks a propability, decides if a new PowerUp should be spawned or not and puts it into the vector
        */
        void spawn_powerup();

        /**
         * Resets the PowerUp vector by completely clearing it
        */
        void reset();

        /**
         * Adds all PowerUps to the layer
         * @param layer the layer to draw on
        */
        void add_all_to_layer(Layer& layer);
    
    private:
        std::vector<PowerUp>& powerUps;
        Spacecraft& spacecraft;
        std::vector<AlliedLaser>& alliedLasers;
    
        /**
         * Checks if a PowerUp has been hit by any AlliedLaser in the alliedLasers vector
        */
        bool hit_by_laser();

        /**
         * Checks if a PowerUp has been hit by the spacecraft itself
        */
        bool hit_by_spacecraft();

        /**
         * Checks if a PowerUp should be spawned
        */
        bool should_spawn_powerup();
};

#endif