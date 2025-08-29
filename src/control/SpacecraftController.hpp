#ifndef SPACECRAFTCONTROLLER_H
#define SPACECRAFTCONTROLLER_H

#include <SFML/Window/Keyboard.hpp>
#include <SFML/Graphics.hpp>
#include <vector>

#include "../model/Spacecraft.hpp"
#include "../model/AlliedLaser.hpp"
#include "../model/EnemyLaser.hpp"
#include "../model/Alien.hpp"
#include "../model/Constants.hpp"
#include "TextureManager.hpp"

#include "../view/Layer.hpp"

/**
 * This class represents a SpacecraftController. It is defined by the Spacecraft and all Aliens and Lasers on the screen
 * and offers methods to move the spacecraft, let it shoot, activate and deactivate a shield, check for collision
 * and if the shield has ran out and to reset the Spacecraft and add it to the game layer.
*/
class SpacecraftController {
public:

    /**
     * Constructor for a SpaceController
     * @param spacecraft the spacecraft
     * @param aliens all aliends alive
     * @param enemyLasers all EnemyLasers on the screen
     * @param alliedLasers all AlliedLasers on the screen
    */
    SpacecraftController(Spacecraft& spacecraft, std::vector<Alien>& aliens, std::vector<EnemyLaser>& enemyLasers, std::vector<AlliedLaser>& alliedLasers);

    /**
     * Moves the Spacecraft either left or right
    */
    void move_spacecraft();

    /**
     * Checks if the Spacecraft has been hit by a laser
     * @returns true, if hit, false otherwise
    */
    bool hit_by_laser() const;

    /**
     * Lets the Spacecraft shoot
     * @param current_time the elapsed time to check if the shot cooldown has passed
    */
    void shoot(float current_time);

    /**
     * Resets the Spacecraft by resetting its position
    */
    void reset();

    /**
     * Activates the shield of the Spacecraft
     * @param current_time the time of shield activation. It will be later used to calculate
     * if the shield has ran out at the time of asking
    */
    void activate_shield(float current_time);

    /**
     * Checks if the shield of the Spacecraft has ran out
     * @param current_time the time of asking 
    */
    bool is_shield_still_active(float curent_time);

    /**
     * Deactivates the shield of the Spaceccraft
    */
    void deactivate_shield();

    /**
     * Adds the spacecraft to the Layer
     * @param layer the layer to add the Spacecraft to
    */
    void add_to_layer(Layer& layer);

private:
    Spacecraft& spacecraft;
    std::vector<Alien>& aliens;
    std::vector<EnemyLaser>& enemyLasers;
    std::vector<AlliedLaser>& alliedLasers;
};

#endif
