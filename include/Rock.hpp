#ifndef ROCK_HPP
#define ROCK_HPP

#include <SFML/Graphics.hpp>

#include "Entity.hpp"

class Rock : public Entity {
 public:
  Rock(float x_cord, float y_cord, sf::Vector2f size);
  void update(float dt, float playerX) override;
  void render(sf::RenderWindow* window) override;
  bool get_isDeadly() override;

 private:
  bool falling = false;
  static sf::Texture& getSharedTexture();
};

#endif