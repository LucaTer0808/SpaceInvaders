#ifndef ALIEN_H
#define ALIEN_H

#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "ObjectOnScreen.hpp"

/**
 * This class represents an alien entity which extends the ObjectOnScreen class. It offers methods
 * to move the alien in any desired direction except up
*/
class Alien : public ObjectOnScreen {
public:
    /**
     * Constructor for the alien class
     * @param position the position of the alien
     * @param texture the texture of the alien
    */
    Alien(const sf::Vector2f& position, const sf::Texture& texture);

    /**
     * Moves the alien to the right
     * @param speedup the speedup applied to the alien movement
    */
    void move_right(float speedup);

    /**
     * Moves the alien to the left
     * @param speedup the speedup applied to the alien movement
    */
    void move_left(float speedup);

    /**
     * Moves the alien down. No Speedup is applied since
     * the alien always moves "a row down"
    */
    void move_down();
};

#endif // ALIEN_H
