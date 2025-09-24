#pragma once
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

class Player {
public:
    int money;
    int food;
    std::vector<std::string> inventory;

    Player(int startMoney = 500, int startFood = 10);
    void saveProgress(const std::string& filename);
    void loadProgress(const std::string& filename);
    bool canAfford(int cost);
    void spendMoney(int amount);
    void buyItem(const std::string& item, int price, int foodUnits = 0);
    bool hasItem(const std::string& item);
    void eatFood();
    void addLoot(const std::string& loot);
    void sellLoot();
    int getToolCount() const;
    int getLootCount() const;
};