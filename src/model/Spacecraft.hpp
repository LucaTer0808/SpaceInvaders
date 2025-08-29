#ifndef SPACECRAFT_H
#define SPACECRAFT_H

#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "ObjectOnScreen.hpp"

/**
 * This class represents a Spacecraft and extends the ObjectOnScreen class. A Spacecraft is defined by all attributes from The ObjectOnScreen class
 * as well as a shield, the time of the last shot and the time of the shield activation
*/
class Spacecraft : public ObjectOnScreen {
public:

    /**
     * Constructor for a Spacecraft. The hitbox size is set according to the size of the texture
     * @param position the position of the Spacecraft
     * @param texture the textrue of the Spacecraft
    */
    Spacecraft(const sf::Vector2f& position, const sf::Texture& texture);

    /**
     * Constructor for a Spacecraft if you want to set a custom hitbox size
     * @param pos the position of the Spacecraft
     * @param texture the texture of the Spacecraft
     * @param hitbox_size the size of the hitbox of the Spacecraft
    */
    Spacecraft(const sf::Vector2f& pos, const sf::Texture& texture, const sf::Vector2f& hitbox_size);

    /**
     * Moves the Spacecraft to the right by increasing position.x
    */
    void move_right();

    /**
     * Moves the Spacecraft to the left by decreasing position.y
    */
    void move_left();

    /**
     * Alters the shield state
     * @param shield the shield stat as bool -> true represents activated shield, false deactivated shield
    */
    void set_shield(bool shield);

    /**
     * Tells whether the Spacecraft shield is active
     * @returns shield state as bool
    */
    bool has_shield() const;

    /**
     * Sets the time of the last shot to enable cooldown calculation
     * @param time_of_last_shot the time of the last shot as float
    */
    void set_time_of_last_shot(float time_of_last_shot);

    /**
     * Gets the time of the last shot to enable cooldown calculation
     * @returns time of last shot as float
    */
    float get_time_of_last_shot() const;

    /**
     * Decides wheter the cooldown of the shot as already ran out
     * @param current_time the current_time used to determine how much time passed since the last shot
     * @returns true, if the Spacecraft can shoot, false otherwise
    */
    bool can_shoot(float current_time) const;

    /**
     * Decides wheter the shield has ran out yet
     * @param current_time the current time to determine if enough time has passed to deactivate the shield
    */
    bool has_shield_ran_out(float current_time) const;

    /**
     * Gets the time of the last shield activation
     * @returns the time as float in seconds
    */
    float get_time_of_shield() const;

    /**
     * Sets the time of the last shield activation
     * @param time_of_shield the time in seconds as float of the last shield activation
    */
    void set_time_of_shield(float time_of_shieldd);

private:
    bool shield;
    float time_of_last_shot;
    float time_of_shield;
};

#endif