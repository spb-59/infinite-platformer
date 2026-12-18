// Include the Player.hpp header file from a relative path
#include "../include/Player.hpp"

sf::Texture& Player::getSharedTexture() {
  static sf::Texture texture;
  static bool loaded = false;
  if (!loaded) {
    loaded = true;
    if (!texture.loadFromFile("./resources/player_right.png")) {
      std::cerr << "Error loading ./resources/player_right.png" << std::endl;
    }
  }
  return texture;
}

// Constructor for the Player class, taking position (x, y) and size as
// parameters
Player::Player(float x_cord, float y_cord, sf::Vector2f size)
    : Entity(x_cord, y_cord, size) {
  // Load a texture for the player and configure the object
  obj.setTexture(getSharedTexture());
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

