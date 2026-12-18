#include "../include/RockPlatform.hpp"

sf::Texture& RockPlatform::getSharedTexture() {
  static sf::Texture texture;
  static bool loaded = false;
  if (!loaded) {
    loaded = true;
    if (!texture.loadFromFile("./resources/fall_platform.png")) {
      std::cerr << "Error loading ./resources/fall_platform.png" << std::endl;
    }
  }
  return texture;
}

RockPlatform::RockPlatform(float x_cord, float y_cord, sf::Vector2f size)
    : Obstacle(x_cord, y_cord, size) {
  isDeadly = false;
  obj.setTexture(getSharedTexture());
}

RockPlatform::RockPlatform()
    : RockPlatform(0.0f, 0.0f, sf::Vector2f(0.0f, 0.0f)) {}

std::string RockPlatform::get_type() { return "PLATFORM"; }

RockPlatform::~RockPlatform() {}
