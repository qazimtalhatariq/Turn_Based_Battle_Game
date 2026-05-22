#include "Character.hpp"
#include <cstdlib>
#include <algorithm>
#include <cmath>

Character::Character(const std::string& name, int maxHp, int baseDamage, int healingPower, 
                     sf::Vector2f position, sf::Color color, bool isPlayerControlled)
    : name(name), maxHp(maxHp), hp(maxHp), baseDamage(baseDamage), healingPower(healingPower),
      position(position), color(color), isPlayerControlled(isPlayerControlled),
      shakeTimer(0.0f), originalX(position.x), strengthBuffActive(false), timeAccumulator(0.0f) 
{
    // Populate initial inventory
    inventory.push_back(ItemType::HEALTH_POTION, "Health Potion");
    inventory.push_back(ItemType::HEALTH_POTION, "Health Potion");
    inventory.push_back(ItemType::HEALTH_POTION, "Health Potion");
    inventory.push_back(ItemType::ELIXIR_OF_STRENGTH, "Strength Elixir");
}

void Character::setHp(int newHp) {
    hp = std::clamp(newHp, 0, maxHp);
}

int Character::attack(Character& target, std::string& outLog) {
    // Generate base damage with random variance (-3 to +3)
    int variance = (rand() % 7) - 3;
    int dmg = baseDamage + variance;
    if (dmg < 1) dmg = 1;

    bool doubleDamage = false;
    if (strengthBuffActive) {
        dmg *= 2;
        strengthBuffActive = false;
        doubleDamage = true;
    }

    target.takeDamage(dmg);
    target.triggerShake();

    if (doubleDamage) {
        outLog = name + " unleashed strength buff! Dealt " + std::to_string(dmg) + " DMG to " + target.getName() + "!";
    } else {
        outLog = name + " attacked " + target.getName() + " for " + std::to_string(dmg) + " DMG.";
    }

    return dmg;
}

bool Character::useItem(ItemType type, std::string& outLog) {
    if (inventory.getItemCount(type) == 0) {
        outLog = name + " has no " + (type == ItemType::HEALTH_POTION ? "Health Potions" : "Strength Elixirs") + " left!";
        return false;
    }

    if (type == ItemType::HEALTH_POTION) {
        if (hp >= maxHp) {
            outLog = name + " is already at maximum HP!";
            return false;
        }

        int healAmount = healingPower;
        int oldHp = hp;
        hp = std::min(maxHp, hp + healAmount);
        int actualHeal = hp - oldHp;

        inventory.remove(type);
        outLog = name + " healed for " + std::to_string(actualHeal) + " HP with a Health Potion.";
        return true;
    } 
    else if (type == ItemType::ELIXIR_OF_STRENGTH) {
        if (strengthBuffActive) {
            outLog = name + " already has Strength Elixir buff active!";
            return false;
        }

        strengthBuffActive = true;
        inventory.remove(type);
        outLog = name + " consumed Strength Elixir. Next attack deals 2x damage!";
        return true;
    }

    return false;
}

void Character::takeDamage(int amount) {
    hp = std::max(0, hp - amount);
}

void Character::addPotion(ItemType type, const std::string& itemName) {
    inventory.push_back(type, itemName);
}

void Character::triggerShake() {
    shakeTimer = 0.3f; // shake for 0.3 seconds
}

void Character::setPosition(sf::Vector2f pos) {
    position = pos;
    originalX = pos.x;
}

void Character::update(float deltaTime) {
    timeAccumulator += deltaTime;
    if (shakeTimer > 0.0f) {
        shakeTimer -= deltaTime;
        // Apply high-frequency shake offset to x coordinate
        float offset = std::sin(shakeTimer * 60.0f) * 8.0f;
        position.x = originalX + offset;
        if (shakeTimer <= 0.0f) {
            position.x = originalX;
        }
    }
}

void Character::draw(sf::RenderTarget& target, const sf::Font& font, bool isCurrentTurn) {
    float cardW = 110.f;
    float cardH = 145.f;

    // 1. Draw Drop Shadow (Classic retro vibe)
    sf::RectangleShape shadow(sf::Vector2f(cardW, cardH));
    shadow.setPosition({position.x + 6.f, position.y + 6.f});
    shadow.setFillColor(sf::Color(0, 0, 0, 90));
    target.draw(shadow);

    // 2. Outer glow border for active turn
    if (isCurrentTurn) {
        sf::RectangleShape glow(sf::Vector2f(cardW + 12.f, cardH + 12.f));
        glow.setPosition({position.x - 6.f, position.y - 6.f});
        glow.setFillColor(sf::Color(0, 0, 0, 0));
        glow.setOutlineThickness(3.f);
        glow.setOutlineColor(sf::Color(255, 215, 0, 120)); // Soft gold glow
        target.draw(glow);
    }

    // 3. Draw Character Body (Sleek card layout)
    sf::RectangleShape body(sf::Vector2f(cardW, cardH));
    body.setPosition(position);
    body.setFillColor(color);
    
    if (isCurrentTurn) {
        body.setOutlineThickness(3.f);
        body.setOutlineColor(sf::Color(255, 215, 0)); // Bright Gold
    } else {
        body.setOutlineThickness(2.f);
        body.setOutlineColor(sf::Color(100, 110, 130, 200));
    }
    target.draw(body);

    // 4. Draw Health Bar Background (above character) — larger for readability
    sf::Vector2f barSize(200.f, 28.f);
    const float nameToBarGap = 16.f; // vertical space between name label and HP bar
    sf::Vector2f barPos(position.x + (cardW - barSize.x) / 2.f, position.y - 62.f);
    
    sf::RectangleShape barBg(barSize);
    barBg.setPosition(barPos);
    barBg.setFillColor(sf::Color(50, 50, 65));
    barBg.setOutlineThickness(1.5f);
    barBg.setOutlineColor(sf::Color(130, 140, 160));
    target.draw(barBg);

    // Health Bar Fill (Green to Red transition depending on health ratio)
    float hpRatio = static_cast<float>(hp) / maxHp;
    if (hpRatio > 0.0f) {
        sf::RectangleShape barFill(sf::Vector2f(barSize.x * hpRatio, barSize.y));
        barFill.setPosition(barPos);
        
        sf::Color fillCol;
        if (hpRatio > 0.5f) {
            fillCol = sf::Color(46, 204, 113); // Emerald Green
        } else if (hpRatio > 0.2f) {
            fillCol = sf::Color(241, 196, 15);  // Sunflower Yellow
        } else {
            fillCol = sf::Color(231, 76, 60);   // Alizarin Red
        }
        barFill.setFillColor(fillCol);
        target.draw(barFill);
    }

    // 5. Texts: Name & HP Numbers
    sf::Text nameText(font);
    nameText.setString(name);
    nameText.setCharacterSize(30);
    nameText.setFillColor(sf::Color::White);
    nameText.setStyle(sf::Text::Bold);
    nameText.setOutlineThickness(1.f);
    nameText.setOutlineColor(sf::Color(0, 0, 0, 150));
    sf::FloatRect nameBounds = nameText.getLocalBounds();
    float nameX = barPos.x + (barSize.x - nameBounds.size.x) / 2.f - nameBounds.position.x;
    float nameY = barPos.y - nameToBarGap - nameBounds.size.y - nameBounds.position.y;
    nameText.setPosition({nameX, nameY});
    target.draw(nameText);

    sf::Text hpText(font);
    hpText.setString(std::to_string(hp) + " / " + std::to_string(maxHp) + " HP");
    hpText.setCharacterSize(22);
    hpText.setFillColor(sf::Color::White);
    hpText.setStyle(sf::Text::Bold);
    hpText.setPosition({barPos.x + (barSize.x - hpText.getLocalBounds().size.x) / 2.f, barPos.y + 3.f});
    target.draw(hpText);

    // 6. Classic Turn bobbing pointer cursor
    if (isCurrentTurn) {
        float bobOffset = std::sin(timeAccumulator * 8.0f) * 6.0f;
        sf::CircleShape pointer(10.f, 3); // 3 points = triangle pointing down
        pointer.setFillColor(sf::Color(255, 215, 0)); // Gold
        pointer.setOutlineThickness(1.5f);
        pointer.setOutlineColor(sf::Color::Black);
        pointer.setRotation(sf::degrees(180.f));
        
        float pointerX = barPos.x + (barSize.x / 2.f) + 10.f;
        float pointerY = nameY - 22.f + bobOffset;
        pointer.setPosition({pointerX, pointerY});
        target.draw(pointer);
    }

    // 7. Buff indicator
    if (strengthBuffActive) {
        sf::Text buffText(font);
        buffText.setString("2x DMG BUFF");
        buffText.setCharacterSize(22);
        buffText.setFillColor(sf::Color(255, 179, 0));
        buffText.setStyle(sf::Text::Bold);
        buffText.setOutlineThickness(1.f);
        buffText.setOutlineColor(sf::Color(0, 0, 0, 180));
        buffText.setPosition({position.x + (cardW - buffText.getLocalBounds().size.x) / 2.f, position.y + cardH + 8.f});
        target.draw(buffText);
    }
    
    // 8. Draw Inventory Count below character card
    std::string invStr = "HP Potions: " + std::to_string(inventory.getItemCount(ItemType::HEALTH_POTION)) + 
                         "\nSTR Elixirs: " + std::to_string(inventory.getItemCount(ItemType::ELIXIR_OF_STRENGTH));
    sf::Text invText(font);
    invText.setString(invStr);
    invText.setCharacterSize(22);
    invText.setFillColor(sf::Color(180, 190, 210));
    invText.setPosition({position.x + 2.f, position.y + cardH + 12.f});
    target.draw(invText);
}
