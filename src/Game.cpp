// Include necessary libraries and headers.
#include "../include/Game.hpp"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <chrono>
#include <iostream>
#include <vector>

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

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

struct Game::LoopState {
  sf::RenderWindow* Window;
  Generation Gen;
  Physics phy;
  Collision col;
  Gamestate score;
  std::chrono::high_resolution_clock::time_point startTime;
  bool inMenu;
  bool game;

  LavaWall w1;
  Player pl1;
  sf::View view;
  sf::Vector2f originalCenter;
  std::vector<Object*> blocks;
  Menu menu;

  sf::Texture howToPlayTex;
  sf::Sprite howToPlay;
  sf::Texture bgTex;
  sf::Sprite bgSprite;
  sf::Font hudFont;
  sf::Text scoreHud;
  Button backButton;
  sf::Clock frameClock;

  explicit LoopState(sf::RenderWindow* window)
      : Window(window),
        phy(1500.0f),
        startTime(std::chrono::high_resolution_clock::now()),
        inMenu(true),
        game(false),
        w1(-960.0f, 0.0f, sf::Vector2f(20.0f, 20.0f),
           sf::Vector2f(180.0f, 0.0f)),
        pl1(200.0f, 380.0f, sf::Vector2f(0.8f, 0.8f)),
        view(sf::FloatRect(0, 0, Window->getSize().x, Window->getSize().y)),
        originalCenter(view.getCenter()),
        menu(Window) {
    if (!howToPlayTex.loadFromFile("./resources/howToBackground.png")) {
      std::cerr << "Error loading HOWTO texture" << std::endl;
    }
    howToPlay.setTexture(howToPlayTex);
    howToPlay.setPosition(sf::Vector2f(0.0f, 0.0f));

    if (!bgTex.loadFromFile("./resources/background.png")) {
      std::cerr << "Error loading gameplay background texture" << std::endl;
    } else {
      bgTex.setRepeated(true);
    }
    bgSprite.setTexture(bgTex);
    bgSprite.setColor(sf::Color(150, 150, 150));

    if (!hudFont.loadFromFile("./resources/yoster.ttf")) {
      std::cerr << "Error loading HUD font yoster" << std::endl;
    }
    scoreHud.setFont(hudFont);
    scoreHud.setCharacterSize(24);
    scoreHud.setFillColor(sf::Color::White);
    scoreHud.setOutlineColor(sf::Color::Black);
    scoreHud.setOutlineThickness(2.0f);
    scoreHud.setPosition(sf::Vector2f(20.0f, 16.0f));

    backButton.setName("Back");
    backButton.setFont();
    backButton.setSize(26);
    backButton.setFillColor(sf::Color::White);
    backButton.setPosition(sf::Vector2f(30.0f, 20.0f));
  }

  ~LoopState() { Gen.clearTerrain(blocks); }

  void startNewRun() {
    Gen.clearTerrain(blocks);
    Gen.reset();
    blocks.assign(30, nullptr);
    Gen.makeTerrain(blocks, sf::Vector2f(0.0f, 0.0f));
    pl1.reset(200.0f, 380.0f);
    pl1.resetAnimation();
    w1.set_position(-960.0f, 0.0f);
    col.set_not_deadly_collision();
    view.setCenter(originalCenter);
    Window->setView(view);
    startTime = std::chrono::high_resolution_clock::now();
    frameClock.restart();
  }

  void step() {
    if (!Window->isOpen()) {
      return;
    }

    float dt = std::min(frameClock.restart().asSeconds(), 0.05f);

    if (inMenu && menu.isRunning()) {
      menu.step();
      if (!Window->isOpen() || menu.isRunning()) {
        return;
      }
    } else {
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
#ifdef __EMSCRIPTEN__
              menu.openMenu();
#else
              menu.setMenuState(QUIT);
              Window->close();
#endif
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
    }

    if (!Window->isOpen()) {
      return;
    }

    if (inMenu) {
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
#ifndef __EMSCRIPTEN__
        Window->close();
#endif
      }
    }

    if (game) {
      auto now = std::chrono::high_resolution_clock::now();
      std::chrono::duration<double> runElapsed = now - startTime;
      int liveScore = static_cast<int>(runElapsed.count() * 10.0);
      float pace = std::min(1.75f, 1.0f + static_cast<float>(liveScore) * 0.0025f);
      float simDt = std::min(dt * pace, 0.06f);

      pl1.updateMovement(simDt);
      phy.addGravity(pl1, simDt);
      col.resolve_movement(blocks, pl1, simDt);
      pl1.updateAnimation(simDt);
      w1.wallMovement(simDt);

      // Update dynamic objects (e.g., falling rocks) outside render().
      for (Object*& p : blocks) {
        if (p != nullptr) {
          p->update(simDt, pl1.get_x_cord());
        }
      }

      // Smoothly advance and follow the player with the camera.
      sf::Vector2f cameraPosition = view.getCenter();
      cameraPosition.x = std::max(cameraPosition.x + 160.0f * simDt,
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

      // Render live score and pace HUD in screen coordinates.
      int paceTenths = static_cast<int>(pace * 10.0f + 0.5f);
      scoreHud.setString("Score: " + std::to_string(liveScore) + "  (" +
                         std::to_string(paceTenths / 10) + "." +
                         std::to_string(paceTenths % 10) + "x)");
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
};

void Game::emscriptenTick(void* arg) {
  static_cast<LoopState*>(arg)->step();
}

// Run the game loop.
void Game::run() {
#ifdef __EMSCRIPTEN__
  LoopState* state = new LoopState(Window);
  emscripten_set_main_loop_arg(emscriptenTick, state, 0, true);
#else
  LoopState state(Window);
  while (Window->isOpen()) {
    state.step();
  }
#endif
}

// Destructor for the Game class.
Game::~Game() { delete Window; }
