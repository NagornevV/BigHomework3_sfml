#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Artifact {
public:
    enum Form { SPHERE, CUBE, PYRAMID, TEXTURE };
    Form form;
    sf::Color tint;
    sf::Vector2f location;
    float dimension;
    sf::Texture texture;
    std::string texturePath;

    Artifact(Form f, sf::Color c, sf::Vector2f pos, float s);
    Artifact(const std::string& texturePath, sf::Vector2f pos, float s);
    void render(sf::RenderWindow& window) const;
};