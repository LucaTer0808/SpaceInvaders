#ifndef TEXTCONTROLLER_H
#define TEXTCONTROLLER_H

#include <SFML/Graphics.hpp>
#include <string>
#include "TextureManager.hpp"
#include "../model/Player.hpp"
#include "../model/Constants.hpp"
#include "../view/Layer.hpp"

/**
 * This class represents a TextController. It is defined by the player and offers methods to assemble the texts for
 * the start and end layer as well as the playing layer as well as methods to add those texts to the layer
*/
class TextController {
    public:

        /**
         * Constructor for the TextController
         * @param player the player currently playing the game
        */
        TextController(Player& player);

        /**
         * Adds the starting text to the starting layer
         * @param layer the layer to display the text on
        */
        void add_to_start_layer(Layer& layer);

        /**
         * Adds the playing text to the playing layer
         * @param layer the layer to display the text on
        */
        void add_to_playing_layer(Layer& layer);

        /**
         * Adds the end text to the end layer
         * @param layer the layer to display the text on
        */
        void add_to_end_layer(Layer& layer);

        /**
         * Assebmels the starting text. It gives information about how to controll and start the game
         * @returns the text as sf::Text
        */
        sf::Text assemble_start_text();

        /**
         * Assembles the playing text. It contains information about the lives, the level and the score
         * @returns the text as sf::Text
        */
        sf::Text assemble_playing_text();

        /**
         * Assembles the end text. It contains information about how to restart the game
         * @returns the text as sf::Text
        */
        sf::Text assemble_end_text();

    private:
        Player& player;
};

#endif