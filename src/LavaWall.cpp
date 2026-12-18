#include "../include/LavaWall.hpp"

sf::Texture& LavaWall::getSharedTexture() {
  static sf::Texture texture;
  static bool loaded = false;
  if (!loaded) {
    loaded = true;
    if (!texture.loadFromFile("./resources/lavaWall.png")) {
      std::cerr << "Error loading ./resources/lavaWall.png" << std::endl;
    }
  }
  return texture;
}

// Constructor for the LavaWall class, taking initial position, size, and speed
// as parameters
LavaWall::LavaWall(float x_cord, float y_cord, sf::Vector2f size,
                   sf::Vector2f speed)
    : Entity(x_cord, y_cord, size) {
  this->speed = speed;
  // Set the texture for the LavaWall object
  obj.setTexture(getSharedTexture());
}

void LavaWall::setSpeed(sf::Vector2f speed) { this->speed = speed; }

sf::Vector2f LavaWall::getSpeed() { return speed; }

// Function for moving the LavaWall object
void LavaWall::wallMovement(float dt) {
  obj.move(speed.x * dt, speed.y * dt);
}

// Destructor for the LavaWall class (empty, as there are no specific resources
// to release)
LavaWall::~LavaWall() {}
