#include "Excavation.h"
#include <cstdlib>

Excavation::Excavation(const std::string& name, const std::string& terrainType, int cost,
    const std::string& requiredTool, float chance,
    const std::string& bgTexturePath, const std::string& artTexturePath)
    : name(name), terrainType(terrainType), cost(cost), requiredTool(requiredTool),
    successChance(chance), backgroundTexturePath(bgTexturePath), artifactTexturePath(artTexturePath) {
}

std::string Excavation::getName() const { return name; }
std::string Excavation::getTerrainType() const { return terrainType; }
int Excavation::getCost() const { return cost; }
std::string Excavation::getRequiredTool() const { return requiredTool; }
float Excavation::getSuccessChance() const { return successChance; }
std::string Excavation::getBackgroundTexturePath() const { return backgroundTexturePath; }
std::string Excavation::getArtifactTexturePath() const { return artifactTexturePath; }

ExcavationWater::ExcavationWater()
    : Excavation("Underwater Expedition", "Underwater", 50, "Brush", 0.7f,
        "assets/background_water.jpg", "assets/artifact_fossil.png") {
}

void ExcavationWater::excavate(const std::string& toolUsed, int& food, std::vector<std::string>& inventory) {
    food -= 1;
    if (toolUsed == getRequiredTool()) {
        if (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) < getSuccessChance()) {
            int artifactType = std::rand() % 3;
            if (artifactType == 0) {
                inventory.push_back("Ancient fossil");
            }
            else if (artifactType == 1) {
                inventory.push_back("Sea shell");
            }
            else {
                inventory.push_back("Sunken treasure");
            }
        }
    }
    else {
        food -= (toolUsed == "Pickaxe" ? 1 : 0);
    }
}

sf::Color ExcavationWater::getBackgroundColor() const { return sf::Color(30, 60, 150); }
Artifact::Form ExcavationWater::getLootShape() const { return Artifact::SPHERE; }
sf::Color ExcavationWater::getLootColor() const { return sf::Color(0, 100, 255); }

ExcavationVulkan::ExcavationVulkan()
    : Excavation("Volcano Expedition", "Volcano", 100, "Pickaxe", 0.6f,
        "assets/background_volcano.jpg", "assets/artifact_crystal.png") {
}

void ExcavationVulkan::excavate(const std::string& toolUsed, int& food, std::vector<std::string>& inventory) {
    food -= 1;
    if (toolUsed == getRequiredTool()) {
        if (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) < getSuccessChance()) {
            int artifactType = std::rand() % 3;
            if (artifactType == 0) {
                inventory.push_back("Volcanic crystal");
            }
            else if (artifactType == 1) {
                inventory.push_back("Obsidian");
            }
            else {
                inventory.push_back("Lava rock");
            }
        }
    }
    else {
        food -= (toolUsed == "Brush" ? 1 : 0);
    }
}

sf::Color ExcavationVulkan::getBackgroundColor() const { return sf::Color(150, 40, 30); }
Artifact::Form ExcavationVulkan::getLootShape() const { return Artifact::CUBE; }
sf::Color ExcavationVulkan::getLootColor() const { return sf::Color(255, 50, 50); }

ExcavationLunar::ExcavationLunar()
    : Excavation("Lunar Expedition", "Moon", 200, "Shovel", 0.5f,
        "assets/background_moon.jpg", "assets/artifact_specimen.png") {
}

void ExcavationLunar::excavate(const std::string& toolUsed, int& food, std::vector<std::string>& inventory) {
    food -= 1;
    if (toolUsed == getRequiredTool()) {
        if (static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX) < getSuccessChance()) {
            int artifactType = std::rand() % 3;
            if (artifactType == 0) {
                inventory.push_back("Lunar specimen");
            }
            else if (artifactType == 1) {
                inventory.push_back("Moon rock");
            }
            else {
                inventory.push_back("Meteorite fragment");
            }
        }
    }
    else {
        food -= (toolUsed == "Brush" ? 1 : 0);
    }
}

sf::Color ExcavationLunar::getBackgroundColor() const { return sf::Color(100, 100, 100); }
Artifact::Form ExcavationLunar::getLootShape() const { return Artifact::PYRAMID; }
sf::Color ExcavationLunar::getLootColor() const { return sf::Color(180, 180, 180); }