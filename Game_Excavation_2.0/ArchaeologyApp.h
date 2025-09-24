#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>
#include <fstream>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <map>
#include "Button.h"
#include "Artifact.h"
#include "Excavation.h"
#include "Player.h"
#include "GameState.h"

class ArchaeologyApp {
private:
    sf::RenderWindow appWindow;
    sf::Font mainFont;

    sf::Texture menuBackgroundTexture;
    sf::Texture museumBackgroundTexture;
    std::map<std::string, sf::Texture> toolTextures;

    Player archaeologist;
    std::vector<std::shared_ptr<Excavation>> excavationSites;

    GameState currentStatus;
    GameState previousStatus;
    std::shared_ptr<Excavation> activeExpedition;
    std::string chosenTool;
    bool excavationOutcome;
    bool displayResult;
    float resultDisplayTimer;
    bool purchasedHint;
    bool gameEnded;

    // Interface elements
    std::vector<Button> mainMenuButtons;
    std::vector<Button> expeditionButtons;
    std::vector<Button> marketplaceButtons;
    std::vector<Button> museumButtons;
    std::vector<Button> excavationButtons;
    std::vector<Button> saveLoadButtons;

    void initializeInterface();
    void processMainMenu(const sf::Vector2f& mousePosition);
    void processExpeditionSelection(const sf::Vector2f& mousePosition);
    void processMarketplace(const sf::Vector2f& mousePosition);
    void processMuseum(const sf::Vector2f& mousePosition);
    void processExcavationSite(const sf::Vector2f& mousePosition);
    void processSaveLoadMenu(const sf::Vector2f& mousePosition);

    void renderMainMenu();
    void renderExpeditionSelection();
    void renderMarketplace();
    void renderMuseum();
    void renderExcavationSite();
    void renderSaveLoadMenu();
    void renderGameEnd();

public:
    ArchaeologyApp();
    void execute();
};