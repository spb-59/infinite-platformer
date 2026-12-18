// Include the Collision header file.
#include "../include/Colision.hpp"

#include <algorithm>
#include <iostream>

#include "../include/LavaWall.hpp"

namespace {
sf::FloatRect getEffectiveHitBox(Object* obj) {
  sf::FloatRect box = obj->getHitBox();
  if (obj->get_type() == "SPIKES" && box.width > 12.0f && box.height > 8.0f) {
    box.left += 6.0f;
    box.top += 8.0f;
    box.width -= 12.0f;
    box.height -= 8.0f;
  }
  return box;
}
}  // namespace

// Define the constructor for the Collision class.
Collision::Collision() {}

// Define the 'detect_collision' function for the Collision class.
// This function checks for collisions between the player and objects.
bool Collision::detect_collision(std::vector<Object*>& boxes, Player& player) {
  bool collisionDetected = false;
  player.set_landed(false);

  for (Object*& p : boxes) {
    if (p == nullptr) {
      continue;
    }

    sf::FloatRect playerHitBox = player.getHitBox();
    sf::FloatRect objectHitBox = getEffectiveHitBox(p);

    if (objectHitBox.intersects(playerHitBox)) {
      if (p->get_isDeadly()) {
        set_deadlyCollision();
      }
      collisionDetected = true;

      if (!p->get_isDeadly()) {
        float overlapX = std::min(playerHitBox.left + playerHitBox.width,
                                  objectHitBox.left + objectHitBox.width) -
                         std::max(playerHitBox.left, objectHitBox.left);
        float overlapY = std::min(playerHitBox.top + playerHitBox.height,
                                  objectHitBox.top + objectHitBox.height) -
                         std::max(playerHitBox.top, objectHitBox.top);

        if (overlapX < overlapY) {
          float playerCenterX = playerHitBox.left + playerHitBox.width * 0.5f;
          float objectCenterX = objectHitBox.left + objectHitBox.width * 0.5f;
          if (playerCenterX < objectCenterX) {
            player.set_position(objectHitBox.left - playerHitBox.width,
                                player.get_y_cord());
          } else {
            player.set_position(objectHitBox.left + objectHitBox.width,
                                player.get_y_cord());
          }
          player.setSpeed(sf::Vector2f(0.0f, player.getSpeed().y));
        } else {
          float playerCenterY = playerHitBox.top + playerHitBox.height * 0.5f;
          float objectCenterY = objectHitBox.top + objectHitBox.height * 0.5f;
          if (playerCenterY < objectCenterY) {
            player.set_position(player.get_x_cord(),
                                objectHitBox.top - playerHitBox.height);
            player.setSpeed(sf::Vector2f(player.getSpeed().x, 0.0f));
            player.set_landed(true);
          } else {
            player.set_position(player.get_x_cord(),
                                objectHitBox.top + objectHitBox.height);
            player.setSpeed(sf::Vector2f(player.getSpeed().x, 0.0f));
          }
        }
      }
    }
  }

  return collisionDetected;
}

bool Collision::resolve_movement(std::vector<Object*>& boxes, Player& player,
                                 float dt) {
  bool collisionDetected = false;
  player.set_landed(false);

  // Horizontal pass
  float dx = player.getSpeed().x * dt;
  player.move_position(dx, 0.0f);

  for (Object*& p : boxes) {
    if (p == nullptr) {
      continue;
    }
    sf::FloatRect playerHitBox = player.getHitBox();
    sf::FloatRect objectHitBox = getEffectiveHitBox(p);
    if (objectHitBox.intersects(playerHitBox)) {
      collisionDetected = true;
      if (p->get_isDeadly()) {
        set_deadlyCollision();
      } else {
        if (dx > 0.0f) {
          player.set_position(objectHitBox.left - playerHitBox.width,
                              player.get_y_cord());
        } else if (dx < 0.0f) {
          player.set_position(objectHitBox.left + objectHitBox.width,
                              player.get_y_cord());
        }
        player.setSpeed(sf::Vector2f(0.0f, player.getSpeed().y));
      }
    }
  }

  // Vertical pass
  float dy = player.getSpeed().y * dt;
  player.move_position(0.0f, dy);

  for (Object*& p : boxes) {
    if (p == nullptr) {
      continue;
    }
    sf::FloatRect playerHitBox = player.getHitBox();
    sf::FloatRect objectHitBox = getEffectiveHitBox(p);
    if (objectHitBox.intersects(playerHitBox)) {
      collisionDetected = true;
      if (p->get_isDeadly()) {
        set_deadlyCollision();
      } else {
        if (player.getSpeed().y >= 0.0f) {
          player.set_position(player.get_x_cord(),
                              objectHitBox.top - playerHitBox.height);
          player.setSpeed(sf::Vector2f(player.getSpeed().x, 0.0f));
          player.set_landed(true);
        } else {
          player.set_position(player.get_x_cord(),
                              objectHitBox.top + objectHitBox.height);
          player.setSpeed(sf::Vector2f(player.getSpeed().x, 0.0f));
        }
      }
    }
  }

  return collisionDetected;
}

// Define the 'set_deadlyCollision' function for the Collision class.
void Collision::set_deadlyCollision() { deadlyCollision = true; }

// Define the 'get_deadlyCollision' function for the Collision class.
// This function returns the status of deadly collisions.
bool Collision::get_deadlyCollision() { return deadlyCollision; }

void Collision::set_deadlyCollision_wall() { deadlyCollisionWall = true; }

bool Collision::get_deadlyCollision_wall() { return deadlyCollisionWall; }

bool Collision::detect_wall_collision(LavaWall& wall, Player& player) {
  if ((player.getHitBox()).intersects(wall.getHitBox())) {
    set_deadlyCollision_wall();
    return true;
  }
  return false;
}

void Collision::set_not_deadly_collision() {
  deadlyCollision = false;
  deadlyCollisionWall = false;
}
