#ifndef POWERUP_H
#define POWERUP_H

#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "ObjectOnScreen.hpp"

/**
 * This class represents a PowerUp. It offers methods to move the PowerUp down the screen
*/
class PowerUp : public ObjectOnScreen {
public:

    /**
     * Constructor for a PowerUp
     * @param position the position of the PowerUp
     * @param texture the texture of the PowerUp
    */
    PowerUp(const sf::Vector2f& position, const sf::Texture& texture);
    
    /**
     * Moves the PowerUp down the screen
    */
    void move();
};

#endif