#ifndef ALLIEDLASERCONTROLLER_H
#define ALLIEDLASERCONTROLLER_H

#include <SFML/Graphics.hpp>
#include <vector>

#include "../model/AlliedLaser.hpp"
#include "../view/Layer.hpp"

/**
 * This class represents an AlliedLaserController and is defined by the AlliedLasers. It offers methods to move all the lasers down the screen,
 * free the stage of all AlliedLasers and add all living AlliedLasers to the layer
*/
class AlliedLaserController {
    public:

        /** Spieltheorie
         * Constructor for the AlliedLaserController
         * @param alliedLasers the vector of AlliedLasers used by the game
        */
        AlliedLaserController(std::vector<AlliedLaser>& alliedLasers);

        /**
         * Moves all AlliedLasers down the screen
        */
        void move_lasers();

        /**
         * Clears the alliedLasers vector and removes all AlliedLasers from the screen
        */
        void reset();

        /**
         * Adds all living AlliedLasers in alliedLasers to the layer
         * @param layer the layer to add als AlliedLasers to
        */
        void add_all_to_layer(Layer& layer);

    private:
        std::vector<AlliedLaser>& alliedLasers;
};

#endif