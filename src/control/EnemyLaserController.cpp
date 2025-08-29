#include "EnemyLaserController.hpp"

EnemyLaserController::EnemyLaserController(std::vector<EnemyLaser>& enemyLasers, Player& player) : enemyLasers(enemyLasers), player(player) {}

void EnemyLaserController::move_lasers() {
    float speedup = calculate_speedup();
    for (auto it = enemyLasers.begin(); it != enemyLasers.end();) { // Hier Iterator, um das dynamische Löschen von Objekten beim Arraydurchlauf zu ermöglichen
        EnemyLaser& laser = *it;
        laser.move(speedup);
        laser.sync_visuals();
        if (laser.get_bounds().position.y > constants::VIEW_HEIGHT) {
            it = enemyLasers.erase(it);
        } else {
            ++it;
        }
    }
}

void EnemyLaserController::reset() {
    enemyLasers.clear();
    enemyLasers.shrink_to_fit();
}

void EnemyLaserController::add_all_to_layer(Layer& layer) {
    for (EnemyLaser& laser : enemyLasers) {
        layer.add_to_layer(laser);
    }
}

float EnemyLaserController::calculate_speedup() {
    float levelAsFloat = (float) player.get_level();
    float result = (9.0f + levelAsFloat)/10.0f;
    return result;
}
