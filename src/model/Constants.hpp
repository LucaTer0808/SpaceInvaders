#ifndef CONSTANTS_H
#define CONSTANTS_H

// define some constants to make code more readable
namespace constants {
    constexpr int VIEW_WIDTH = 600;
    constexpr int VIEW_HEIGHT = 600;
    constexpr unsigned int FRAME_RATE = 60;
    
    constexpr float ALIEN_WIDTH = 20.f;
    constexpr float ALIEN_HEIGHT = 20.f;
    constexpr float ALIEN_HORIZONTAL_SPEED = 1.5f;
    constexpr float ALIEN_VERTICAL_SPEED = 20.f;
    constexpr float ALIEN_SHOTRATE = 0.0025f;
    constexpr float DISTANCE_BETWEEN_ALIENS = 10.f;
    constexpr int ALIEN_ROWS = 3;
    constexpr int ALIEN_COLS = 10;
    constexpr int POINTS_PER_ALIEN = 1; // could theoretically be asjusted to increase point output
    constexpr float ALIEN_START_X = 10;
    constexpr float ALIEN_START_Y = 100; // leave some room on the top for score

    constexpr float LASER_WIDTH = 2.0f;
    constexpr float LASER_HEIGHT = 2.0f;
    constexpr float ENEMY_LASER_SPEED = 1.5f;
    constexpr float ALLIED_LASER_SPEED = 5.0f;
    
    constexpr float SPACECRAFT_SPEED = 5.0f;
    constexpr float SPACECRAFT_WIDTH = 40.0f;
    constexpr float SPACECRAFT_HEIGHT = 40.0f;
    constexpr float SPACECRAFT_SHOT_COOLDOWN = 0.3f;
    constexpr float SPACECRAFT_SHIELD_DURATION = 5.0f;
    constexpr float SPACECRAFT_START_X = 300.f; // half of screensize
    constexpr float SPACECRAFT_START_Y = 570.0f; // makes the spacecraft sit on the bottom row
    constexpr float SPACECRAFT_HITBOX_X = 20.0f;
    constexpr float SPACECRAFT_HITBOX_Y = 40.0f;
    
    constexpr float POWERUP_WIDTH = 20.0f;
    constexpr float POWERUP_HEIGHT = 20.0f;
    constexpr float POWERUP_SPEED = 1.5f;
    constexpr float POWERUP_SPAWNRATE = 0.001f;

    constexpr int PLAYING_CHARACTER_SIZE = 20;
    constexpr int START_AND_END_CHARACTER_SIZE = 20;
}

#endif