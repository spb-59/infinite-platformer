#include "../include/Entity.hpp"

#include <SFML/Graphics.hpp>
#include <iostream>

#include "../include/Physics.hpp"

void Entity::set_landed(bool landed) { this->landed = landed; }

bool Entity::get_landed() const { return landed; }

bool Entity::get_can_jump() const { return can_jump; }

Entity::Entity(float x_cord, float y_cord, sf::Vector2f size)
    : Object(x_cord, y_cord, size) {
  speed = sf::Vector2f(0.0f, 0.0f);
  can_jump = true;
  landed = false;
  canMove = true;
}

void Entity::reset(float x_cord, float y_cord) {
  obj.setPosition(x_cord, y_cord);
  speed = sf::Vector2f(0.0f, 0.0f);
  landed = false;
  can_jump = true;
}

void Entity::handleEvent(const sf::Event& event) {
  switch (event.type) {
    case sf::Event::KeyPressed:
      if (event.key.code == sf::Keyboard::Up ||
          event.key.code == sf::Keyboard::W ||
          event.key.code == sf::Keyboard::Space) {
        if (can_jump && landed) {
          landed = false;
          can_jump = false;
          speed.y = -620.0f;
        }
      }
      break;
    case sf::Event::KeyReleased:
      if (event.key.code == sf::Keyboard::Up ||
          event.key.code == sf::Keyboard::W ||
          event.key.code == sf::Keyboard::Space) {
        can_jump = true;
      }
      break;
    default:
      break;
  }
}

void Entity::updateMovement(float /*dt*/) {
  bool leftHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Left) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::A);
  bool rightHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
                   sf::Keyboard::isKeyPressed(sf::Keyboard::D);
  if (leftHeld && !rightHeld) {
    speed.x = -160.0f;
  } else if (rightHeld && !leftHeld) {
    speed.x = 360.0f;
  } else {
    speed.x = 220.0f;
  }

  bool jumpHeld = sf::Keyboard::isKeyPressed(sf::Keyboard::Up) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
  if (!jumpHeld) {
    can_jump = true;
  }
}

void Entity::movement(sf::Event event) { handleEvent(event); }

void Entity::setSpeed(sf::Vector2f speed_) { speed = speed_; }
sf::Vector2f Entity::getSpeed() { return speed; }

std::string Entity::get_type() { return " "; }
