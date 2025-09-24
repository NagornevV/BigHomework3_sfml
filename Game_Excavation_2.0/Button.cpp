#include "Button.h"

Button::Button() : enabled(true) {}

Button::Button(sf::Vector2f dimensions, sf::Vector2f placement, const std::string& label,
    sf::Font& typeface, unsigned int textSize) {
    background.setSize(dimensions);
    background.setPosition(placement);
    background.setFillColor(sf::Color(70, 70, 70));
    background.setOutlineThickness(2);
    background.setOutlineColor(sf::Color::White);

    caption.setFont(typeface);
    caption.setString(label);
    caption.setCharacterSize(textSize);
    caption.setFillColor(sf::Color::Black);

    sf::FloatRect textBounds = caption.getLocalBounds();
    caption.setOrigin(textBounds.left + textBounds.width / 2.0f,
        textBounds.top + textBounds.height / 2.0f);
    caption.setPosition(placement.x + dimensions.x / 2.0f,
        placement.y + dimensions.y / 2.0f);

    enabled = true;
}

bool Button::contains(sf::Vector2f cursor) const {
    return background.getGlobalBounds().contains(cursor);
}

void Button::setEnabled(bool isEnabled) {
    enabled = isEnabled;
    background.setFillColor(enabled ? sf::Color(70, 70, 70) : sf::Color(30, 30, 30));
    caption.setFillColor(enabled ? sf::Color::Black : sf::Color(100, 100, 100));
}

void Button::draw(sf::RenderWindow& window) const {
    window.draw(background);
    window.draw(caption);
}