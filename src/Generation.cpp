#include "../include/Generation.hpp"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <random>

#include "../include/LavaPit.hpp"
#include "../include/Object.hpp"
#include "../include/Platform.hpp"
#include "../include/Rock.hpp"
#include "../include/RockPlatform.hpp"
#include "../include/Spikes.hpp"

Generation::Generation() : rng(std::random_device{}()) {
  probabilities = {0.4, 0.3, 0.2, 0.1};
}

void Generation::reset() {
  event = 0;
  event2 = 0;
  changed = true;
  add_y = 0.0f;
  platformCounter = 0;
  lavaCounter = 0;
  spikeCounter = 0;
  rockCounter = 0;
}

void Generation::clearTerrain(std::vector<Object*>& boxes) {
  for (Object*& p : boxes) {
    delete p;
    p = nullptr;
  }
  boxes.clear();
}

// method to make flat land at beggining
void Generation::makeTerrain(std::vector<Object*>& boxes,
                             sf::Vector2f /*center*/) {
  float add_x = 0.0f;

  for (Object*& p : boxes) {
    delete p;
    p = new Platform();
  }

  for (Object*& p : boxes) {
    p->set_position(100.0f + add_x, base_y_cord);
    p->set_size(sf::Vector2f(1.0f, 1.0f));
    add_x += 50.0f;
  }
}

// method to make generation infinite
void Generation::makeInfinite(std::vector<Object*>& boxes,
                              sf::Vector2f center) {
  if (boxes.empty()) {
    return;
  }

  // condition to limit the number of boxes rendered
  if (boxes.size() < 20 || boxes.back()->get_x_cord() - 900.0f <= center.x) {
    // Generate frequent, pronounced, yet climbable vertical height shifts.
    if (event >= 6) {
      bool canGoUp = (add_y > -240.0f);
      bool canGoDown = (add_y < 100.0f);
      bool goUp = true;
      if (canGoUp && canGoDown) {
        std::bernoulli_distribution coin(0.5);
        goUp = coin(rng);
      } else {
        goUp = canGoUp;
      }

      float delta = 0.0f;
      if (goUp) {
        // Max jump apex is ~128px; 70..115px up is bold yet always jumpable.
        std::uniform_real_distribution<float> upDist(-115.0f, -70.0f);
        delta = upDist(rng);
      } else {
        // Larger drops are always safe to land from.
        std::uniform_real_distribution<float> downDist(90.0f, 200.0f);
        delta = downDist(rng);
      }

      float newAddY = std::max(-280.0f, std::min(140.0f, add_y + delta));
      transition(boxes, newAddY, add_y);
      add_y = newAddY;
      event = 0;
    }

    size_t before = boxes.size();
    generateTerrain(boxes, 0, add_y);
    if (boxes.size() > before) {
      event++;
      event2++;
    }
  }
}

// method to transition between two y coordinates so that it is possible to
// complete
void Generation::transition(std::vector<Object*>& boxes, float randomValue_,
                            float add_y_) {
  if (boxes.empty()) {
    return;
  }
  float x = boxes.back()->get_x_cord();
  float add_x = 50.0f;

  // adding platforms and incrementing by 50.0f as sprite is 50.0f
  boxes.push_back(new Platform(x + add_x * 1, base_y_cord + add_y_,
                               sf::Vector2f(1.0f, 1.0f)));
  boxes.push_back(new Platform(x + add_x * 2, base_y_cord + add_y_,
                               sf::Vector2f(1.0f, 1.0f)));
  boxes.push_back(new Platform(x + add_x * 3, base_y_cord + add_y_,
                               sf::Vector2f(1.0f, 1.0f)));
  boxes.push_back(new Platform(x + add_x * 4, base_y_cord + add_y_,
                               sf::Vector2f(1.0f, 1.0f)));

  boxes.push_back(new Platform(x + add_x * 5, base_y_cord + randomValue_,
                               sf::Vector2f(1.0f, 1.0f)));
  boxes.push_back(new Platform(x + add_x * 6, base_y_cord + randomValue_,
                               sf::Vector2f(1.0f, 1.0f)));
  boxes.push_back(new Platform(x + add_x * 7, base_y_cord + randomValue_,
                               sf::Vector2f(1.0f, 1.0f)));
  boxes.push_back(new Platform(x + add_x * 8, base_y_cord + randomValue_,
                               sf::Vector2f(1.0f, 1.0f)));
}

void Generation::generateTerrain(std::vector<Object*>& boxes, int /*rand1*/,
                                 float add_y) {
  if (boxes.empty()) {
    return;
  }
  float add_x = 50.0f;

  applyRules(
      boxes);  // method that apply rules and checks if generation is possible
  float x = boxes.back()->get_x_cord();

  int rand = generate(probabilities);  // function returns 0,1,2,3
                                       // generate objects accordingly

  switch (rand) {
      // adding platforms randomly by use of the method
    case 0:

      if (platformCounter <= 1) {
        boxes.push_back(new Platform(x + add_x, base_y_cord + add_y,
                                     sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new Platform(x + add_x * 2, base_y_cord + add_y,
                                     sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new Platform(x + add_x * 3, base_y_cord + add_y,
                                     sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new Platform(x + add_x * 4, base_y_cord + add_y,
                                     sf::Vector2f(1.0f, 1.0f)));

        platformCounter++;
        lavaCounter = 0;
        spikeCounter = 0;
        rockCounter = 0;
      }

      break;

    case 1:

      if (lavaCounter <= 1 && !(boxes.back()->get_type() == "SPIKES")) {
        boxes.push_back(new LavaPit(x + add_x, base_y_cord + add_y,
                                    sf::Vector2f(1.0f, 1.0f)));

        boxes.push_back(new LavaPit(x + add_x * 2, base_y_cord + add_y,
                                    sf::Vector2f(1.0f, 1.0f)));

        platformCounter = 0;
        spikeCounter = 0;
        rockCounter = 0;
        lavaCounter++;
      }

      break;

    case 2:

      if (spikeCounter <= 1 && !(boxes.back()->get_type() == "LAVA")) {
        boxes.push_back(new Platform(x + add_x, base_y_cord + add_y,
                                     sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new Spikes(x + add_x, base_y_cord - 50 + add_y,
                                   sf::Vector2f(1.0f, 1.0f)));

        spikeCounter++;
        lavaCounter = 0;
        platformCounter = 0;
        rockCounter = 0;
      }

      break;

    case 3:
      if (rockCounter < 1) {
        boxes.push_back(new Platform(x + add_x, base_y_cord + add_y,
                                     sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new RockPlatform(x + add_x * 2, base_y_cord + add_y,
                                         sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new RockPlatform(x + add_x * 3, base_y_cord + add_y,
                                         sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new RockPlatform(x + add_x * 4, base_y_cord + add_y,
                                         sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new Rock(x + add_x * 3, -60.0f,
                                 sf::Vector2f(1.0f, 1.0f)));
        boxes.push_back(new Platform(x + add_x * 5, base_y_cord + add_y,
                                     sf::Vector2f(1.0f, 1.0f)));

        rockCounter++;
        lavaCounter = 0;
        platformCounter = 0;
        spikeCounter = 0;
      }
      break;

    default:
      break;
  }
}

// method to generate random number
int Generation::generate(std::vector<double> probabilities) {
  std::discrete_distribution<int> dist(probabilities.begin(),
                                       probabilities.end());
  return dist(rng);
}

// making optimize to delete the boxes outside view
void Generation::optimize(std::vector<Object*>& boxes, sf::Vector2f center) {
  for (Object*& p : boxes) {
    if (p != nullptr && p->get_x_cord() < center.x - 850.0f) {
      delete p;
      p = nullptr;
    }
  }
  boxes.erase(std::remove(boxes.begin(), boxes.end(), nullptr), boxes.end());
}

// checks if solving game is possible and then makes possible if not
void Generation::applyRules(std::vector<Object*>& boxes) {
  if (boxes.size() < 4) {
    return;
  }

  size_t size = boxes.size() - 1;

  if (boxes[size]->get_isDeadly() && boxes[size - 1]->get_isDeadly() &&
      boxes[size - 2]->get_isDeadly() && boxes[size - 3]->get_isDeadly()) {
    float x = boxes.back()->get_x_cord();
    float add_x = 50.0f;

    boxes.push_back(new Platform(x + add_x, base_y_cord + add_y,
                                 sf::Vector2f(1.0f, 1.0f)));
    boxes.push_back(new Platform(x + add_x * 2, base_y_cord + add_y,
                                 sf::Vector2f(1.0f, 1.0f)));
    boxes.push_back(new Platform(x + add_x * 3, base_y_cord + add_y,
                                 sf::Vector2f(1.0f, 1.0f)));
    boxes.push_back(new Platform(x + add_x * 4, base_y_cord + add_y,
                                 sf::Vector2f(1.0f, 1.0f)));
  }
}

Generation::~Generation() {}