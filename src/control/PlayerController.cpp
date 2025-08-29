#include "PlayerController.hpp"

PlayerController::PlayerController(Player& player, Spacecraft& spacecraft, std::vector<Alien>& aliens) : player(player), spacecraft(spacecraft), aliens(aliens) {}

bool PlayerController::has_lost() {
    return (out_of_lives() || hit_by_alien());
}

bool PlayerController::has_beaten_level() {
    return aliens.empty();
}

void PlayerController::increase_level() {
    player.increase_level();
}

void PlayerController::decrease_lives() {
    player.decrease_lives();
}

void PlayerController::reset_lives() {
    player.set_lives(3);
}

void PlayerController::reset() {
    reset_lives();
    player.set_level(1);
    player.set_score(0);
}

bool PlayerController::out_of_lives() {
    return player.get_lives() <= 0;
}

bool PlayerController::hit_by_alien() {
    sf::FloatRect spacecraftBounds = spacecraft.get_bounds();
    for (auto& alien : aliens) {
        sf::FloatRect alienBounds = alien.get_bounds();
        if (spacecraftBounds.findIntersection(alienBounds).has_value()) {
            return true;
        }
    }
    return false;
}

