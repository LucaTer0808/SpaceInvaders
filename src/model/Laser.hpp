#ifndef LASER_H
#define LASER_H

#include <SFML/Graphics.hpp>
#include "ObjectOnScreen.hpp"

/**
 * This abstract class represents a Laser and extends the ObjectOnScreen class. It is used to model a Laser and offers a virtual desctructor
 * as well as a virtual move method that is implemented by the inheriting classes EnemyLaser and AlliedLaser
*/
class Laser : public ObjectOnScreen {
public:
    /**
     * Constructor for a Laser. The laser itself can not be instantiated
     * @param position the position of the laser
     * @param texture the texture of the laser
    */
    Laser(const sf::Vector2f& position, const sf::Texture& texture);
    
    /**
     * Virtual descructor
    */
    virtual ~Laser() = default;

    /**
     * Virtual move method that has to be implemented by the inheriting classes. It makes the Laser class abstract
    */
    virtual void move() = 0;
};

#endif // LASER_H
