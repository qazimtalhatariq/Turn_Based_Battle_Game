#ifndef CHARACTER_HPP
#define CHARACTER_HPP

#include <string>
#include <SFML/Graphics.hpp>
#include "InventoryList.hpp"

class Character {
private:
    std::string name;
    int maxHp;
    int hp;
    int baseDamage;
    int healingPower;
    InventoryList inventory;

    // Visual configuration
    sf::Vector2f position;
    sf::Color color;
    bool isPlayerControlled;

    // Shake animation state
    float shakeTimer;
    float originalX;

    // Item buffs
    bool strengthBuffActive;

    // Animation state
    float timeAccumulator;

public:
    Character(const std::string& name, int maxHp, int baseDamage, int healingPower, 
              sf::Vector2f position, sf::Color color, bool isPlayerControlled);

    // Getters
    std::string getName() const { return name; }
    int getHp() const { return hp; }
    int getMaxHp() const { return maxHp; }
    int getBaseDamage() const { return baseDamage; }
    int getHealingPower() const { return healingPower; }
    InventoryList& getInventory() { return inventory; }
    const InventoryList& getInventory() const { return inventory; }
    bool isPlayer() const { return isPlayerControlled; }
    bool isAlive() const { return hp > 0; }

    // Setters
    void setHp(int newHp);

    // Combat Actions
    int attack(Character& target, std::string& outLog);
    bool useItem(ItemType type, std::string& outLog);
    void takeDamage(int amount);
    void addPotion(ItemType type, const std::string& itemName);

    // Game loop update and rendering
    void update(float deltaTime);
    void draw(sf::RenderTarget& target, const sf::Font& font, bool isCurrentTurn);
    void triggerShake();
    
    // Set position
    void setPosition(sf::Vector2f pos);
    sf::Vector2f getPosition() const { return position; }
};

#endif // CHARACTER_HPP
