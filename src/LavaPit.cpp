// Include the header file for the LavaPit class.
#include "../include/LavaPit.hpp"

sf::Texture& LavaPit::getSharedTexture() {
  static sf::Texture texture;
  static bool loaded = false;
  if (!loaded) {
    loaded = true;
    if (!texture.loadFromFile("./resources/lavaPit.png")) {
      std::cerr << "Error loading ./resources/lavaPit.png" << std::endl;
    }
  }
  return texture;
}

// Constructor for the LavaPit class with parameters.
LavaPit::LavaPit(float x_cord, float y_cord, sf::Vector2f size)
    : Obstacle(x_cord, y_cord, size) {
  // Set the obstacle as deadly.
  isDeadly = true;
  // Set the texture for the lava pit object.
  obj.setTexture(getSharedTexture());
}

// Default constructor for the LavaPit class.
LavaPit::LavaPit() : LavaPit(0.0f, 0.0f, sf::Vector2f(0.0f, 0.0f)) {}

// Method to get the type of the obstacle (LAVA).
std::string LavaPit::get_type() { return "LAVA"; }

// Destructor for the LavaPit class.
LavaPit::~LavaPit() {}
