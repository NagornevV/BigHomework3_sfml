#include "Artifact.h"
#include <iostream>

Artifact::Artifact(Form f, sf::Color c, sf::Vector2f pos, float s)
    : form(f), tint(c), location(pos), dimension(s) {
}

Artifact::Artifact(const std::string& texturePath, sf::Vector2f pos, float s)
    : form(TEXTURE), location(pos), dimension(s), texturePath(texturePath) {
    if (!texture.loadFromFile(texturePath)) {
        std::cerr << "Failed to load texture: " << texturePath << std::endl;
    }
}

void Artifact::render(sf::RenderWindow& window) const {
    switch (form) {
    case SPHERE: {
        sf::CircleShape shape(dimension);
        shape.setFillColor(tint);
        shape.setPosition(location);
        shape.setOrigin(dimension, dimension);
        window.draw(shape);
        break;
    }
    case CUBE: {
        sf::RectangleShape shape(sf::Vector2f(dimension * 2, dimension * 2));
        shape.setFillColor(tint);
        shape.setPosition(location);
        shape.setOrigin(dimension, dimension);
        window.draw(shape);
        break;
    }
    case PYRAMID: {
        sf::ConvexShape shape(3);
        shape.setPoint(0, sf::Vector2f(0, -dimension));
        shape.setPoint(1, sf::Vector2f(-dimension, dimension));
        shape.setPoint(2, sf::Vector2f(dimension, dimension));
        shape.setFillColor(tint);
        shape.setPosition(location);
        window.draw(shape);
        break;
    }
    case TEXTURE: {
        sf::Sprite sprite;
        sprite.setTexture(texture);
        sprite.setPosition(location);
        float scale = dimension * 2 / texture.getSize().x;
        sprite.setScale(scale, scale);
        sprite.setOrigin(texture.getSize().x / 2.0f, texture.getSize().y / 2.0f);
        window.draw(sprite);
        break;
    }
    }
}