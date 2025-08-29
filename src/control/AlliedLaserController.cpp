#include "AlliedLaserController.hpp"

AlliedLaserController::AlliedLaserController(std::vector<AlliedLaser>& alliedLasers) : alliedLasers(alliedLasers) {}

void AlliedLaserController::move_lasers() {
    for (auto it = alliedLasers.begin(); it != alliedLasers.end();) {
        AlliedLaser& laser = *it;
        laser.move();
        laser.sync_visuals();
        if (laser.get_bounds().position.y + laser.get_bounds().size.y < 0) {
            it = alliedLasers.erase(it);
        } else {
            ++it;
        }
    }
}

void AlliedLaserController::reset() {
    alliedLasers.clear();
    alliedLasers.shrink_to_fit();
}

void AlliedLaserController::add_all_to_layer(Layer& layer) {
    for (AlliedLaser& laser : alliedLasers) {
        layer.add_to_layer(laser);
    }
}
