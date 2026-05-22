#include "Game.hpp"
#include <iostream>
#include <ctime>
#include <algorithm>

Game::Game() 
    : window(sf::VideoMode({1024, 768}), "Turn-Based Battle Arena"),
      state(GameState::MAIN_MENU),
      player1(nullptr),
      player2(nullptr),
      vsAI(true),
      isPlayer1Turn(true),
      isWaitingForAI(false),
      aiTimer(0.0f),
      
      // Initialize all buttons with temporary bounds; recalculateLayout overrides them immediately
      btnOnePlayer(sf::Vector2f(240.f, 50.f), sf::Vector2f(280.f, 240.f), "1 Player (vs Computer)", font, sf::Color(30, 144, 255)),
      btnTwoPlayer(sf::Vector2f(240.f, 50.f), sf::Vector2f(280.f, 310.f), "2 Players (Local PvP)", font, sf::Color(72, 61, 139)),
      btnExitMenu(sf::Vector2f(240.f, 50.f), sf::Vector2f(280.f, 380.f), "Exit Game", font, sf::Color(139, 0, 0)),
      
      btnAttack(sf::Vector2f(130.f, 40.f), sf::Vector2f(20.f, 475.f), "Attack (A)", font, sf::Color(176, 58, 46)),
      btnUseHP(sf::Vector2f(130.f, 40.f), sf::Vector2f(160.f, 475.f), "HP Potion (H)", font, sf::Color(39, 174, 96)),
      btnUseStr(sf::Vector2f(130.f, 40.f), sf::Vector2f(300.f, 475.f), "STR Elixir (S)", font, sf::Color(212, 172, 13)),
      btnHistory(sf::Vector2f(130.f, 40.f), sf::Vector2f(440.f, 475.f), "History Stack (L)", font, sf::Color(44, 62, 80)),
      btnFlee(sf::Vector2f(130.f, 40.f), sf::Vector2f(580.f, 475.f), "Flee (F)", font, sf::Color(127, 140, 141)),
      
      btnCloseHistory(sf::Vector2f(160.f, 45.f), sf::Vector2f(320.f, 490.f), "Close Log", font, sf::Color(142, 68, 173)),
      
      btnPlayAgain(sf::Vector2f(200.f, 48.f), sf::Vector2f(300.f, 300.f), "Fight Again", font, sf::Color(39, 174, 96)),
      btnBackToMenu(sf::Vector2f(200.f, 48.f), sf::Vector2f(300.f, 360.f), "Main Menu", font, sf::Color(41, 128, 185)),
      btnGameOverExit(sf::Vector2f(200.f, 48.f), sf::Vector2f(300.f, 420.f), "Exit", font, sf::Color(192, 57, 43)),
      
      battleStatusText("Welcome to the Arena!")
{
    // Seed random number generator
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    // Load Arial font from local directory (copied from system)
    if (!font.openFromFile("assets/arial.ttf")) {
        std::cerr << "Error loading font! Make sure assets/arial.ttf exists in the project root." << std::endl;
    }

    // Set up main background gradient and containers
    bgGradient.setPrimitiveType(sf::PrimitiveType::TriangleStrip);
    bgGradient.resize(4);

    panelShape.setFillColor(sf::Color(27, 27, 58, 200)); // semi-transparent card (glassmorphism feel)
    panelShape.setOutlineThickness(1.5f);
    panelShape.setOutlineColor(sf::Color(100, 110, 140));

    recalculateLayout();
}

Game::~Game() {
    delete player1;
    delete player2;
}

void Game::recalculateLayout() {
    sf::Vector2u windowSize = window.getSize();
    float width = static_cast<float>(windowSize.x);
    float height = static_cast<float>(windowSize.y);

    // 1. Update background gradient (Modern classic look - dark violet to deep space black)
    bgGradient[0].position = sf::Vector2f(0.f, 0.f);
    bgGradient[0].color = sf::Color(30, 15, 55);
    bgGradient[1].position = sf::Vector2f(width, 0.f);
    bgGradient[1].color = sf::Color(30, 15, 55);
    bgGradient[2].position = sf::Vector2f(0.f, height);
    bgGradient[2].color = sf::Color(8, 6, 15);
    bgGradient[3].position = sf::Vector2f(width, height);
    bgGradient[3].color = sf::Color(8, 6, 15);

    // 2. Main Menu layout
    float menuBtnW = std::clamp(width * 0.38f, 300.f, 480.f);
    float menuBtnH = std::clamp(height * 0.085f, 50.f, 75.f);
    float menuX = (width - menuBtnW) / 2.f;

    btnOnePlayer.setBounds({menuX, height * 0.40f}, {menuBtnW, menuBtnH});
    btnTwoPlayer.setBounds({menuX, height * 0.51f}, {menuBtnW, menuBtnH});
    btnExitMenu.setBounds({menuX, height * 0.62f}, {menuBtnW, menuBtnH});
    
    unsigned int menuCharSize = static_cast<unsigned int>(std::clamp(menuBtnH * 0.50f, 28.f, 38.f));
    btnOnePlayer.setCharacterSize(menuCharSize);
    btnTwoPlayer.setCharacterSize(menuCharSize);
    btnExitMenu.setCharacterSize(menuCharSize);

    // 3. Battle Arena Layout
    if (player1) {
        float p1_x = width * 0.22f - 70.f; // Centered around 22% mark
        float p1_y = height * 0.30f - 90.f;
        player1->setPosition({p1_x, p1_y});
    }
    if (player2) {
        float p2_x = width * 0.78f - 70.f; // Centered around 78% mark
        float p2_y = height * 0.30f - 90.f;
        player2->setPosition({p2_x, p2_y});
    }

    // Battle Control Panel
    float panelMargin = 20.f;
    float panelW = width - (panelMargin * 2.f);
    float panelH = std::clamp(height * 0.28f, 170.f, 240.f);
    float panelX = panelMargin;
    float panelY = height - panelH - panelMargin;
    panelShape.setSize({panelW, panelH});
    panelShape.setPosition({panelX, panelY});

    // 5 buttons distributed evenly across the panel width
    float innerMargin = 20.f;
    float btnY = panelY + innerMargin;
    float btnSpacing = (panelW - (innerMargin * 2.f)) / 5.f;
    float battleBtnW = btnSpacing - 15.f; // spacing gap
    float battleBtnH = std::clamp(panelH * 0.35f, 45.f, 60.f);

    btnAttack.setBounds({panelX + innerMargin + 0.f * btnSpacing, btnY}, {battleBtnW, battleBtnH});
    btnUseHP.setBounds({panelX + innerMargin + 1.f * btnSpacing, btnY}, {battleBtnW, battleBtnH});
    btnUseStr.setBounds({panelX + innerMargin + 2.f * btnSpacing, btnY}, {battleBtnW, battleBtnH});
    btnHistory.setBounds({panelX + innerMargin + 3.f * btnSpacing, btnY}, {battleBtnW, battleBtnH});
    btnFlee.setBounds({panelX + innerMargin + 4.f * btnSpacing, btnY}, {battleBtnW, battleBtnH});

    unsigned int battleCharSize = static_cast<unsigned int>(std::clamp(battleBtnH * 0.50f, 22.f, 30.f));
    btnAttack.setCharacterSize(battleCharSize);
    btnUseHP.setCharacterSize(battleCharSize);
    btnUseStr.setCharacterSize(battleCharSize);
    btnHistory.setCharacterSize(battleCharSize);
    btnFlee.setCharacterSize(battleCharSize);

    // 4. History Panel Popup Modal
    float modalW = std::clamp(width * 0.65f, 450.f, 750.f);
    float modalH = std::clamp(height * 0.70f, 320.f, 550.f);
    float modalY = (height - modalH) / 2.f;

    float closeBtnW = std::clamp(modalW * 0.35f, 150.f, 220.f);
    float closeBtnH = std::clamp(modalH * 0.10f, 35.f, 50.f);
    btnCloseHistory.setBounds({(width - closeBtnW) / 2.f, modalY + modalH - closeBtnH - 25.f}, {closeBtnW, closeBtnH});
    btnCloseHistory.setCharacterSize(static_cast<unsigned int>(std::clamp(closeBtnH * 0.50f, 22.f, 28.f)));

    // 5. Game Over Layout
    float goBtnW = std::clamp(width * 0.32f, 240.f, 360.f);
    float goBtnH = std::clamp(height * 0.085f, 48.f, 65.f);
    float goX = (width - goBtnW) / 2.f;
    float goYStart = height * 0.44f;
    float goSpacing = goBtnH + 16.f;

    btnPlayAgain.setBounds({goX, goYStart}, {goBtnW, goBtnH});
    btnBackToMenu.setBounds({goX, goYStart + goSpacing}, {goBtnW, goBtnH});
    btnGameOverExit.setBounds({goX, goYStart + goSpacing * 2.f}, {goBtnW, goBtnH});

    unsigned int goCharSize = static_cast<unsigned int>(std::clamp(goBtnH * 0.50f, 24.f, 34.f));
    btnPlayAgain.setCharacterSize(goCharSize);
    btnBackToMenu.setCharacterSize(goCharSize);
    btnGameOverExit.setCharacterSize(goCharSize);
}

void Game::resetGame(bool singlePlayer) {
    delete player1;
    delete player2;

    vsAI = singlePlayer;

    // Player 1: Soft red/salmon character shape
    player1 = new Character("Player 1", 100, 15, 30, sf::Vector2f(150.f, 180.f), sf::Color(0, 255, 255), true); // Aqua

    if (vsAI) {
        // AI: Purple/Dark blue character shape
        player2 = new Character("Boss AI", 120, 12, 25, sf::Vector2f(510.f, 180.f), sf::Color(155, 89, 182), false);
    } else {
        // Player 2: Blue character shape
        player2 = new Character("Player 2", 100, 15, 30, sf::Vector2f(510.f, 180.f), sf::Color(255, 215, 0), true); // Gold
    }

    isPlayer1Turn = true;
    isWaitingForAI = false;
    aiTimer = 0.0f;
    battleStatusText = "The battle has commenced! Strike first!";
    floatingTexts.clear();
    actionHistory.clear();
    logAction("Game started. " + player1->getName() + " vs " + player2->getName());

    state = GameState::BATTLE;
    recalculateLayout();
}

void Game::logAction(const std::string& log) {
    actionHistory.push(log);
    battleStatusText = log;
}

void Game::spawnFloatingText(const std::string& str, sf::Vector2f pos, sf::Color color) {
    floatingTexts.push_back(FloatingText(str, pos, color, font));
}

void Game::endTurn() {
    // Check if target died
    if (!player1->isAlive()) {
        winnerName = player2->getName();
        logAction(player2->getName() + " stands victorious! Game Over.");
        state = GameState::GAME_OVER;
        return;
    }
    if (!player2->isAlive()) {
        winnerName = player1->getName();
        logAction(player1->getName() + " stands victorious! Game Over.");
        state = GameState::GAME_OVER;
        return;
    }

    // Switch turns
    isPlayer1Turn = !isPlayer1Turn;

    // Trigger AI scheduling if needed
    if (vsAI && !isPlayer1Turn) {
        isWaitingForAI = true;
        aiTimer = AI_MOVE_DELAY;
        battleStatusText = "Boss AI is contemplating its move...";
    }
}

void Game::executeAITurn() {
    if (!player2 || !player1) return;

    std::string outLog;
    float p2HpPercent = static_cast<float>(player2->getHp()) / player2->getMaxHp();
    int hpPotionCount = player2->getInventory().getItemCount(ItemType::HEALTH_POTION);
    int strElixirCount = player2->getInventory().getItemCount(ItemType::ELIXIR_OF_STRENGTH);

    // Greedy AI rules:
    // 1. Critical Health: Heal if HP is low (< 35%) and has potions
    if (p2HpPercent < 0.35f && hpPotionCount > 0) {
        int oldHp = player2->getHp();
        if (player2->useItem(ItemType::HEALTH_POTION, outLog)) {
            spawnFloatingText("+" + std::to_string(player2->getHp() - oldHp) + " HP", 
                              {player2->getPosition().x + 20.f, player2->getPosition().y - 80.f}, 
                              sf::Color::Green);
            logAction(outLog);
        }
    }
    // 2. Medium/High Health: If has Elixir and buff is not active, use it (40% chance to play tactically)
    else if (strElixirCount > 0 && !player2->getInventory().isEmpty() && (rand() % 10 < 4)) {
        if (player2->useItem(ItemType::ELIXIR_OF_STRENGTH, outLog)) {
            spawnFloatingText("STR UP", 
                              {player2->getPosition().x + 20.f, player2->getPosition().y - 80.f}, 
                              sf::Color(255, 179, 0));
            logAction(outLog);
        }
    }
    // 3. Default: Attack the player
    else {
        sf::Vector2f targetPos = player1->getPosition();
        int damageDealt = player2->attack(*player1, outLog);
        spawnFloatingText("-" + std::to_string(damageDealt), 
                          {targetPos.x + 30.f, targetPos.y + 40.f}, 
                          sf::Color::Red);
        logAction(outLog);
    }

    endTurn();
}

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        processEvents();
        
        float deltaTime = clock.restart().asSeconds();
        update(deltaTime);
        
        render();
    }
}

void Game::processEvents() {
    while (const auto event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
            return;
        }

        if (const auto* resized = event->getIf<sf::Event::Resized>()) {
            window.setView(sf::View(sf::FloatRect({0.f, 0.f}, {static_cast<float>(resized->size.x), static_cast<float>(resized->size.y)})));
            recalculateLayout();
        }

        sf::Vector2i pixelMousePos = sf::Mouse::getPosition(window);
        sf::Vector2f mousePos = window.mapPixelToCoords(pixelMousePos);

        // State-specific Mouse Hover Updates
        if (state == GameState::MAIN_MENU) {
            btnOnePlayer.update(mousePos);
            btnTwoPlayer.update(mousePos);
            btnExitMenu.update(mousePos);
        } 
        else if (state == GameState::BATTLE) {
            // Only update buttons if it's a player controlled turn
            bool isHumanTurn = isPlayer1Turn || (!vsAI && !isPlayer1Turn);
            if (isHumanTurn && !isWaitingForAI) {
                btnAttack.update(mousePos);
                btnUseHP.update(mousePos);
                btnUseStr.update(mousePos);
                btnHistory.update(mousePos);
                btnFlee.update(mousePos);
            }
        } 
        else if (state == GameState::HISTORY_POPUP) {
            btnCloseHistory.update(mousePos);
        } 
        else if (state == GameState::GAME_OVER) {
            btnPlayAgain.update(mousePos);
            btnBackToMenu.update(mousePos);
            btnGameOverExit.update(mousePos);
        }

        // Mouse click triggers
        if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>()) {
            if (mouseButton->button == sf::Mouse::Button::Left) {
                if (state == GameState::MAIN_MENU) {
                    if (btnOnePlayer.isClicked(mousePos)) {
                        resetGame(true);
                    } else if (btnTwoPlayer.isClicked(mousePos)) {
                        resetGame(false);
                    } else if (btnExitMenu.isClicked(mousePos)) {
                        window.close();
                    }
                } 
                else if (state == GameState::BATTLE) {
                    bool isHumanTurn = isPlayer1Turn || (!vsAI && !isPlayer1Turn);
                    if (isHumanTurn && !isWaitingForAI) {
                        Character* activeChar = isPlayer1Turn ? player1 : player2;
                        Character* targetChar = isPlayer1Turn ? player2 : player1;
                        std::string outLog;

                        if (btnAttack.isClicked(mousePos)) {
                            int damage = activeChar->attack(*targetChar, outLog);
                            spawnFloatingText("-" + std::to_string(damage), 
                                              {targetChar->getPosition().x + 30.f, targetChar->getPosition().y + 40.f}, 
                                              sf::Color::Red);
                            logAction(outLog);
                            endTurn();
                        } 
                        else if (btnUseHP.isClicked(mousePos)) {
                            int oldHp = activeChar->getHp();
                            if (activeChar->useItem(ItemType::HEALTH_POTION, outLog)) {
                                spawnFloatingText("+" + std::to_string(activeChar->getHp() - oldHp) + " HP", 
                                                  {activeChar->getPosition().x + 20.f, activeChar->getPosition().y - 80.f}, 
                                                  sf::Color::Green);
                                logAction(outLog);
                                endTurn();
                            } else {
                                spawnFloatingText("No HP Potions!", {activeChar->getPosition().x, activeChar->getPosition().y - 80.f}, sf::Color::Yellow);
                            }
                        } 
                        else if (btnUseStr.isClicked(mousePos)) {
                            if (activeChar->useItem(ItemType::ELIXIR_OF_STRENGTH, outLog)) {
                                spawnFloatingText("STR UP", 
                                                  {activeChar->getPosition().x + 20.f, activeChar->getPosition().y - 80.f}, 
                                                  sf::Color(255, 179, 0));
                                logAction(outLog);
                                endTurn();
                            } else {
                                spawnFloatingText("Already buffed / No Elixirs!", {activeChar->getPosition().x - 20.f, activeChar->getPosition().y - 80.f}, sf::Color::Yellow);
                            }
                        } 
                        else if (btnHistory.isClicked(mousePos)) {
                            state = GameState::HISTORY_POPUP;
                        } 
                        else if (btnFlee.isClicked(mousePos)) {
                            winnerName = targetChar->getName();
                            logAction(activeChar->getName() + " fled the battle arena! Coward!");
                            state = GameState::GAME_OVER;
                        }
                    }
                } 
                else if (state == GameState::HISTORY_POPUP) {
                    if (btnCloseHistory.isClicked(mousePos)) {
                        state = GameState::BATTLE;
                    }
                } 
                else if (state == GameState::GAME_OVER) {
                    if (btnPlayAgain.isClicked(mousePos)) {
                        resetGame(vsAI);
                    } else if (btnBackToMenu.isClicked(mousePos)) {
                        state = GameState::MAIN_MENU;
                    } else if (btnGameOverExit.isClicked(mousePos)) {
                        window.close();
                    }
                }
            }
        }

        // Keyboard triggers in battle mode
        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
            if (state == GameState::BATTLE) {
                bool isHumanTurn = isPlayer1Turn || (!vsAI && !isPlayer1Turn);
                if (isHumanTurn && !isWaitingForAI) {
                    Character* activeChar = isPlayer1Turn ? player1 : player2;
                    Character* targetChar = isPlayer1Turn ? player2 : player1;
                    std::string outLog;

                    if (keyPressed->code == sf::Keyboard::Key::A) {
                        int damage = activeChar->attack(*targetChar, outLog);
                        spawnFloatingText("-" + std::to_string(damage), 
                                          {targetChar->getPosition().x + 30.f, targetChar->getPosition().y + 40.f}, 
                                          sf::Color::Red);
                        logAction(outLog);
                        endTurn();
                    } 
                    else if (keyPressed->code == sf::Keyboard::Key::H) {
                        int oldHp = activeChar->getHp();
                        if (activeChar->useItem(ItemType::HEALTH_POTION, outLog)) {
                            spawnFloatingText("+" + std::to_string(activeChar->getHp() - oldHp) + " HP", 
                                              {activeChar->getPosition().x + 20.f, activeChar->getPosition().y - 80.f}, 
                                              sf::Color::Green);
                            logAction(outLog);
                            endTurn();
                        } else {
                            spawnFloatingText("No HP Potions!", {activeChar->getPosition().x, activeChar->getPosition().y - 80.f}, sf::Color::Yellow);
                        }
                    } 
                    else if (keyPressed->code == sf::Keyboard::Key::S) {
                        if (activeChar->useItem(ItemType::ELIXIR_OF_STRENGTH, outLog)) {
                            spawnFloatingText("STR UP", 
                                              {activeChar->getPosition().x + 20.f, activeChar->getPosition().y - 80.f}, 
                                              sf::Color(255, 179, 0));
                            logAction(outLog);
                            endTurn();
                        } else {
                            spawnFloatingText("Already buffed / No Elixirs!", {activeChar->getPosition().x - 20.f, activeChar->getPosition().y - 80.f}, sf::Color::Yellow);
                        }
                    } 
                    else if (keyPressed->code == sf::Keyboard::Key::L) {
                        state = GameState::HISTORY_POPUP;
                    } 
                    else if (keyPressed->code == sf::Keyboard::Key::F) {
                        winnerName = targetChar->getName();
                        logAction(activeChar->getName() + " fled the battle arena!");
                        state = GameState::GAME_OVER;
                    }
                }
            } 
            else if (state == GameState::HISTORY_POPUP) {
                // Support Escape/Return to close history popup
                if (keyPressed->code == sf::Keyboard::Key::Escape || keyPressed->code == sf::Keyboard::Key::Enter) {
                    state = GameState::BATTLE;
                }
            }
        }
    }
}

void Game::update(float deltaTime) {
    if (state == GameState::BATTLE || state == GameState::HISTORY_POPUP) {
        if (player1) player1->update(deltaTime);
        if (player2) player2->update(deltaTime);

        // Update floating text particles
        for (auto it = floatingTexts.begin(); it != floatingTexts.end();) {
            it->update(deltaTime);
            if (it->isExpired()) {
                it = floatingTexts.erase(it);
            } else {
                ++it;
            }
        }

        // Handle AI turn delay timer
        if (vsAI && isWaitingForAI) {
            aiTimer -= deltaTime;
            if (aiTimer <= 0.0f) {
                isWaitingForAI = false;
                executeAITurn();
            }
        }
    }
}

void Game::render() {
    sf::Vector2u windowSize = window.getSize();
    float width = static_cast<float>(windowSize.x);
    float height = static_cast<float>(windowSize.y);

    window.clear(sf::Color(10, 8, 16)); 
    window.draw(bgGradient);

    if (state == GameState::MAIN_MENU) {
        // Title Text (Drop Shadow)
        sf::Text shadowText(font);
        shadowText.setString("LEGENDARY BATTLE ARENA");
        shadowText.setCharacterSize(64);
        shadowText.setFillColor(sf::Color(10, 10, 20));
        shadowText.setStyle(sf::Text::Bold);
        sf::FloatRect shadowBounds = shadowText.getLocalBounds();
        shadowText.setPosition({width / 2.f - shadowBounds.size.x / 2.f + 3.f, height * 0.15f + 3.f});
        window.draw(shadowText);

        sf::Text titleText(font);
        titleText.setString("LEGENDARY BATTLE ARENA");
        titleText.setCharacterSize(64);
        titleText.setFillColor(sf::Color(230, 185, 30)); // Bright Gold
        titleText.setStyle(sf::Text::Bold);
        sf::FloatRect titleBounds = titleText.getLocalBounds();
        titleText.setPosition({width / 2.f - titleBounds.size.x / 2.f, height * 0.15f});
        window.draw(titleText);

        // Subtitle
        sf::Text subText(font);
        subText.setString("A custom C++ / SFML Turn-Based Battle Engine");
        subText.setCharacterSize(30);
        subText.setFillColor(sf::Color(150, 160, 190));
        sf::FloatRect subBounds = subText.getLocalBounds();
        subText.setPosition({width / 2.f - subBounds.size.x / 2.f, height * 0.23f});
        window.draw(subText);

        // Draw Menu Buttons
        btnOnePlayer.draw(window);
        btnTwoPlayer.draw(window);
        btnExitMenu.draw(window);
    } 
    else if (state == GameState::BATTLE || state == GameState::HISTORY_POPUP) {
        // Draw decorative arena background division line
        sf::RectangleShape divider(sf::Vector2f(2.f, height * 0.42f));
        divider.setPosition({width / 2.f, height * 0.08f});
        divider.setFillColor(sf::Color(74, 85, 104, 100)); // faint grid center line
        window.draw(divider);

        // Draw combatants
        if (player1) player1->draw(window, font, isPlayer1Turn);
        if (player2) player2->draw(window, font, !isPlayer1Turn);

        // Draw floating text particles
        for (const auto& fText : floatingTexts) {
            fText.draw(window);
        }

        // Draw Control Panel Frame
        window.draw(panelShape);

        // Action / Turn Info Labels
        sf::Text turnText(font);
        std::string turnStr;
        if (isPlayer1Turn) {
            turnStr = player1->getName() + "'s Turn (Active)";
            turnText.setFillColor(sf::Color(0, 255, 255)); // Aqua
        } else {
            turnStr = player2->getName() + "'s Turn (Active)";
            turnText.setFillColor(vsAI ? sf::Color(155, 89, 182) : sf::Color(255, 215, 0)); // AI purple / P2 gold
        }
        turnText.setString(turnStr);
        turnText.setCharacterSize(28);
        turnText.setStyle(sf::Text::Bold);
        
        sf::Vector2f panelPos = panelShape.getPosition();
        sf::Vector2f panelSize = panelShape.getSize();
        
        turnText.setPosition({panelPos.x + 25.f, panelPos.y + panelSize.y - 75.f});
        window.draw(turnText);

        sf::Text logText(font);
        logText.setString("Latest Log: " + battleStatusText);
        logText.setCharacterSize(26);
        logText.setFillColor(sf::Color(200, 214, 229));
        logText.setPosition({panelPos.x + 25.f, panelPos.y + panelSize.y - 40.f});
        window.draw(logText);

        // Draw control panel buttons (only draw highlighted if user is allowed to interact)
        bool isHumanTurn = isPlayer1Turn || (!vsAI && !isPlayer1Turn);
        if (isHumanTurn && !isWaitingForAI) {
            btnAttack.draw(window);
            btnUseHP.draw(window);
            btnUseStr.draw(window);
            btnHistory.draw(window);
            btnFlee.draw(window);
        } else {
            // Draw dimmed / grayed out buttons to show turn is locked during AI calculation
            sf::RectangleShape overlay(panelShape.getSize());
            overlay.setPosition(panelShape.getPosition());
            overlay.setFillColor(sf::Color(0, 0, 0, 80)); // subtle dark tint
            
            btnAttack.draw(window);
            btnUseHP.draw(window);
            btnUseStr.draw(window);
            btnHistory.draw(window);
            btnFlee.draw(window);
            window.draw(overlay);

            sf::Text aiWaitMsg(font);
            aiWaitMsg.setString("AI is plotting...");
            aiWaitMsg.setCharacterSize(36);
            aiWaitMsg.setFillColor(sf::Color(255, 200, 0));
            aiWaitMsg.setStyle(sf::Text::Bold);
            sf::FloatRect waitBounds = aiWaitMsg.getLocalBounds();
            aiWaitMsg.setPosition({panelPos.x + (panelSize.x - waitBounds.size.x) / 2.f, panelPos.y + (panelSize.y - waitBounds.size.y) / 2.f});
            window.draw(aiWaitMsg);
        }

        // Draw History Modal Overlay if open
        if (state == GameState::HISTORY_POPUP) {
            // Translucent screen backdrop
            sf::RectangleShape modalBg(sf::Vector2f(width, height));
            modalBg.setFillColor(sf::Color(0, 0, 0, 180));
            window.draw(modalBg);

            // Modal box dimensions (recalculated dynamically)
            float modalW = std::clamp(width * 0.65f, 450.f, 750.f);
            float modalH = std::clamp(height * 0.70f, 320.f, 550.f);
            float modalX = (width - modalW) / 2.f;
            float modalY = (height - modalH) / 2.f;

            sf::RectangleShape modalBox(sf::Vector2f(modalW, modalH));
            modalBox.setPosition({modalX, modalY});
            modalBox.setFillColor(sf::Color(20, 24, 39, 240));
            modalBox.setOutlineThickness(2.f);
            modalBox.setOutlineColor(sf::Color(142, 68, 173));
            window.draw(modalBox);

            // Modal Header
            sf::Text headerText(font);
            headerText.setString("BATTLE LOGS (LIFO STACK)");
            headerText.setCharacterSize(38);
            headerText.setFillColor(sf::Color(142, 68, 173));
            headerText.setStyle(sf::Text::Bold);
            sf::FloatRect headerBounds = headerText.getLocalBounds();
            headerText.setPosition({width / 2.f - headerBounds.size.x / 2.f, modalY + 25.f});
            window.draw(headerText);

            // Traverse Action History Custom Stack and render items
            const StackNode* current = actionHistory.getTopNode();
            float textY = modalY + 75.f;
            int logsCount = 0;
            int maxLogs = static_cast<int>((modalH - 150.f) / 42.f);
            if (maxLogs < 1) maxLogs = 1;
            
            if (!current) {
                sf::Text emptyText(font);
                emptyText.setString("No combat logs recorded yet.");
                emptyText.setCharacterSize(28);
                emptyText.setFillColor(sf::Color(120, 120, 120));
                sf::FloatRect emptyBounds = emptyText.getLocalBounds();
                emptyText.setPosition({width / 2.f - emptyBounds.size.x / 2.f, modalY + modalH / 2.f - 10.f});
                window.draw(emptyText);
            } else {
                while (current && logsCount < maxLogs) {
                    sf::Text logItem(font);
                    logItem.setString("- " + current->text);
                    logItem.setCharacterSize(26);
                    
                    if (current->text.find("healed") != std::string::npos) {
                        logItem.setFillColor(sf::Color(46, 204, 113)); // Green healing text
                    } else if (current->text.find("DMG") != std::string::npos || current->text.find("attacked") != std::string::npos) {
                        logItem.setFillColor(sf::Color(231, 76, 60)); // Red damage text
                    } else if (current->text.find("Elixir") != std::string::npos || current->text.find("buff") != std::string::npos) {
                        logItem.setFillColor(sf::Color(241, 196, 15)); // Gold elixir text
                    } else {
                        logItem.setFillColor(sf::Color(200, 200, 200)); // Default gray
                    }

                    logItem.setPosition({modalX + 35.f, textY});
                    window.draw(logItem);
                    textY += 42.f;
                    current = current->next;
                    logsCount++;
                }
            }

            btnCloseHistory.draw(window);
        }
    } 
    else if (state == GameState::GAME_OVER) {
        // Semi-transparent backdrop overlay
        sf::RectangleShape overlay(sf::Vector2f(width, height));
        overlay.setFillColor(sf::Color(10, 10, 20, 220));
        window.draw(overlay);

        // Victory/Defeat Announcement
        sf::Text gameOverTitle(font);
        if (vsAI) {
            if (winnerName == "Player 1") {
                gameOverTitle.setString("VICTORY!");
                gameOverTitle.setFillColor(sf::Color(39, 174, 96));
            } else {
                gameOverTitle.setString("DEFEAT!");
                gameOverTitle.setFillColor(sf::Color(192, 57, 43));
            }
        } else {
            gameOverTitle.setString("BATTLE FINISHED!");
            gameOverTitle.setFillColor(sf::Color(241, 196, 15));
        }
        gameOverTitle.setCharacterSize(72);
        gameOverTitle.setStyle(sf::Text::Bold);
        sf::FloatRect titleBounds = gameOverTitle.getLocalBounds();
        gameOverTitle.setPosition({width / 2.f - titleBounds.size.x / 2.f, height * 0.15f});
        window.draw(gameOverTitle);

        sf::Text winnerText(font);
        winnerText.setString(winnerName + " reigns supreme!");
        winnerText.setCharacterSize(38);
        winnerText.setFillColor(sf::Color::White);
        sf::FloatRect winnerBounds = winnerText.getLocalBounds();
        winnerText.setPosition({width / 2.f - winnerBounds.size.x / 2.f, height * 0.26f});
        window.draw(winnerText);

        // Stats Display (Reading from top log)
        sf::Text statText(font);
        statText.setString("Final action: " + battleStatusText);
        statText.setCharacterSize(26);
        statText.setFillColor(sf::Color(180, 180, 180));
        sf::FloatRect statBounds = statText.getLocalBounds();
        statText.setPosition({width / 2.f - statBounds.size.x / 2.f, height * 0.34f});
        window.draw(statText);

        // Draw buttons
        btnPlayAgain.draw(window);
        btnBackToMenu.draw(window);
        btnGameOverExit.draw(window);
    }

    window.display();
}
