#ifndef TEXTURE_MANAGER_HPP
#define TEXTURE_MANAGER_HPP

#include <SFML/Graphics.hpp>
#include <string>

/**
 * This class represents a TextureManager. It is defined by the texture for each object to possibly appear on the screen
 * as well as the font used to draw the Texts and offers methods to retrieve those textures and the font in order
 * to make it accessible for other classes to use it. It implements the Singleton design pattern to keep the actual
 * Texture and Font alive for the whole duration of the game
*/
class TextureManager {
public:
    static TextureManager& getInstance();

    // Getter für Texturen
    sf::Texture& get_alien_texture();
    sf::Texture& get_spacecraft_texture();
    sf::Texture& get_allied_laser_texture();
    sf::Texture& get_enemy_laser_texture();
    sf::Texture& get_spacecraft_with_shield_texture();
    sf::Texture& get_powerup_texture();
    sf::Font& get_font();

private:
    TextureManager();  // Lädt alle Texturen

    // Keine Kopien erlaubt
    TextureManager(const TextureManager&) = delete; // Kopierinstruktion im singleton nicht erlaubt
    TextureManager& operator=(const TextureManager&) = delete; // Zuweisungsoperation im singleton ebenfalls nicht erlaubt

    // Texturen
    sf::Texture alien_texture;
    sf::Texture spacecraft_texture;
    sf::Texture allied_laser_texture;
    sf::Texture enemy_laser_texture;
    sf::Texture spacecraft_with_shield_texture;
    sf::Texture powerup_texture;
    sf::Font font;
};

#endif 
