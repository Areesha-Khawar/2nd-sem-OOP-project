#include "Game.h"
#include <iostream>

// ================= CLUE =================

Clue::Clue()
{
    shape.setSize(sf::Vector2f(40, 40)); // ensure size exists
    shape.setFillColor(sf::Color::Red);

    showText = false;

    
    textBox.setCharacterSize(18);
    textBox.setFillColor(sf::Color::White);
    textBox.setPosition(50, 500); // move lower so it's visible
}

void Clue::setFont(sf::Font& font) {
    textBox.setFont(font);
}
void Clue::setPosition(float x, float y) {
    shape.setPosition(x, y);
}
void Clue::setSize(float w, float h) {
    shape.setSize(sf::Vector2f(w, h));
}
void Clue::setDescription(const std::string& desc) {
    description = desc;
    textBox.setString(desc);
}
void Clue::handleClick(sf::Vector2f mousePos) {
    if (shape.getGlobalBounds().contains(mousePos)) {
        std::cout << "Clue clicked!\n"; // DEBUG
        showText = !showText; // don't toggle for now (more reliable)
    }
}
void Clue::draw(sf::RenderWindow& window) {
    window.draw(shape);

    if (showText) {
        sf::RectangleShape bg;
        bg.setSize(sf::Vector2f(700, 80));
        bg.setPosition(50, 480);
        bg.setFillColor(sf::Color(0, 0, 0, 200));

        window.draw(bg);
        window.draw(textBox);
    }
}
void Clue::setShowDesc()
{
    this->showText = false;
}



// ================= ROOM =================

Room::Room() {}

bool Room::loadBackground(const std::string& path) { 
    if (!backgroundTexture.loadFromFile(path)) {
        std::cout << "Failed to load background\n";
        return false;
    }
    background.setTexture(backgroundTexture);
    return true;
}
void Room::addClue(const Clue& clue) {
    clues.push_back(clue);
}
void Room::handleClick(sf::Vector2f mousePos) {
    for (auto& clue : clues) {
        clue.handleClick(mousePos);
    }
}
void Room::draw(sf::RenderWindow& window) {
    window.draw(background);

    for (auto& clue : clues) {
        clue.draw(window);
    }
}



// ================= Suspect =================
Suspect::Suspect() {
    isKiller = false;
    showText = false;

    textBox.setCharacterSize(18);
    textBox.setFillColor(sf::Color::White);
    textBox.setPosition(50, 450);
}
void Suspect::setFont(sf::Font& font) {
    textBox.setFont(font);
}
void Suspect::setName(const std::string& n) {
    name = n;
}
void Suspect::setDescription(const std::string& desc) {
    description = desc;
    textBox.setString(name + ": " + desc);
}
void Suspect::setPosition(float x, float y) {
    character.setPosition(x, y);
}
void Suspect::setSize(float w, float h) {
    character.setScale(sf::Vector2f(w, h));
    
}
void Suspect::setKiller(bool val) {
    isKiller = val;
}
bool Suspect::getIsKiller() const {
    return isKiller;
}
void Suspect::handleClick(sf::Vector2f mousePos) 
{
    if (character.getGlobalBounds().contains(mousePos)) 
    {
        std::cout << name << " clicked!\n";
        showText = !showText;
    }
}
void Suspect:: stopShowText()
{
    this->showText = false;
}
void Suspect::draw(sf::RenderWindow& window) {
    window.draw(character);

    if (showText) {
        sf::RectangleShape bg;
        bg.setSize(sf::Vector2f(700, 100));
        bg.setPosition(50, 430);
        bg.setFillColor(sf::Color(0, 0, 0, 200));

        window.draw(bg);
        window.draw(textBox);
    }
}
bool Suspect::loadCharacter(const std::string& path)
{
    if (!characterTexture.loadFromFile(path)) {
        std::cout << "Failed to load background\n";
        return false;
    }
    character.setTexture(characterTexture);
    return true;
}


// ================= GAME =================
//constructor
Game::Game() : window(sf::VideoMode(1000, 800), "Detective Game") 
{
    font.loadFromFile("Font/PixellettersFull.ttf");

    menuButtons = new sf::RectangleShape* [3];
    for (int i = 0; i < 3; i++)
    {
        menuButtons[i] = new sf::RectangleShape[3];
    }
    isPuzzleActive = false;
    currentRoom = 0;

    menu[0] = true;
    for (int i = 1; i < 4; i++)
        menu[i] = false;


    initWorld();

    initMainMenu();

    initRooms();
    initSuspects();
    initBackButton();
}
Game::~Game()
{
    for (int i = 0; i < 3; i++)
    {
        delete[] menuButtons[i];
    }
    delete[] menuButtons;
}

//  initialization

void Game::initMainMenu()
{
    for (int i = 0; i < 3; i++) 
    {
        menuButtons[0][i].setSize(sf::Vector2f(200, 60));
        menuButtons[0][i].setPosition(100, 150 + i * 100);
        menuButtons[0][i].setFillColor(sf::Color::Black);

        buttonTexts[0][i].setFont(font);
        buttonTexts[0][i].setCharacterSize(20);
        buttonTexts[0][i].setFillColor(sf::Color::White);
        buttonTexts[0][i].setPosition(120, 165 + i * 100);
        
    }
    buttonTexts[0][0].setString("Inquire Suspects");
    buttonTexts[0][1].setString("Investigate Rooms");
    buttonTexts[0][2].setString("Accuse Killer");

    for (int i = 0; i < 3; i++)
    {
        menuButtons[1][i].setSize(sf::Vector2f(200, 60));
        menuButtons[1][i].setPosition(100, 150 + i * 100);
        menuButtons[1][i].setFillColor(sf::Color::Black);
                    
        buttonTexts[1][i].setFont(font);
        buttonTexts[1][i].setCharacterSize(20);
        buttonTexts[1][i].setFillColor(sf::Color::White);
        buttonTexts[1][i].setPosition(120, 165 + i * 100);
                    
        buttonTexts[1][i].setString("Suspect " + std::to_string(i + 1));

    }
    for (int i = 0; i < 3; i++)
    {
        menuButtons[2][i].setSize(sf::Vector2f(200, 60));
        menuButtons[2][i].setPosition(100, 150 + i * 100);
        menuButtons[2][i].setFillColor(sf::Color::Black);
                    
        buttonTexts[2][i].setFont(font);
        buttonTexts[2][i].setCharacterSize(20);
        buttonTexts[2][i].setFillColor(sf::Color::White);
        buttonTexts[2][i].setPosition(120, 165 + i * 100);
                    
        buttonTexts[2][i].setString("Room " + std::to_string(i + 1));

    }
}
void Game::initBackButton()
{
    backButton.setSize(sf::Vector2f(120, 50));
    backButton.setPosition(20, 20);
    backButton.setFillColor(sf::Color::Black);

    backText.setFont(font);
    backText.setCharacterSize(30);
    backText.setFillColor(sf::Color::White);
    backText.setString("<- Back");
    backText.setPosition(40, 30);
    
}
void Game::initWorld()
{
    if (!backgroundTexture.loadFromFile("Textures/mansion.png")) {
        std::cout << "Failed to load world background\n";
    }
    background.setTexture(backgroundTexture);
}
void Game::initRooms() {
    // Load backgrounds
    rooms[0][0].loadBackground("Textures/kitchen.png");
    rooms[0][1].loadBackground("Textures/living.png");
    rooms[0][2].loadBackground("Textures/study.png");

    rooms[1][0].loadBackground("Textures/room1.png");
    rooms[1][1].loadBackground("Textures/room2.png");
    rooms[1][2].loadBackground("Textures/room3.png");

    // Create sample clues
    Clue clue1;
    clue1.setFont(font);
    clue1.setPosition(300, 300);
    clue1.setSize(40, 40);
    clue1.setDescription("A bloody knife...");

    Clue clue2;
    clue2.setFont(font);
    clue2.setPosition(700, 500);
    clue2.setSize(40, 40);
    clue2.setDescription("A torn letter.");

    rooms[1][0].addClue(clue1);
    rooms[1][0].addClue(clue2);
 
    rooms[1][1].addClue(clue2);
    rooms[1][2].addClue(clue1);
}
void Game::initSuspects() {
    // Setup suspects
    suspects[0].loadCharacter("Textures/charlie.png");
    suspects[1].loadCharacter("Textures/bob.png");
    suspects[2].loadCharacter("Textures/alice.png");


    suspects[0].setFont(font);
    suspects[0].setName("Charlie");
    suspects[0].setDescription("I was in the kitchen all night.");
    suspects[0].setPosition(100, 100);
    suspects[0].setSize(0.9, 0.9);

    suspects[1].setFont(font);
    suspects[1].setName("bob");
    suspects[1].setDescription("I heard a scream but saw nothing.");
    suspects[1].setPosition(100, 100);
    suspects[1].setSize(0.9, 0.9);

    suspects[2].setFont(font);
    suspects[2].setName("Alice");
    suspects[2].setDescription("I was outside the house.");
    suspects[2].setPosition(700, 100);
    suspects[2].setSize(0.9, 0.9);

    // RANDOM KILLER
    int killerIndex = rand() % 3;
    suspects[killerIndex].setKiller(true);

    std::cout << "Killer is: " << killerIndex << "\n"; // DEBUG
}


// working logic

void Game::run() 
{
    while (window.isOpen()) 
    {
        handleEvents();
        update();
        render();
    }
}
void Game::handleEvents() 
{
    sf::Event event;
    sf::Vector2f mousePos = window.mapPixelToCoords(
        sf::Mouse::getPosition(window));

    while (window.pollEvent(event)) 
    {
        
        if (event.type == sf::Event::Closed)
            window.close();
        if (isPuzzleActive)
        {
            puzzle.handleInput(event, mousePos);
            if (!puzzle.active())
                isPuzzleActive = false;
            return; // stop other game input
        }

        if (event.type == sf::Event::MouseButtonPressed) 
        {
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

            if (menu[0]) /////////done
            {
                handleMainMenuClick(mousePos);
            }
            else if (backButton.getGlobalBounds().contains(mousePos))
            {
                std::cout << "Back Button clicked" << std::endl;

                if (menu[1] || menu[2]) 
                {
                    menu[0] = true;
                    menu[currentVenue + 1] = false;
                }

                else if (currentVenue == 0)
                {
                    menu[1] = true;
                }

                else if (currentVenue == 1)
                {
                    menu[2] = true;
                }
                
                for (int i = 0; i < 3; i++)
                    suspects[i].stopShowText();
            }
            else if (menu[1] || menu[2])
            {
                handleMenuClick(mousePos);
            }
            else 
            {
                rooms[currentVenue][currentRoom].handleClick(mousePos);
                if (currentVenue == 1 && currentRoom == 0)
                {
                    if (mousePos.x >= 120 && mousePos.x <= 260 && mousePos.y >= 60 && mousePos.y <= 200)
                    {
                        isPuzzleActive = true;
                        puzzle.activate();
                    }
                }
                for (int i = 0; i < 3; i++) {
                    suspects[i].handleClick(mousePos);
                }
            }
            sf::Vector2i pixelPos = sf::Mouse::getPosition(window);
            sf::Vector2f mousepos = window.mapPixelToCoords(pixelPos);
            if (Event::MouseButtonPressed)
                std::cout << mousepos.x << "  " << mousepos.y << endl;
        }
    }
}
void Game::handleMainMenuClick(sf::Vector2f mousePos) 
{
    for (int i = 0; i < 3; i++) 
    {
        if (menuButtons[0][i].getGlobalBounds().contains(mousePos)) 
        {
            currentVenue = i;
            menu[0] = false;
            menu[i + 1] = true;
        }
    }
}
void Game::handleMenuClick(sf::Vector2f mousePos) 
{
    for (int i = 0; i < 3; i++) 
    {
        if (menuButtons[currentVenue+1][i].getGlobalBounds().contains(mousePos)) 
        {
            currentRoom = i;
            menu[currentVenue+1] = false;
        }
    }
}
void Game::update()
{
    if (isPuzzleActive)
    {
        puzzle.update();
    }
}
void Game::render() 
{
    if (isPuzzleActive)
    {
        window.clear();
        rooms[1][currentRoom].draw(window);
        puzzle.render(window);
        window.display();
        return;
    }
    window.clear();
    
    if (menu[0])
    {
        window.draw(background);

        for (int i = 0; i < 3; i++) 
        {
            window.draw(menuButtons[0][i]);
            window.draw(buttonTexts[0][i]);
        }
    }
    else if (menu[1])
    {
        window.draw(background);

        for (int i = 0; i < 3; i++) 
        {
            window.draw(menuButtons[1][i]);
            window.draw(buttonTexts[1][i]);
        }
        window.draw(backButton);
        window.draw(backText);
    }
    else if (menu[2])
    {
        window.draw(background);

        for (int i = 0; i < 3; i++) 
        {
            window.draw(menuButtons[2][i]);
            window.draw(buttonTexts[2][i]);
        }
        window.draw(backButton);
        window.draw(backText);
    }
    else if(currentVenue==0)
    {
        rooms[0][currentRoom].draw(window);
        suspects[currentRoom].draw(window);
        window.draw(backButton);
        window.draw(backText);
    }  
    else if (currentVenue == 1)
    {
        rooms[1][currentRoom].draw(window);
        window.draw(backButton);
        window.draw(backText);
    }

    window.display();
}