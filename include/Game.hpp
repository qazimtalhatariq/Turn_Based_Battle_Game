#ifndef GAME_HPP
#define GAME_HPP

#include <SFML/Graphics.hpp>
#include "Character.hpp"
#include "ActionStack.hpp"
#include <vector>
#include <string>
#include <cstdint>

enum class GameState {
    MAIN_MENU,
    BATTLE,
    HISTORY_POPUP,
    GAME_OVER
};

struct Button {
    sf::RectangleShape shape;
    sf::Text text;
    sf::Color idleColor;
    sf::Color hoverColor;
    bool isHovered;

    Button(sf::Vector2f size, sf::Vector2f pos, const std::string& label, const sf::Font& font, 
           sf::Color bgCol = sf::Color(40, 50, 70), sf::Color textCol = sf::Color::White)
        : text(font, label, 22), idleColor(bgCol), isHovered(false) 
    {
        shape.setSize(size);
        shape.setPosition(pos);
        shape.setFillColor(bgCol);
        shape.setOutlineThickness(1.5f);
        shape.setOutlineColor(sf::Color(100, 110, 130));

        centerText();

        // Compute hover color safely
        int r = std::min(255, bgCol.r + 25);
        int g = std::min(255, bgCol.g + 25);
        int b = std::min(255, bgCol.b + 25);
        hoverColor = sf::Color(static_cast<std::uint8_t>(r), static_cast<std::uint8_t>(g), static_cast<std::uint8_t>(b));
    }

    void centerText() {
        sf::FloatRect textBounds = text.getLocalBounds();
        sf::Vector2f pos = shape.getPosition();
        sf::Vector2f size = shape.getSize();
        text.setPosition({
            pos.x + (size.x - textBounds.size.x) / 2.f - textBounds.position.x,
            pos.y + (size.y - textBounds.size.y) / 2.f - textBounds.position.y
        });
    }

    void setBounds(sf::Vector2f pos, sf::Vector2f size) {
        shape.setPosition(pos);
        shape.setSize(size);
        centerText();
    }

    void setCharacterSize(unsigned int size) {
        text.setCharacterSize(size);
        centerText();
    }

    void update(sf::Vector2f mousePos) {
        if (shape.getGlobalBounds().contains(mousePos)) {
            shape.setFillColor(hoverColor);
            isHovered = true;
        } else {
            shape.setFillColor(idleColor);
            isHovered = false;
        }
    }

    bool isClicked(sf::Vector2f mousePos) const {
        return shape.getGlobalBounds().contains(mousePos);
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(shape);
        target.draw(text);
    }
};

struct FloatingText {
    sf::Text text;
    sf::Vector2f velocity;
    float lifetime; // in seconds
    float maxLifetime;

    FloatingText(const std::string& str, sf::Vector2f pos, sf::Color color, const sf::Font& font, float duration = 1.2f)
        : text(font, str, 30), velocity(0.f, -40.f), lifetime(duration), maxLifetime(duration) 
    {
        text.setFillColor(color);
        text.setStyle(sf::Text::Bold);
        text.setOutlineThickness(1.5f);
        text.setOutlineColor(sf::Color::Black);
        text.setPosition(pos);
    }

    void update(float deltaTime) {
        text.move(velocity * deltaTime);
        lifetime -= deltaTime;
        
        // Fade out
        float alphaRatio = std::max(0.0f, lifetime / maxLifetime);
        sf::Color col = text.getFillColor();
        col.a = static_cast<std::uint8_t>(alphaRatio * 255);
        text.setFillColor(col);
        
        sf::Color outCol = text.getOutlineColor();
        outCol.a = static_cast<std::uint8_t>(alphaRatio * 255);
        text.setOutlineColor(outCol);
    }

    bool isExpired() const {
        return lifetime <= 0.0f;
    }

    void draw(sf::RenderTarget& target) const {
        target.draw(text);
    }
};

class Game {
private:
    sf::RenderWindow window;
    GameState state;
    sf::Font font;

    // Characters
    Character* player1;
    Character* player2;

    // Game Mode & Turn Logic
    bool vsAI;
    bool isPlayer1Turn;
    bool isWaitingForAI;
    float aiTimer; // Delay computer move so it's readable
    const float AI_MOVE_DELAY = 1.0f; // 1 second delay

    // Action Stack & Log History
    ActionStack actionHistory;
    
    // UI Buttons
    // Main Menu
    Button btnOnePlayer;
    Button btnTwoPlayer;
    Button btnExitMenu;

    // Battle Mode Controls
    Button btnAttack;
    Button btnUseHP;
    Button btnUseStr;
    Button btnHistory;
    Button btnFlee;

    // History Panel Controls
    Button btnCloseHistory;

    // Game Over Controls
    Button btnPlayAgain;
    Button btnBackToMenu;
    Button btnGameOverExit;

    // Animations / Visuals
    std::vector<FloatingText> floatingTexts;
    std::string battleStatusText;
    std::string winnerName;

    // Background graphics & aesthetics
    sf::VertexArray bgGradient;
    sf::RectangleShape panelShape;

    // Helper functions
    void recalculateLayout();
    void resetGame(bool singlePlayer);
    void endTurn();
    void executeAITurn();
    void logAction(const std::string& log);
    void spawnFloatingText(const std::string& str, sf::Vector2f pos, sf::Color color);

public:
    Game();
    ~Game();

    void run();
    void processEvents();
    void update(float deltaTime);
    void render();
};

#endif // GAME_HPP
