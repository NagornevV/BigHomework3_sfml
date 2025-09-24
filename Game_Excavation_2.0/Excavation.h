#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Artifact.h"

class Excavation {
protected:
    std::string name;
    std::string terrainType;
    int cost;
    std::string requiredTool;
    float successChance;
    std::string backgroundTexturePath;
    std::string artifactTexturePath;

public:
    Excavation(const std::string& name, const std::string& terrainType, int cost,
        const std::string& requiredTool, float chance,
        const std::string& bgTexturePath, const std::string& artTexturePath);
    virtual ~Excavation() = default;

    virtual void excavate(const std::string& toolUsed, int& food, std::vector<std::string>& inventory) = 0;
    virtual sf::Color getBackgroundColor() const = 0;
    virtual Artifact::Form getLootShape() const = 0;
    virtual sf::Color getLootColor() const = 0;

    std::string getName() const;
    std::string getTerrainType() const;
    int getCost() const;
    std::string getRequiredTool() const;
    float getSuccessChance() const;
    std::string getBackgroundTexturePath() const;
    std::string getArtifactTexturePath() const;
};

class ExcavationWater : public Excavation {
public:
    ExcavationWater();
    void excavate(const std::string& toolUsed, int& food, std::vector<std::string>& inventory) override;
    sf::Color getBackgroundColor() const override;
    Artifact::Form getLootShape() const override;
    sf::Color getLootColor() const override;
};

class ExcavationVulkan : public Excavation {
public:
    ExcavationVulkan();
    void excavate(const std::string& toolUsed, int& food, std::vector<std::string>& inventory) override;
    sf::Color getBackgroundColor() const override;
    Artifact::Form getLootShape() const override;
    sf::Color getLootColor() const override;
};

class ExcavationLunar : public Excavation {
public:
    ExcavationLunar();
    void excavate(const std::string& toolUsed, int& food, std::vector<std::string>& inventory) override;
    sf::Color getBackgroundColor() const override;
    Artifact::Form getLootShape() const override;
    sf::Color getLootColor() const override;
};