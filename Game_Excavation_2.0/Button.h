#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Button {
public:
    sf::RectangleShape background;
    sf::Text caption;
    bool enabled;

    Button();
    Button(sf::Vector2f dimensions, sf::Vector2f placement, const std::string& label,
        sf::Font& typeface, unsigned int textSize = 30);
    bool contains(sf::Vector2f cursor) const;
    void setEnabled(bool isEnabled);
    void draw(sf::RenderWindow& window) const;
};