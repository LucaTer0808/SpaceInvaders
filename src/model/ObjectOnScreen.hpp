#ifndef OBJECT_ON_SCREEN_H
#define OBJECT_ON_SCREEN_H

#include <SFML/Graphics.hpp>

/**
 * This class represents any Object displayable on the screen and extends the Drawable class from SFML. A ObjectOnScreen
 * is defined by its position, its sprite and its hitbox. This class also offers methods set and getthe position, texture and sprite
 * of the ObjectOnScreen as well as methods to synchronize sprite and hitbox according to the current position and a method to draw
 * the object on the screen.
*/
class ObjectOnScreen : public sf::Drawable {
public:

    /**
     * Constructor for an ObjectOnScreen. The size of the hitbox is automatically calculated by the size of the texture.
     * @param position the position of the ObjectOnScreen
     * @param texture the texture of the ObjectOnScreen
    */
    ObjectOnScreen(const sf::Vector2f& position, const sf::Texture& texture);

    /**
     * Constructor for an ObjectOnScreen. The size of the hitbox is here passed as a seperate argument in case the automatic
     * fitting of the hitbox is not sufficient
     * @param position the position of the ObjectOnScreen
     * @param texture the texture of the ObjectOnScreen
     * @param hitbox_size the size of the hitbox of the ObjectOnScreen
    */
    ObjectOnScreen(const sf::Vector2f& position, const sf::Texture& texture, const sf::Vector2f& hitbox_size);

    /**
     * Virtual destructor
    */
    virtual ~ObjectOnScreen() = default;

    /**
     * Returns the position of the ObjectOnScreen
     * @returns the position as sf::Vector2f
    */
    sf::Vector2f get_position() const;

    /**
     * Sets the position of the ObjectOnScreen
     * @param position the new position of the ObjectOnScreen
    */
    void set_position(const sf::Vector2f& position);

    /**
     * Sets the texture of the ObjectOnScreen
     * @param texture the new texture of the ObjectOnScreen
    */
    void set_texture(const sf::Texture& texture);

    /**
     * Returns the sprite of the ObjectOnScreen
     * @returns the sprite as sf::Sprite&
    */
    const sf::Sprite& get_sprite() const;

    /**
     * Returns the hitbox of the ObjectOnScreen
     * @returns the hitbox as sf::RectangleShape
    */
    const sf::RectangleShape get_hitbox() const;

    /**
     * Returns the bounds of the ObjectOnScreen
     * @returns the bounds as sf::FloatRect
    */
    sf::FloatRect get_bounds() const;

    /**
     * Draws the ObjectOnScreen with the given state on the target
     * @param target the target to draw on
     * @param states the render state
    */
    void draw(sf::RenderTarget& target, sf::RenderStates states) const;

    /**
     * Adjusts the position of Sprite and hitbox according to the current position
    */
    void sync_visuals();

protected:

    sf::Vector2f position;
    sf::Sprite sprite;
    sf::RectangleShape hitbox;
};

#endif