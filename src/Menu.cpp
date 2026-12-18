#include "../include/Menu.hpp"

#include <SFML/Graphics.hpp>
#include <iostream>

#include "../include/Button.hpp"

Menu::Menu(sf::RenderWindow* window)
    : currentScore(0), highestCore(0), menu_window(window) {
  if (!font.loadFromFile("./resources/yoster.ttf")) {
    std::cerr << "Error loading font yoster" << std::endl;
  }

  if (!menuTexture.loadFromFile("./resources/mainMenuBackground.png")) {
    std::cerr << "Error loading menu background" << std::endl;
  } else {
    menuBackground.setTexture(menuTexture);
  }

  buttons.push_back(new Button());
  buttons.push_back(new Button());
  buttons.push_back(new Button());

  sf::Vector2f viewCenter = menu_window->getView().getCenter();

  // make button for play
  buttons[0]->setName("Play");
  buttons[0]->setFillColor(sf::Color::White);
  buttons[0]->setFont();
  buttons[0]->setSize(30);
  buttons[0]->setPosition(sf::Vector2f(viewCenter.x / 4, viewCenter.y + 50));

  // make button for options
  buttons[1]->setName("How To Play");
  buttons[1]->setFillColor(sf::Color::White);
  buttons[1]->setFont();
  buttons[1]->setSize(30);
  buttons[1]->setPosition(sf::Vector2f(viewCenter.x / 4, viewCenter.y + 150));

  // make button to quit
  buttons[2]->setName("Quit");
  buttons[2]->setFillColor(sf::Color::White);
  buttons[2]->setFont();
  buttons[2]->setSize(30);
  buttons[2]->setPosition(sf::Vector2f(viewCenter.x / 4, viewCenter.y + 250));

  // Initialize non-interactive Game Over display labels
  diedText.setFont(font);
  diedText.setString("You Died!!!");
  diedText.setCharacterSize(70);
  diedText.setFillColor(sf::Color::Red);
  diedText.setPosition(sf::Vector2f(500.0f, 250.0f));

  scoreText.setFont(font);
  scoreText.setString("Score: 0");
  scoreText.setCharacterSize(40);
  scoreText.setFillColor(sf::Color::Red);
  scoreText.setPosition(sf::Vector2f(500.0f, 350.0f));

  highScoreText.setFont(font);
  highScoreText.setString("Highest: 0");
  highScoreText.setCharacterSize(40);
  highScoreText.setFillColor(sf::Color::Red);
  highScoreText.setPosition(sf::Vector2f(500.0f, 425.0f));

  setMenuState(MAIN_MENU);
}

void Menu::handleEvents() {
  sf::Event event;
  while (menu_window->pollEvent(event)) {
    if (event.type == sf::Event::Closed) {
      menuState = QUIT;
      isMenu = false;
      menu_window->close();
      return;
    }

    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left) {
      for (size_t i = 0; i < buttons.size(); ++i) {
        if (buttons[i]->mouseIsOver(*menu_window)) {
          switch (i) {
            case 0:
              menuState = PLAY;
              isMenu = false;
              return;
            case 1:
              menuState = HOW_TO_PLAY;
              isMenu = false;
              return;
            case 2:
#ifdef __EMSCRIPTEN__
              isGameOver = false;
              isMenu = true;
              menuState = MAIN_MENU;
#else
              menuState = QUIT;
              isMenu = false;
              menu_window->close();
#endif
              return;
            default:
              break;
          }
        }
      }
    }
  }
}

void Menu::step() {
  handleEvents();
  if (!menu_window->isOpen() || !isMenu) {
    return;
  }

  menu_window->clear();
  menu_window->setView(menu_window->getDefaultView());
  menu_window->draw(menuBackground);

  for (Button* p : buttons) {
    if (p->mouseIsOver(*menu_window)) {
      p->setFillColor(sf::Color::Cyan);
    } else {
      p->setFillColor(sf::Color::White);
    }
    menu_window->draw(p->getButton());
  }

  if (isGameOver) {
    menu_window->draw(diedText);
    menu_window->draw(scoreText);
    menu_window->draw(highScoreText);
  }

  menu_window->display();
}

void Menu::run() {
  while (menu_window->isOpen() && isMenu) {
    step();
  }
}

void Menu::setIsGameOver() {
  isGameOver = true;
  isMenu = true;
  menuState = MAIN_MENU;
}

void Menu::openMenu() {
  isMenu = true;
  menuState = MAIN_MENU;
}

bool Menu::isRunning() const { return isMenu; }

void Menu::setMenuState(MenuState newState) { menuState = newState; }

MenuState Menu::getMenuState() { return menuState; }

Menu::~Menu() {
  for (Button* button : buttons) {
    delete button;
  }

  buttons.clear();
}

// handling scores
void Menu::setCurrentScore(int score) {
  currentScore = score;
  scoreText.setString("Score: " + std::to_string(currentScore));
}

void Menu::setHighestScore(int score) {
  highestCore = score;
  highScoreText.setString("Highest: " + std::to_string(highestCore));
}