#include "Player.h"

Player::Player(int startMoney, int startFood)
    : money(startMoney), food(startFood) {
}

void Player::saveProgress(const std::string& filename) {
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) return;

    outFile.write(reinterpret_cast<const char*>(&money), sizeof(money));
    outFile.write(reinterpret_cast<const char*>(&food), sizeof(food));

    size_t inventorySize = inventory.size();
    outFile.write(reinterpret_cast<const char*>(&inventorySize), sizeof(inventorySize));
    for (const auto& item : inventory) {
        size_t length = item.size();
        outFile.write(reinterpret_cast<const char*>(&length), sizeof(length));
        outFile.write(item.c_str(), length);
    }
}

void Player::loadProgress(const std::string& filename) {
    std::ifstream inFile(filename, std::ios::binary);
    if (!inFile) return;

    inFile.read(reinterpret_cast<char*>(&money), sizeof(money));
    inFile.read(reinterpret_cast<char*>(&food), sizeof(food));

    size_t inventorySize;
    inFile.read(reinterpret_cast<char*>(&inventorySize), sizeof(inventorySize));
    inventory.clear();

    for (size_t i = 0; i < inventorySize; ++i) {
        size_t length;
        inFile.read(reinterpret_cast<char*>(&length), sizeof(length));

        std::string item(length, '\0');
        inFile.read(&item[0], length);
        inventory.push_back(item);
    }
}

bool Player::canAfford(int cost) {
    return money >= cost;
}

void Player::spendMoney(int amount) {
    if (money >= amount) {
        money -= amount;
    }
}

void Player::buyItem(const std::string& item, int price, int foodUnits) {
    if (money >= price) {
        money -= price;
        food += foodUnits;
        inventory.push_back(item);
    }
}

bool Player::hasItem(const std::string& item) {
    return std::find(inventory.begin(), inventory.end(), item) != inventory.end();
}

void Player::eatFood() {
    if (food > 0) {
        food--;
    }
}

void Player::addLoot(const std::string& loot) {
    inventory.push_back(loot);
}

void Player::sellLoot() {
    int total = 0;
    std::vector<std::string> newInventory;

    for (const auto& item : inventory) {
        if (item == "Ancient fossil") {
            total += 100;
        }
        else if (item == "Sea shell") {
            total += 80;
        }
        else if (item == "Sunken treasure") {
            total += 150;
        }
        else if (item == "Volcanic crystal") {
            total += 120;
        }
        else if (item == "Obsidian") {
            total += 90;
        }
        else if (item == "Lava rock") {
            total += 110;
        }
        else if (item == "Lunar specimen") {
            total += 200;
        }
        else if (item == "Moon rock") {
            total += 180;
        }
        else if (item == "Meteorite fragment") {
            total += 220;
        }
        else {
            newInventory.push_back(item);
        }
    }

    if (total > 0) {
        money += total;
        inventory = newInventory;
    }
}

int Player::getToolCount() const {
    int count = 0;
    for (const auto& item : inventory) {
        if (item == "Pickaxe" || item == "Shovel" || item == "Brush") {
            count++;
        }
    }
    return count;
}

int Player::getLootCount() const {
    int count = 0;
    for (const auto& item : inventory) {
        if (item != "Pickaxe" && item != "Shovel" && item != "Brush" &&
            item != "Hint" && item != "Rations" && item != "Expedition") {
            count++;
        }
    }
    return count;
}