#include "AlienController.hpp"

AlienController::AlienController(std::vector<Alien>& aliens, std::vector<AlliedLaser>& alliedLasers, std::vector<EnemyLaser>& enemyLasers, std::vector<PowerUp>& powerUps, Player& player) : aliens(aliens), alliedLasers(alliedLasers), enemyLasers(enemyLasers), powerUps(powerUps), player(player), direction(Direction::RECHTS) {}

void AlienController::move() {
    if (direction == Direction::RECHTS) {
        if (hit_right_border()) {
            direction = Direction::LINKS;
            move_aliens_down();
        } else {
            move_aliens_right();
        }
    } else {
        if (hit_left_border()) {
            direction = Direction::RECHTS;
            move_aliens_down();
        } else {
            move_aliens_left();
        }
    }
}

void AlienController::has_been_hit() {
    for (auto alienIt = aliens.begin(); alienIt != aliens.end();) {
        Alien& alien = *alienIt;
        sf::FloatRect alien_bounds = alien.get_bounds();

        bool alien_hit = false;

        for (auto laserIt = alliedLasers.begin(); laserIt != alliedLasers.end();) {
            Laser& laser = *laserIt;
            sf::FloatRect laser_bounds = laser.get_bounds();

            if (alien_bounds.findIntersection(laser_bounds).has_value()) {
                laserIt = alliedLasers.erase(laserIt);
                alien_hit = true;    
            } else {
                ++laserIt;
            }
        }
        if (alien_hit) {
            alienIt = aliens.erase(alienIt);
            increase_points();
        } else {
            ++alienIt;
        }
    }
}

void AlienController::reset() {
    direction = Direction::RECHTS;
    aliens.clear();
    aliens.shrink_to_fit();
    populate_vector();
}

void AlienController::add_all_to_layer(Layer& layer) {
    for (Alien& alien : aliens) {
        layer.add_to_layer(alien);
    }
}

bool AlienController::hit_right_border() {
    for (const auto& alien : aliens) {
        sf::FloatRect bounds = alien.get_bounds();
        if (bounds.position.x + bounds.size.x + constants::ALIEN_HORIZONTAL_SPEED > constants::VIEW_WIDTH) {
            return true;
        }
    }

    return false;
}

bool AlienController::hit_left_border() {
    for (const Alien& alien : aliens) {
        sf::FloatRect bounds = alien.get_bounds();
        if (bounds.position.x - constants::ALIEN_HORIZONTAL_SPEED < 0.f) {
            return true;
        }
    }

    return false;
}


void AlienController::move_aliens_right() {
    float speedup = calculate_speedup();
    for (Alien& alien : aliens) {
        alien.move_right(speedup);
        alien.sync_visuals();
    }
}

void AlienController::move_aliens_left() {
    float speedup = calculate_speedup();
    for (Alien& alien : aliens) {
        alien.move_left(speedup);
        alien.sync_visuals();
    }
}

void AlienController::move_aliens_down() {
    for (Alien& alien : aliens) {
        alien.move_down();
        alien.sync_visuals();
    }
}

void AlienController::populate_vector() {
    sf::Texture& texture = TextureManager::getInstance().get_alien_texture();
    for (int row = 0; row < constants::ALIEN_ROWS; ++row) {
        for (int col = 0; col < constants::ALIEN_COLS; ++col) {
            float x = constants::ALIEN_START_X + col * (constants::ALIEN_WIDTH + constants::DISTANCE_BETWEEN_ALIENS);
            float y = constants::ALIEN_START_Y + row * (constants::ALIEN_HEIGHT + constants::DISTANCE_BETWEEN_ALIENS);
            aliens.emplace_back(sf::Vector2f(x, y), texture);
        }
    }
}

void AlienController::increase_points() {
    int points = constants::POINTS_PER_ALIEN * player.get_level() * player.get_lives(); // gained points depends on current level and the current health
    player.add_to_score(points);
}

void AlienController::shoot() {
    sf::Texture& texture = TextureManager::getInstance().get_enemy_laser_texture();
    float speedup = calculate_speedup();
    for (auto& alien : aliens) {
        if (should_alien_shoot(speedup)) {
            sf::Vector2f position = alien.get_position();
            enemyLasers.emplace_back(position, texture);
        }
    }
}

bool AlienController::should_alien_shoot(float speedup) const { // every 10 levels, there will be double the amount of shots
    static std::mt19937 gen{ std::random_device{}() };
    static std::uniform_real_distribution<float> dist(0.f, 1.f); // das hier eventuell auf rand() umstellen
    return dist(gen) < constants::ALIEN_SHOTRATE * speedup;
}

float AlienController::calculate_speedup() const { // doubling speed all 10 levels
    float levelAsFloat = (float) player.get_level();
    float result = (9.0f + levelAsFloat)/10.0f;
    return result;
}

    

    
    
    

                
    
            