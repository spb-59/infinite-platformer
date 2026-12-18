// Include the Player.hpp header file from a relative path
#include "../include/Player.hpp"

sf::Texture& Player::getSharedTexture() {
  static sf::Texture texture;
  static bool loaded = false;
  if (!loaded) {
    loaded = true;
    if (!texture.loadFromFile("./resources/playersheet.png")) {
      std::cerr << "Error loading ./resources/playersheet.png" << std::endl;
    }
  }
  return texture;
}

// Constructor for the Player class, taking position (x, y) and size as
// parameters
Player::Player(float x_cord, float y_cord, sf::Vector2f size)
    : Entity(x_cord, y_cord, size),
      animation(&getSharedTexture(), sf::Vector2u(2, 2), 0.14f),
      facingRow(1) {
  // Load a texture for the player and configure the object
  obj.setTexture(getSharedTexture());
  resetAnimation();
  canMove = true;
}

// Method to set the position of the player
void Player::set_position_(float x_cord, float y_cord) {
  // Set the position of the player object
  obj.setPosition(x_cord, y_cord);
}

bool Player::detectOffStage(sf::Vector2f center) {
  if (obj.getPosition().y > center.y + 420.0f) {
    return true;
  }
  if (obj.getPosition().x + obj.getGlobalBounds().width < center.x - 680.0f) {
    return true;
  }
  return false;
}

void Player::updateAnimation(float dt) {
  // playersheet.png: row 0 = facing left, row 1 = facing right
  if (speed.x < 0.0f) {
    facingRow = 0;
  } else if (speed.x > 0.0f) {
    facingRow = 1;
  }

  if (!landed) {
    // Hold the striding leg frame while airborne.
    sf::IntRect rect = animation.getIntRect();
    rect.left = rect.width;
    rect.top = facingRow * rect.height;
    obj.setTextureRect(rect);
  } else {
    animation.update(facingRow, dt);
    obj.setTextureRect(animation.getIntRect());
  }
}

void Player::resetAnimation() {
  facingRow = 1;
  sf::IntRect rect = animation.getIntRect();
  rect.left = 0;
  rect.top = facingRow * rect.height;
  obj.setTextureRect(rect);
}

sf::IntRect Player::getTextureRect() const { return obj.getTextureRect(); }

