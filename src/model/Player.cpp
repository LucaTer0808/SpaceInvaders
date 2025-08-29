#include "Player.hpp"

// Konstruktor mit Name: andere Werte optional mit Standard gesetzt
Player::Player() : lives(3), score(0), level(1) {}

void Player::set_lives(int lives) {
    this->lives = lives;
}

void Player::increase_lives() {
    lives++;
}

void Player::decrease_lives() {
    lives--;
}

int Player::get_lives() const {
    return lives;
}

void Player::set_score(int score) {
    this->score = score;
}

int Player::get_score() const {
    return score;
}

void Player::add_to_score(int score_to_add) {
    score += score_to_add;
}

void Player::subtract_from_score(int score_to_subtract) {
    score -= score_to_subtract;
}

void Player::set_level(int level) {
    this->level = level;
}

int Player::get_level() const {
    return level;
}

void Player::increase_level() {
    level ++;
}

void Player::decrease_level() {
    level--;
}