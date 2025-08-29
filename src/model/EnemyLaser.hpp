#ifndef ENEMY_LASER_H
#define ENEMY_LASER_H

#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "Laser.hpp"

/**
 * This class represents an EnemyLaser entity which extends the Laser class. It offers methods
 * to move the EnemyLaser down the screen.
*/
class EnemyLaser : public Laser {
public:

    /**
     * Consctructor for the EnemyLaser class
     * @param position the position of the enemylaser
     * @param texture the texture of the enemylaser
    */
    EnemyLaser(const sf::Vector2f& position, const sf::Texture& texture);
    void move() override;
    void move(float speedup);
};

#endif // ENEMY_LASER_H