// Include necessary libraries and headers.
#include "../include/Game.hpp"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>

#include "../include/Animation.hpp"
#include "../include/Button.hpp"
#include "../include/Colision.hpp"
#include "../include/Entity.hpp"
#include "../include/Gamestate.hpp"
#include "../include/Generation.hpp"
#include "../include/LavaWall.hpp"
#include "../include/Menu.hpp"
#include "../include/Obstacle.hpp"
#include "../include/Physics.hpp"
#include "../include/Player.hpp"

// Constructor for the Game class.
Game::Game(int x_dimension, int y_dimension, const std::string title)
    : x_dimension(x_dimension), y_dimension(y_dimension), title(title) {
  // Create a game window with the specified dimensions and title.
  Window =
      new sf::RenderWindow(sf::VideoMode(x_dimension, y_dimension), title);
  Window->setFramerateLimit(60);
}

int Game::get_x_dimension() const { return x_dimension; }

int Game::get_y_dimension() const { return y_dimension; }

std::string Game::get_title() const { return title; }

// Run the game loop.
void Game::run() {
  // Create instances of various game components.
  Generation Gen;
  Physics phy(1500.0f);
  Collision col;
  Gamestate score;
  auto startTime = std::chrono::high_resolution_clock::now();
  bool inMenu = true;
  bool game = false;

  // Create game objects and perform initial setup.
  LavaWall w1(-960.0f, 0.0f, sf::Vector2f(20.0f, 20.0f),
              sf::Vector2f(180.0f, 0.0f));
  Player pl1(200.0f, 380.0f, sf::Vector2f(0.8f, 0.8f));
  sf::View view(sf::FloatRect(0, 0, Window->getSize().x, Window->getSize().y));
  sf::Vector2f originalCenter = view.getCenter();
  std::vector<Object*> blocks;
  Menu menu(Window);

  // Preload static screen and HUD assets once.
  sf::Texture howToPlayTex;
  if (!howToPlayTex.loadFromFile("./resources/howToBackground.png")) {
    std::cerr << "Error loading HOWTO texture" << std::endl;
  }
  sf::Sprite howToPlay(howToPlayTex);
  howToPlay.setPosition(sf::Vector2f(0.0f, 0.0f));

  sf::Texture bgTex;
  if (!bgTex.loadFromFile("./resources/background.png")) {
    std::cerr << "Error loading gameplay background texture" << std::endl;
  } else {
    bgTex.setRepeated(true);
  }
  sf::Sprite bgSprite(bgTex);
  bgSprite.setColor(sf::Color(150, 150, 150));

  sf::Font hudFont;
  if (!hudFont.loadFromFile("./resources/yoster.ttf")) {
    std::cerr << "Error loading HUD font yoster" << std::endl;
  }
  sf::Text scoreHud;
  scoreHud.setFont(hudFont);
  scoreHud.setCharacterSize(24);
  scoreHud.setFillColor(sf::Color::White);
  scoreHud.setOutlineColor(sf::Color::Black);
  scoreHud.setOutlineThickness(2.0f);
  scoreHud.setPosition(sf::Vector2f(20.0f, 16.0f));

  Button backButton;
  backButton.setName("Back");
  backButton.setFont();
  backButton.setSize(26);
  backButton.setFillColor(sf::Color::White);
  backButton.setPosition(sf::Vector2f(30.0f, 20.0f));

  sf::Clock frameClock;

  auto startNewRun = [&]() {
    Gen.clearTerrain(blocks);
    Gen.reset();
    blocks.assign(30, nullptr);
    Gen.makeTerrain(blocks, sf::Vector2f(0.0f, 0.0f));
    pl1.reset(200.0f, 380.0f);
    w1.set_position(-960.0f, 0.0f);
    col.set_not_deadly_collision();
    view.setCenter(originalCenter);
    Window->setView(view);
    startTime = std::chrono::high_resolution_clock::now();
    frameClock.restart();
  };

  while (Window->isOpen()) {
    float dt = std::min(frameClock.restart().asSeconds(), 0.05f);

    sf::Event event;
    while (Window->pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        Window->close();
      } else if (game) {
        pl1.handleEvent(event);
      } else if (inMenu && menu.getMenuState() == MenuState::HOW_TO_PLAY) {
        if (event.type == sf::Event::KeyPressed) {
          if (event.key.code == sf::Keyboard::BackSpace) {
            menu.setMenuState(PLAY);
          } else if (event.key.code == sf::Keyboard::Escape) {
            menu.setMenuState(QUIT);
            Window->close();
          } else if (event.key.code == sf::Keyboard::M) {
            menu.openMenu();
          }
        } else if (event.type == sf::Event::MouseButtonPressed &&
                   event.mouseButton.button == sf::Mouse::Left) {
          if (backButton.mouseIsOver(*Window)) {
            menu.openMenu();
          }
        }
      }
    }

    if (!Window->isOpen()) {
      break;
    }

    if (inMenu) {
      if (menu.isRunning()) {
        menu.run();
      }

      if (!Window->isOpen()) {
        break;
      }

      if (menu.getMenuState() == MenuState::PLAY) {
        inMenu = false;
        game = true;
        startNewRun();
      } else if (menu.getMenuState() == MenuState::HOW_TO_PLAY) {
        Window->clear();
        Window->setView(Window->getDefaultView());
        Window->draw(howToPlay);
        if (backButton.mouseIsOver(*Window)) {
          backButton.setFillColor(sf::Color::Cyan);
        } else {
          backButton.setFillColor(sf::Color::White);
        }
        Window->draw(backButton.getButton());
        Window->display();
      } else if (menu.getMenuState() == MenuState::QUIT) {
        Window->close();
      }
    }

    if (game) {
      pl1.updateMovement(dt);
      phy.addGravity(pl1, dt);
      col.resolve_movement(blocks, pl1, dt);
      w1.wallMovement(dt);

      // Update dynamic objects (e.g., falling rocks) outside render().
      for (Object*& p : blocks) {
        if (p != nullptr) {
          p->update(dt, pl1.get_x_cord());
        }
      }

      // Smoothly advance and follow the player with the camera.
      sf::Vector2f cameraPosition = view.getCenter();
      cameraPosition.x = std::max(cameraPosition.x + 160.0f * dt,
                                  pl1.get_x_cord() + 180.0f);
      view.setCenter(cameraPosition);

      // Keep the chasing LavaWall within view on the left edge.
      float wallRight = w1.get_x_cord() + w1.getHitBox().width;
      float minWallRight = view.getCenter().x - 600.0f;
      if (wallRight < minWallRight) {
        w1.set_position(minWallRight - w1.getHitBox().width, 0.0f);
      }

      Gen.optimize(blocks, view.getCenter());
      Gen.makeInfinite(blocks, view.getCenter());

      Window->clear();
      Window->setView(view);

      // Tile gameplay background seamlessly across the visible view.
      sf::Vector2f viewTopLeft(
          view.getCenter().x - view.getSize().x * 0.5f,
          view.getCenter().y - view.getSize().y * 0.5f);
      bgSprite.setTextureRect(sf::IntRect(
          static_cast<int>(viewTopLeft.x), static_cast<int>(viewTopLeft.y),
          static_cast<int>(view.getSize().x),
          static_cast<int>(view.getSize().y)));
      bgSprite.setPosition(viewTopLeft);
      Window->draw(bgSprite);

      // Render the game objects.
      for (Object*& p : blocks) {
        if (p != nullptr) {
          p->render(Window);
        }
      }

      pl1.render(Window);
      w1.render(Window);

      // Render live score HUD in screen coordinates.
      auto now = std::chrono::high_resolution_clock::now();
      std::chrono::duration<double> runElapsed = now - startTime;
      int liveScore = static_cast<int>(runElapsed.count() * 10.0);
      scoreHud.setString("Score: " + std::to_string(liveScore));
      Window->setView(Window->getDefaultView());
      Window->draw(scoreHud);
      Window->setView(view);

      Window->display();

      bool wallHit = col.detect_wall_collision(w1, pl1);
      if (col.get_deadlyCollision() || wallHit ||
          pl1.detectOffStage(view.getCenter())) {
        col.set_not_deadly_collision();

        game = false;
        inMenu = true;
        view.setCenter(originalCenter);
        Window->setView(view);

        auto endTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsedSeconds = endTime - startTime;
        score.calculateScore(elapsedSeconds.count());
        menu.setCurrentScore(score.getCurrentScore());
        menu.setHighestScore(score.getHighScore());
        menu.setIsGameOver();
      }
    }
  }

  Gen.clearTerrain(blocks);
}

// Destructor for the Game class.
Game::~Game() { delete Window; }
