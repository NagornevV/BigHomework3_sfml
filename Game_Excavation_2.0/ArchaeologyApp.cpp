#include "ArchaeologyApp.h"
#include <iostream>

ArchaeologyApp::ArchaeologyApp()
    : appWindow(sf::VideoMode(1000, 700), "Archaeological Expedition"),
    currentStatus(MAIN_MENU),
    previousStatus(MAIN_MENU),
    excavationOutcome(false),
    displayResult(false),
    resultDisplayTimer(0.0f),
    purchasedHint(false),
    gameEnded(false) {

    std::srand(static_cast<unsigned>(std::time(0)));

    if (!mainFont.loadFromFile("arial.ttf")) {
        std::cerr << "Failed to load font!" << std::endl;
        return;
    }

    if (!menuBackgroundTexture.loadFromFile("assets/background_menu.jpg")) {
        std::cerr << "Failed to load menu background texture!" << std::endl;
    }

    if (!museumBackgroundTexture.loadFromFile("assets/museum_background.jpg")) {
        std::cerr << "Failed to load museum background texture!" << std::endl;
    }

    sf::Texture pickaxeTexture, shovelTexture, brushTexture;
    if (!pickaxeTexture.loadFromFile("assets/tool_pickaxe.png")) {
        std::cerr << "Failed to load pickaxe texture!" << std::endl;
    }
    if (!shovelTexture.loadFromFile("assets/tool_shovel.png")) {
        std::cerr << "Failed to load shovel texture!" << std::endl;
    }
    if (!brushTexture.loadFromFile("assets/tool_brush.png")) {
        std::cerr << "Failed to load brush texture!" << std::endl;
    }
    toolTextures["Pickaxe"] = pickaxeTexture;
    toolTextures["Shovel"] = shovelTexture;
    toolTextures["Brush"] = brushTexture;

    excavationSites = {
        std::make_shared<ExcavationWater>(),
        std::make_shared<ExcavationVulkan>(),
        std::make_shared<ExcavationLunar>()
    };

    initializeInterface();

    appWindow.setFramerateLimit(60);
}

void ArchaeologyApp::initializeInterface() {
    mainMenuButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 200), "Begin Expedition", mainFont));
    mainMenuButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 280), "Visit Marketplace", mainFont));
    mainMenuButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 360), "Explore Museum", mainFont));
    mainMenuButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 440), "Manage Game", mainFont));
    mainMenuButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 520), "Exit", mainFont));

    for (int i = 0; i < excavationSites.size(); ++i) {
        expeditionButtons.push_back(Button(sf::Vector2f(400, 50), sf::Vector2f(300, 150 + i * 80),
            excavationSites[i]->getName() + " (" + std::to_string(excavationSites[i]->getCost()) + " credits)", mainFont, 24));
    }
    expeditionButtons.push_back(Button(sf::Vector2f(200, 50), sf::Vector2f(400, 450), "Return", mainFont));

    marketplaceButtons.push_back(Button(sf::Vector2f(300, 50), sf::Vector2f(150, 150), "Buy Rations (10 credits)", mainFont, 22));
    marketplaceButtons.push_back(Button(sf::Vector2f(300, 50), sf::Vector2f(150, 230), "Buy Pickaxe (100 credits)", mainFont, 22));
    marketplaceButtons.push_back(Button(sf::Vector2f(300, 50), sf::Vector2f(150, 310), "Buy Shovel (100 credits)", mainFont, 22));
    marketplaceButtons.push_back(Button(sf::Vector2f(300, 50), sf::Vector2f(150, 390), "Buy Brush (100 credits)", mainFont, 22));
    marketplaceButtons.push_back(Button(sf::Vector2f(200, 50), sf::Vector2f(400, 500), "Return", mainFont));

    museumButtons.push_back(Button(sf::Vector2f(250, 50), sf::Vector2f(150, 550), "Trade Discoveries", mainFont));
    museumButtons.push_back(Button(sf::Vector2f(200, 50), sf::Vector2f(650, 550), "Return", mainFont));

    excavationButtons.push_back(Button(sf::Vector2f(150, 50), sf::Vector2f(200, 450), "Pickaxe", mainFont));
    excavationButtons.push_back(Button(sf::Vector2f(150, 50), sf::Vector2f(400, 450), "Shovel", mainFont));
    excavationButtons.push_back(Button(sf::Vector2f(150, 50), sf::Vector2f(600, 450), "Brush", mainFont));
    excavationButtons.push_back(Button(sf::Vector2f(150, 50), sf::Vector2f(800, 450), "Hint (50 credits)", mainFont));
    excavationButtons.push_back(Button(sf::Vector2f(150, 50), sf::Vector2f(425, 550), "Return", mainFont));

    saveLoadButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 200), "New Game", mainFont));
    saveLoadButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 300), "Load Game", mainFont));
    saveLoadButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 400), "Save Game", mainFont));
    saveLoadButtons.push_back(Button(sf::Vector2f(300, 60), sf::Vector2f(350, 500), "Return", mainFont));
}

void ArchaeologyApp::execute() {
    sf::Clock timer;

    while (appWindow.isOpen()) {
        float deltaTime = timer.restart().asSeconds();
        sf::Vector2f cursorPosition = static_cast<sf::Vector2f>(sf::Mouse::getPosition(appWindow));

        sf::Event event;
        while (appWindow.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                appWindow.close();
            }

            if (event.type == sf::Event::MouseButtonReleased && event.mouseButton.button == sf::Mouse::Left) {
                switch (currentStatus) {
                case MAIN_MENU:
                    processMainMenu(cursorPosition);
                    break;
                case EXPEDITION_SELECTION:
                    processExpeditionSelection(cursorPosition);
                    break;
                case MARKETPLACE:
                    processMarketplace(cursorPosition);
                    break;
                case MUSEUM:
                    processMuseum(cursorPosition);
                    break;
                case EXCAVATION_SITE:
                    processExcavationSite(cursorPosition);
                    break;
                case SAVE_LOAD_MENU:
                    processSaveLoadMenu(cursorPosition);
                    break;
                }
            }

            if (event.type == sf::Event::KeyPressed && currentStatus == GAME_END) {
                if (event.key.code == sf::Keyboard::Space) {
                    archaeologist = Player(); 
                    currentStatus = MAIN_MENU;
                    gameEnded = false;
                }
            }
        }

        if (displayResult) {
            resultDisplayTimer -= deltaTime;
            if (resultDisplayTimer <= 0) {
                displayResult = false;
            }
        }

        // Проверка условий завершения игры
        if (archaeologist.food <= 0 || archaeologist.money <= 0) {
            if (!gameEnded) {
                currentStatus = GAME_END;
                gameEnded = true;
            }
        }

        appWindow.clear();

        switch (currentStatus) {
        case MAIN_MENU:
            renderMainMenu();
            break;
        case EXPEDITION_SELECTION:
            renderExpeditionSelection();
            break;
        case MARKETPLACE:
            renderMarketplace();
            break;
        case MUSEUM:
            renderMuseum();
            break;
        case EXCAVATION_SITE:
            renderExcavationSite();
            break;
        case SAVE_LOAD_MENU:
            renderSaveLoadMenu();
            break;
        case GAME_END:
            renderGameEnd();
            break;
        }

        appWindow.display();
    }
}

void ArchaeologyApp::processMainMenu(const sf::Vector2f& cursorPosition) {
    for (int i = 0; i < mainMenuButtons.size(); ++i) {
        if (mainMenuButtons[i].contains(cursorPosition)) {
            if (i == 0) currentStatus = EXPEDITION_SELECTION;
            else if (i == 1) currentStatus = MARKETPLACE;
            else if (i == 2) currentStatus = MUSEUM;
            else if (i == 3) currentStatus = SAVE_LOAD_MENU;
            else if (i == 4) appWindow.close();
        }
    }
}

void ArchaeologyApp::processExpeditionSelection(const sf::Vector2f& cursorPosition) {
    for (int i = 0; i < expeditionButtons.size(); ++i) {
        if (expeditionButtons[i].contains(cursorPosition)) {
            if (i < excavationSites.size()) {
                if (archaeologist.canAfford(excavationSites[i]->getCost())) {
                    activeExpedition = excavationSites[i];
                    archaeologist.spendMoney(excavationSites[i]->getCost());
                    archaeologist.eatFood();
                    currentStatus = EXCAVATION_SITE;
                    chosenTool = "";
                    displayResult = false;
                    purchasedHint = false;
                }
            }
            else if (i == excavationSites.size()) {
                currentStatus = MAIN_MENU;
            }
        }
    }
}

void ArchaeologyApp::processMarketplace(const sf::Vector2f& cursorPosition) {
    for (int i = 0; i < marketplaceButtons.size(); ++i) {
        if (marketplaceButtons[i].contains(cursorPosition)) {
            if (i == 0) archaeologist.buyItem("Rations", 10, 1);
            else if (i == 1) archaeologist.buyItem("Pickaxe", 100);
            else if (i == 2) archaeologist.buyItem("Shovel", 100);
            else if (i == 3) archaeologist.buyItem("Brush", 100);
            else if (i == 4) currentStatus = MAIN_MENU;
        }
    }
}

void ArchaeologyApp::processMuseum(const sf::Vector2f& cursorPosition) {
    for (int i = 0; i < museumButtons.size(); ++i) {
        if (museumButtons[i].contains(cursorPosition)) {
            if (i == 0) archaeologist.sellLoot();
            else if (i == 1) currentStatus = MAIN_MENU;
        }
    }
}

void ArchaeologyApp::processExcavationSite(const sf::Vector2f& cursorPosition) {
    if (displayResult) {
        displayResult = false;
        if (archaeologist.food <= 0) {
            currentStatus = MAIN_MENU;
        }
    }
    else {
        for (int i = 0; i < excavationButtons.size(); ++i) {
            if (excavationButtons[i].contains(cursorPosition)) {
                if (i == 0 && archaeologist.hasItem("Pickaxe")) {
                    chosenTool = "Pickaxe";
                }
                else if (i == 1 && archaeologist.hasItem("Shovel")) {
                    chosenTool = "Shovel";
                }
                else if (i == 2 && archaeologist.hasItem("Brush")) {
                    chosenTool = "Brush";
                }
                else if (i == 3 && archaeologist.canAfford(50)) {
                    archaeologist.spendMoney(50);
                    purchasedHint = true;
                }
                else if (i == 4) {
                    currentStatus = MAIN_MENU;
                    break;
                }

                if (!chosenTool.empty()) {
                    std::vector<std::string> inventoryBefore = archaeologist.inventory;
                    activeExpedition->excavate(chosenTool, archaeologist.food, archaeologist.inventory);
                    excavationOutcome = (archaeologist.inventory.size() > inventoryBefore.size());
                    displayResult = true;
                    resultDisplayTimer = 3.0f;
                    chosenTool = "";
                    if (archaeologist.food <= 0) {
                        excavationOutcome = false;
                    }
                }
            }
        }
    }
}

void ArchaeologyApp::processSaveLoadMenu(const sf::Vector2f& cursorPosition) {
    for (int i = 0; i < saveLoadButtons.size(); ++i) {
        if (saveLoadButtons[i].contains(cursorPosition)) {
            if (i == 0) {
                archaeologist = Player();
            }
            else if (i == 1) {
                archaeologist.loadProgress("progress.dat");
            }
            else if (i == 2) {
                archaeologist.saveProgress("progress.dat");
            }
            else if (i == 3) {
                currentStatus = MAIN_MENU;
            }
        }
    }
}

void ArchaeologyApp::renderMainMenu() {
    sf::Sprite backgroundSprite(menuBackgroundTexture);
    backgroundSprite.setScale(
        1000.0f / menuBackgroundTexture.getSize().x,
        700.0f / menuBackgroundTexture.getSize().y
    );
    appWindow.draw(backgroundSprite);

    sf::Text title("Archaeological Expedition", mainFont, 60);
    title.setFillColor(sf::Color::Black);
    title.setPosition(200, 50);
    appWindow.draw(title);


    sf::Text moneyText("Money: " + std::to_string(archaeologist.money) + " coins", mainFont, 30);
    moneyText.setFillColor(sf::Color::Black);
    moneyText.setPosition(50, 150);
    appWindow.draw(moneyText);

    sf::Text foodText("Food: " + std::to_string(archaeologist.food), mainFont, 30);
    foodText.setFillColor(sf::Color::Black);
    foodText.setPosition(50, 200);
    appWindow.draw(foodText);

    sf::Text lootText("Finds: " + std::to_string(archaeologist.getLootCount()), mainFont, 30);
    lootText.setFillColor(sf::Color::Black);
    lootText.setPosition(50, 250);
    appWindow.draw(lootText);

    for (auto& button : mainMenuButtons) {
        button.draw(appWindow);
    }
}

void ArchaeologyApp::renderExpeditionSelection() {

    sf::RectangleShape background(sf::Vector2f(1000, 700));
    background.setFillColor(sf::Color(200, 200, 220));
    appWindow.draw(background);

    sf::Text title("Select Expedition", mainFont, 50);
    title.setFillColor(sf::Color::Black);
    title.setPosition(350, 50);
    appWindow.draw(title);

    sf::Text moneyText("Money: " + std::to_string(archaeologist.money) + " coins", mainFont, 30);
    moneyText.setFillColor(sf::Color::Black);
    moneyText.setPosition(50, 50);
    appWindow.draw(moneyText);

    for (int i = 0; i < excavationSites.size(); ++i) {
        expeditionButtons[i].setEnabled(archaeologist.canAfford(excavationSites[i]->getCost()));
        expeditionButtons[i].draw(appWindow);
    }
    expeditionButtons.back().draw(appWindow);
}

void ArchaeologyApp::renderMarketplace() {
    sf::RectangleShape background(sf::Vector2f(1000, 700));
    background.setFillColor(sf::Color(200, 220, 200));
    appWindow.draw(background);
    sf::Text title("Marketplace", mainFont, 50);
    title.setFillColor(sf::Color::Black);
    title.setPosition(400, 50);
    appWindow.draw(title);
    sf::Text moneyText("Money: " + std::to_string(archaeologist.money) + " coins", mainFont, 30);
    moneyText.setFillColor(sf::Color::Black);
    moneyText.setPosition(50, 50);
    appWindow.draw(moneyText);
    sf::Text foodText("Food: " + std::to_string(archaeologist.food), mainFont, 30);
    foodText.setFillColor(sf::Color::Black);
    foodText.setPosition(50, 100);
    appWindow.draw(foodText);
    for (auto& button : marketplaceButtons) {
        button.draw(appWindow);
    }
}

void ArchaeologyApp::renderMuseum() {
    sf::Sprite museumSprite(museumBackgroundTexture);
    museumSprite.setScale(
        1000.0f / museumBackgroundTexture.getSize().x,
        700.0f / museumBackgroundTexture.getSize().y
    );
    appWindow.draw(museumSprite);
    sf::Text title("Museum", mainFont, 50);
    title.setFillColor(sf::Color::Black);
    title.setPosition(430, 30);
    appWindow.draw(title);

    //кол во находок
    sf::Text findsText("Finds: " + std::to_string(archaeologist.getLootCount()), mainFont, 30);
    findsText.setFillColor(sf::Color::Black);
    findsText.setPosition(50, 50);
    appWindow.draw(findsText);

    int fossilCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Ancient fossil");
    int shellCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Sea shell");
    int treasureCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Sunken treasure");
    int crystalCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Volcanic crystal");
    int obsidianCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Obsidian");
    int lavaRockCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Lava rock");
    int specimenCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Lunar specimen");
    int moonRockCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Moon rock");
    int meteoriteCount = std::count(archaeologist.inventory.begin(), archaeologist.inventory.end(), "Meteorite fragment");

    int fossilValue = fossilCount * 100;
    int shellValue = shellCount * 80;
    int treasureValue = treasureCount * 150;
    int crystalValue = crystalCount * 120;
    int obsidianValue = obsidianCount * 90;
    int lavaRockValue = lavaRockCount * 110;
    int specimenValue = specimenCount * 200;
    int moonRockValue = moonRockCount * 180;
    int meteoriteValue = meteoriteCount * 220;

    int totalValue = fossilValue + shellValue + treasureValue + crystalValue +
        obsidianValue + lavaRockValue + specimenValue + moonRockValue + meteoriteValue;

    //отрисовка подводных артефактов
    int yPos = 100;
    sf::Text waterTitle("Underwater Artifacts:", mainFont, 28);
    waterTitle.setFillColor(sf::Color::Black);
    waterTitle.setPosition(50, yPos);
    appWindow.draw(waterTitle);
    yPos += 40;

    sf::Text fossilText("Fossils: " + std::to_string(fossilCount) + " (Value: " + std::to_string(fossilValue) + ")", mainFont, 20);
    fossilText.setFillColor(sf::Color::Black);
    fossilText.setPosition(70, yPos);
    appWindow.draw(fossilText);
    yPos += 30;

    sf::Text shellText("Shells: " + std::to_string(shellCount) + " (Value: " + std::to_string(shellValue) + ")", mainFont, 20);
    shellText.setFillColor(sf::Color::Black);
    shellText.setPosition(70, yPos);
    appWindow.draw(shellText);
    yPos += 30;

    sf::Text treasureText("Treasures: " + std::to_string(treasureCount) + " (Value: " + std::to_string(treasureValue) + ")", mainFont, 20);
    treasureText.setFillColor(sf::Color::Black);
    treasureText.setPosition(70, yPos);
    appWindow.draw(treasureText);
    yPos += 40;

    //отрисовка вулканических артефактов
    sf::Text volcanoTitle("Volcanic Artifacts:", mainFont, 28);
    volcanoTitle.setFillColor(sf::Color::Black);
    volcanoTitle.setPosition(50, yPos);
    appWindow.draw(volcanoTitle);
    yPos += 40;

    sf::Text crystalText("Crystals: " + std::to_string(crystalCount) + " (Value: " + std::to_string(crystalValue) + ")", mainFont, 20);
    crystalText.setFillColor(sf::Color::Black);
    crystalText.setPosition(70, yPos);
    appWindow.draw(crystalText);
    yPos += 30;

    sf::Text obsidianText("Obsidian: " + std::to_string(obsidianCount) + " (Value: " + std::to_string(obsidianValue) + ")", mainFont, 20);
    obsidianText.setFillColor(sf::Color::Black);
    obsidianText.setPosition(70, yPos);
    appWindow.draw(obsidianText);
    yPos += 30;

    sf::Text lavaRockText("Lava Rocks: " + std::to_string(lavaRockCount) + " (Value: " + std::to_string(lavaRockValue) + ")", mainFont, 20);
    lavaRockText.setFillColor(sf::Color::Black);
    lavaRockText.setPosition(70, yPos);
    appWindow.draw(lavaRockText);
    yPos += 40;

    //отрисовка лунных артефактов
    sf::Text moonTitle("Lunar Artifacts:", mainFont, 28);
    moonTitle.setFillColor(sf::Color::Black);
    moonTitle.setPosition(50, yPos);
    appWindow.draw(moonTitle);
    yPos += 40;

    sf::Text specimenText("Specimens: " + std::to_string(specimenCount) + " (Value: " + std::to_string(specimenValue) + ")", mainFont, 20);
    specimenText.setFillColor(sf::Color::Black);
    specimenText.setPosition(70, yPos);
    appWindow.draw(specimenText);
    yPos += 30;

    sf::Text moonRockText("Moon Rocks: " + std::to_string(moonRockCount) + " (Value: " + std::to_string(moonRockValue) + ")", mainFont, 20);
    moonRockText.setFillColor(sf::Color::Black);
    moonRockText.setPosition(70, yPos);
    appWindow.draw(moonRockText);
    yPos += 30;

    sf::Text meteoriteText("Meteorites: " + std::to_string(meteoriteCount) + " (Value: " + std::to_string(meteoriteValue) + ")", mainFont, 20);
    meteoriteText.setFillColor(sf::Color::Black);
    meteoriteText.setPosition(70, yPos);
    appWindow.draw(meteoriteText);
    yPos += 40;

    sf::Text valueText("Total Value: " + std::to_string(totalValue) + " coins", mainFont, 30);
    valueText.setFillColor(sf::Color::Black);
    valueText.setPosition(50, yPos);
    appWindow.draw(valueText);

    for (auto& button : museumButtons) {
        button.draw(appWindow);
    }
}

void ArchaeologyApp::renderExcavationSite() {
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile(activeExpedition->getBackgroundTexturePath())) {
        std::cerr << "Failed to load background texture: " << activeExpedition->getBackgroundTexturePath() << std::endl;
        sf::RectangleShape background(sf::Vector2f(1000, 700));
        background.setFillColor(activeExpedition->getBackgroundColor());
        appWindow.draw(background);
    }
    else {
        sf::Sprite backgroundSprite(bgTexture);
        backgroundSprite.setScale(
            1000.0f / bgTexture.getSize().x,
            700.0f / bgTexture.getSize().y
        );
        appWindow.draw(backgroundSprite);
    }

    sf::Text expeditionName(activeExpedition->getName(), mainFont, 40);
    expeditionName.setFillColor(sf::Color::Black);
    expeditionName.setPosition(400, 50);
    appWindow.draw(expeditionName);

    sf::Text moneyText("Money: " + std::to_string(archaeologist.money) + " coins", mainFont, 24);
    moneyText.setFillColor(sf::Color::Black);
    moneyText.setPosition(50, 50);
    appWindow.draw(moneyText);

    sf::Text foodText("Food: " + std::to_string(archaeologist.food), mainFont, 24);
    foodText.setFillColor(sf::Color::Black);
    foodText.setPosition(50, 90);
    appWindow.draw(foodText);

    int successPercent = static_cast<int>(activeExpedition->getSuccessChance() * 100.0f);
    sf::Text chanceText("Success chance: " + std::to_string(successPercent) + "%", mainFont, 20);
    chanceText.setFillColor(sf::Color::Black);
    chanceText.setPosition(50, 130);
    appWindow.draw(chanceText);

    if (purchasedHint) {
        sf::Text hintText("Required tool: " + activeExpedition->getRequiredTool(), mainFont, 30);
        hintText.setFillColor(sf::Color::Black);
        hintText.setPosition(350, 120);
        appWindow.draw(hintText);
    }

    if (!displayResult && chosenTool.empty()) {

        if (archaeologist.hasItem("Pickaxe")) {
            sf::Sprite pickaxeSprite(toolTextures["Pickaxe"]);
            pickaxeSprite.setPosition(200, 450);
            pickaxeSprite.setScale(0.1f, 0.1f);
            appWindow.draw(pickaxeSprite);
        }

        if (archaeologist.hasItem("Shovel")) {
            sf::Sprite shovelSprite(toolTextures["Shovel"]);
            shovelSprite.setPosition(400, 450);
            shovelSprite.setScale(0.1f, 0.1f);
            appWindow.draw(shovelSprite);
        }

        if (archaeologist.hasItem("Brush")) {
            sf::Sprite brushSprite(toolTextures["Brush"]);
            brushSprite.setPosition(600, 450);
            brushSprite.setScale(0.1f, 0.1f);
            appWindow.draw(brushSprite);
        }
    }

    if (displayResult) {
        if (excavationOutcome) {
            sf::RectangleShape resultBg(sf::Vector2f(400, 300));
            resultBg.setFillColor(sf::Color(200, 255, 200, 220));
            resultBg.setPosition(300, 250);
            resultBg.setOutlineThickness(5);
            resultBg.setOutlineColor(sf::Color::Green);
            appWindow.draw(resultBg);

            sf::Text successText("Success!", mainFont, 40);
            successText.setFillColor(sf::Color::Black);
            successText.setPosition(430, 280);
            appWindow.draw(successText);

            sf::Text foundText("You found a treasure!", mainFont, 30);
            foundText.setFillColor(sf::Color::Black);
            foundText.setPosition(380, 350);
            appWindow.draw(foundText);

            Artifact loot(activeExpedition->getArtifactTexturePath(),
                sf::Vector2f(500, 420), 40);
            loot.render(appWindow);

            sf::Text continueText("Click to continue digging", mainFont, 20);
            continueText.setFillColor(sf::Color::Black);
            appWindow.draw(continueText);
        }
        else {
            sf::RectangleShape resultBg(sf::Vector2f(500, 200));
            resultBg.setFillColor(sf::Color(255, 200, 200, 220));
            resultBg.setPosition(250, 300);
            resultBg.setOutlineThickness(5);
            resultBg.setOutlineColor(sf::Color::Red);
            appWindow.draw(resultBg);

            sf::Text failText("Excavation Failed!", mainFont, 40);
            failText.setFillColor(sf::Color::Black);
            failText.setPosition(330, 330);
            appWindow.draw(failText);

            if (archaeologist.food <= 0) {
                sf::Text deathText("You ran out of food!", mainFont, 30);
                deathText.setFillColor(sf::Color::Black);
                deathText.setPosition(350, 380);
                appWindow.draw(deathText);

                sf::Text returnText("Click to return to main menu", mainFont, 20);
                returnText.setFillColor(sf::Color::Black);
                returnText.setPosition(400, 430);
                appWindow.draw(returnText);
            }
            else {
                sf::Text toolText("No artifact found this time!", mainFont, 30);
                toolText.setFillColor(sf::Color::Black);
                toolText.setPosition(380, 380);
                appWindow.draw(toolText);

                sf::Text continueText("Click to try again", mainFont, 20);
                continueText.setFillColor(sf::Color::Black);
                continueText.setPosition(420, 430);
                appWindow.draw(continueText);
            }
        }
    }

    if (!displayResult && chosenTool.empty()) {
        for (int i = 0; i < excavationButtons.size(); ++i) {
            if (i < 3) {
                std::string toolName;
                if (i == 0) toolName = "Pickaxe";
                else if (i == 1) toolName = "Shovel";
                else if (i == 2) toolName = "Brush";

                excavationButtons[i].setEnabled(archaeologist.hasItem(toolName));
            }
            else if (i == 3) {
                excavationButtons[i].setEnabled(archaeologist.canAfford(50) && !purchasedHint);
            }

            excavationButtons[i].draw(appWindow);
        }
    }
}

void ArchaeologyApp::renderSaveLoadMenu() {
    sf::RectangleShape background(sf::Vector2f(1000, 700));
    background.setFillColor(sf::Color(200, 200, 220));
    appWindow.draw(background);

    sf::Text title("Game Management", mainFont, 50);
    title.setFillColor(sf::Color::Black);
    title.setPosition(330, 100);
    appWindow.draw(title);

    sf::Text moneyText("Money: " + std::to_string(archaeologist.money) + " coins", mainFont, 30);
    moneyText.setFillColor(sf::Color::Black);
    appWindow.draw(moneyText);

    sf::Text foodText("Food: " + std::to_string(archaeologist.food), mainFont, 30);
    foodText.setFillColor(sf::Color::Black);
    foodText.setPosition(100, 100);
    appWindow.draw(foodText);

    for (auto& button : saveLoadButtons) {
        button.draw(appWindow);
    }
}

void ArchaeologyApp::renderGameEnd() {
    appWindow.clear(sf::Color::Black);

    sf::Text gameOverText("GAME OVER", mainFont, 80);
    gameOverText.setFillColor(sf::Color::Red);
    sf::FloatRect goRect = gameOverText.getLocalBounds();
    gameOverText.setOrigin(goRect.left + goRect.width / 2.0f, goRect.top + goRect.height / 2.0f);
    gameOverText.setPosition(500, 250);
    appWindow.draw(gameOverText);

    sf::Text restartText("Press SPACE to restart", mainFont, 40);
    restartText.setFillColor(sf::Color::White);
    sf::FloatRect rtRect = restartText.getLocalBounds();
    restartText.setOrigin(rtRect.left + rtRect.width / 2.0f, rtRect.top + rtRect.height / 2.0f);
    restartText.setPosition(500, 350);
    appWindow.draw(restartText);
}