#include "PowerUpController.hpp"

PowerUpController::PowerUpController(std::vector<PowerUp>& powerUps, Spacecraft& spacecraft, std::vector<AlliedLaser>& alliedLasers) : powerUps(powerUps), spacecraft(spacecraft), alliedLasers(alliedLasers) {}

void PowerUpController::move() {
    for (auto it = powerUps.begin(); it != powerUps.end(); ) {
        PowerUp& powerUp = *it; 
        sf::FloatRect bounds = powerUp.get_bounds();
        powerUp.move();
        powerUp.sync_visuals();

        if (bounds.position.y > constants::VIEW_HEIGHT) {
            it = powerUps.erase(it);
        } else {
            ++it;
        }
    }
}

bool PowerUpController::hit() {
    bool hit1 = hit_by_spacecraft(); // both checks should always be executed to keep removing of PowerUps consistent!
    bool hit2 = hit_by_laser();
    return (hit1 || hit2);
}

void PowerUpController::spawn_powerup() {
    if (should_spawn_powerup()) {
        
        sf::Texture& texture = TextureManager::getInstance().get_powerup_texture();
        static std::random_device rd;
        static std::mt19937 gen(rd());
        static std::uniform_real_distribution<float> distX(constants::POWERUP_WIDTH / 2.0f, constants::VIEW_WIDTH - (constants::POWERUP_WIDTH / 2.0f)); // zufälliges X

        float x = distX(gen);
        float y = constants::POWERUP_HEIGHT / 2.0f;
        
        powerUps.emplace_back(sf::Vector2f(x,y), texture);
    }
}
        
void PowerUpController::reset() {
    powerUps.clear();
    powerUps.shrink_to_fit();
}

void PowerUpController::add_all_to_layer(Layer& layer) {
    for (PowerUp powerUp : powerUps) {
        layer.add_to_layer(powerUp);
    }
}

bool PowerUpController::hit_by_laser() {
    bool hit = false;
    for (auto powerUpIt = powerUps.begin(); powerUpIt != powerUps.end();) {
        PowerUp& powerUp = *powerUpIt;
        sf::FloatRect powerUp_bounds = powerUp.get_bounds();

        bool powerUp_hit = false;

        for (auto laserIt = alliedLasers.begin(); laserIt != alliedLasers.end();) {
            Laser& laser = *laserIt;
            sf::FloatRect laser_bounds = laser.get_bounds();

            if (powerUp_bounds.findIntersection(laser_bounds).has_value()) {
                laserIt = alliedLasers.erase(laserIt);
                powerUp_hit = true;
                hit = true;
            } else {
                ++laserIt;
            }
        }
        if (powerUp_hit) {
            powerUpIt = powerUps.erase(powerUpIt);
        } else {
            ++powerUpIt;
        }
    }
    return hit;
}


bool PowerUpController::hit_by_spacecraft() {
    sf::FloatRect spacecraftBounds = spacecraft.get_bounds();
    for (auto powerUpIt = powerUps.begin(); powerUpIt != powerUps.end();) {
        PowerUp& powerUp = *powerUpIt;
        sf::FloatRect powerUpBounds = powerUp.get_bounds();
        if (powerUpBounds.findIntersection(spacecraftBounds).has_value()) {
            powerUps.erase(powerUpIt);
            return true;
        } else {
            ++powerUpIt;
        }
    }
    return false;
}

bool PowerUpController::should_spawn_powerup() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<float> shouldShoot(0.0f, 1.0f);
    return shouldShoot(gen) < constants::POWERUP_SPAWNRATE;
}

            
        