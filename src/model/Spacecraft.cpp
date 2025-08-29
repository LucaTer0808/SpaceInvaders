#include "Spacecraft.hpp"

Spacecraft::Spacecraft(const sf::Vector2f& position, const sf::Texture& texture) : ObjectOnScreen(position, texture), shield(false), time_of_last_shot(0.f), time_of_shield(0.f) {}

Spacecraft::Spacecraft(const sf::Vector2f& pos, const sf::Texture& texture, const sf::Vector2f& hitbox_size) : ObjectOnScreen(position, texture, hitbox_size), shield(false), time_of_last_shot(0.f), time_of_shield(0.f) {}

void Spacecraft::move_right() {
    position.x += constants::SPACECRAFT_SPEED;
}

void Spacecraft::move_left() {
    position.x -= constants::SPACECRAFT_SPEED;
}

void Spacecraft::set_shield(bool shield) {
    this->shield = shield;
}

bool Spacecraft::has_shield() const {
    return shield;
}

void Spacecraft::set_time_of_last_shot(float time_of_last_shot) {
    this->time_of_last_shot = time_of_last_shot;
}

float Spacecraft::get_time_of_last_shot() const {
    return time_of_last_shot;
}

bool Spacecraft::can_shoot(float current_time) const {
    return (current_time - time_of_last_shot) >= constants::SPACECRAFT_SHOT_COOLDOWN;
}

bool Spacecraft::has_shield_ran_out(float current_time) const {
    return(current_time - time_of_shield) >= constants::SPACECRAFT_SHIELD_DURATION;
}

float Spacecraft::get_time_of_shield() const {
    return time_of_shield;
}

void Spacecraft::set_time_of_shield(float time_of_shield) {
    this->time_of_shield = time_of_shield;
}
    
