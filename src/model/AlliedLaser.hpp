#ifndef ALLIED_LASER_H
#define ALLIED_LASER_H

#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "Laser.hpp"

/**
 * This class represents an alliedlaser entity which extends the Laser class. It offers methods
 * to move the move the allied laser up the screen
*/
class AlliedLaser : public Laser {
public:

    /**
     * Constructor for an AlliedLaser
     * @param position the position of the AlliedLaser
     * @param texture the texture of the AlliedLaser
    */
    AlliedLaser(const sf::Vector2f& position, const sf::Texture& texture);

    /**
     * Move method that overrides the virtual move method from the laser class
    */
    void move() override;
};

#endif // ALLIED_LASER_H