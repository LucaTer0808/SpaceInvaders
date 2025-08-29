#include "ObjectOnScreen.hpp"

ObjectOnScreen::ObjectOnScreen(const sf::Vector2f& pos, const sf::Texture& texture) : position(pos), sprite(texture), hitbox()
{
    sprite.setOrigin(sf::Vector2f(texture.getSize().x / 2.f, texture.getSize().y / 2.f));
    sprite.setPosition(position);
        
    hitbox.setSize(sf::Vector2f(texture.getSize().x, texture.getSize().y));
    hitbox.setOrigin(hitbox.getSize() / 2.f);

    sync_visuals();
}

ObjectOnScreen::ObjectOnScreen(const sf::Vector2f& pos, const sf::Texture& texture, const sf::Vector2f& hitbox_size) : position(pos), sprite(texture), hitbox()
{
    sprite.setOrigin(sf::Vector2f(texture.getSize().x / 2.f, texture.getSize().y / 2.f));
    sprite.setPosition(position);
        
    hitbox.setSize(hitbox_size);
    hitbox.setOrigin(hitbox.getSize() / 2.f);

    sync_visuals();
}

void ObjectOnScreen::sync_visuals() {
    sprite.setPosition(position);
    hitbox.setPosition(position);
}

sf::Vector2f ObjectOnScreen::get_position() const {
    return position;
}

void ObjectOnScreen::set_position(const sf::Vector2f& pos) {
    position = pos;
}

void ObjectOnScreen::set_texture(const sf::Texture& texture) {
    sf::Vector2f oldPosition = sprite.getPosition();
    sf::Sprite sprite = sf::Sprite(texture);
    sprite.setPosition(oldPosition);
    sprite.setOrigin(sf::Vector2f(texture.getSize().x / 2.f, texture.getSize().y / 2.f));
    this->sprite = sprite;
}

const sf::Sprite& ObjectOnScreen::get_sprite() const {
    return sprite;
}

const sf::RectangleShape ObjectOnScreen::get_hitbox() const {
    return hitbox;
}

sf::FloatRect ObjectOnScreen::get_bounds() const {
    return hitbox.getGlobalBounds();
}

void ObjectOnScreen::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}