#include "SpacecraftController.hpp"

SpacecraftController::SpacecraftController(Spacecraft& spacecraft, std::vector<Alien>& aliens, std::vector<EnemyLaser>& enemyLasers, std::vector<AlliedLaser>& alliedLasers) : spacecraft(spacecraft), aliens(aliens), enemyLasers(enemyLasers), alliedLasers(alliedLasers) {}

void SpacecraftController::move_spacecraft() {
    sf::FloatRect bounds = spacecraft.get_bounds();
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && bounds.position.x > 0) {
        spacecraft.move_left();
        spacecraft.sync_visuals();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && bounds.position.x + bounds.size.x < constants::VIEW_WIDTH) {
        spacecraft.move_right();
        spacecraft.sync_visuals();
    }
}

bool SpacecraftController::hit_by_laser() const {
    bool has_shield = spacecraft.has_shield();
    sf::FloatRect spacecraftBounds = spacecraft.get_bounds();

    for (auto laserIt = enemyLasers.begin(); laserIt != enemyLasers.end(); ++laserIt) {
        EnemyLaser& enemyLaser = *laserIt;
        sf::FloatRect enemyLaserBounds = enemyLaser.get_bounds();

        if (spacecraftBounds.findIntersection(enemyLaserBounds).has_value()) {
            enemyLasers.erase(laserIt); // Iterator löschen
            if (!has_shield) {
                return true; // immediately returning true makes the spacecraft only hittable by one shot per iteration
            }
        }
    }
    return false;
}


void SpacecraftController::shoot(float current_time) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up) && spacecraft.can_shoot(current_time)) {
        alliedLasers.push_back(AlliedLaser(spacecraft.get_position(), TextureManager::getInstance().get_allied_laser_texture()));
        spacecraft.set_time_of_last_shot(current_time);
    }
}

void SpacecraftController::reset() {
    spacecraft.set_time_of_last_shot(0.f);
    spacecraft.set_position(sf::Vector2f(constants::SPACECRAFT_START_X, constants::SPACECRAFT_START_Y));
    spacecraft.sync_visuals();
    deactivate_shield();
}

void SpacecraftController::activate_shield(float current_time) {
    sf::Texture& texture = TextureManager::getInstance().get_spacecraft_with_shield_texture();
    spacecraft.set_shield(true);
    spacecraft.set_time_of_shield(current_time);
    spacecraft.set_texture(texture);
}

bool SpacecraftController::is_shield_still_active(float current_time) {
    return (spacecraft.has_shield() && !spacecraft.has_shield_ran_out(current_time));
}

void SpacecraftController::deactivate_shield() {
    sf::Texture& texture = TextureManager::getInstance().get_spacecraft_texture();
    spacecraft.set_shield(false);
    spacecraft.set_time_of_shield(0.f);
    spacecraft.set_texture(texture);
}

void SpacecraftController::add_to_layer(Layer& layer) {
    layer.add_to_layer(spacecraft);
}
