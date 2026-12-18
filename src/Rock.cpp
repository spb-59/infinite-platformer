#include "../include/Rock.hpp"

sf::Texture& Rock::getSharedTexture() {
  static sf::Texture texture;
  static bool loaded = false;
  if (!loaded) {
    loaded = true;
    if (!texture.loadFromFile("./resources/stone.png")) {
      std::cerr << "Error loading ./resources/stone.png" << std::endl;
    }
  }
  return texture;
}

Rock::Rock(float x_cord, float y_cord, sf::Vector2f size)
    : Entity(x_cord, y_cord, size) {
  obj.setTexture(getSharedTexture());
  canMove = true;
  falling = false;
}

void Rock::update(float dt, float playerX) {
  if (!falling && playerX + 420.0f >= get_x_cord()) {
    falling = true;
  }
  if (falling && get_y_cord() < 850.0f) {
    obj.move(0.0f, 320.0f * dt);
  }
}

void Rock::render(sf::RenderWindow* window) { window->draw(obj); }

bool Rock::get_isDeadly() { return true; }