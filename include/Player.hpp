#ifndef PLAYER_HPP
#define PLAYER_HPP


#include <SFML/Graphics.hpp>

#include "Animation.hpp"
#include "Entity.hpp"

class Player : public Entity {
 public:
  Player(float x_cord, float y_cord, sf::Vector2f size);
  void set_position_(float x_cord, float y_cord);
  bool detectOffStage(sf::Vector2f center);
  void updateAnimation(float dt);
  void resetAnimation();
  sf::IntRect getTextureRect() const;

 private:
  Animation animation;
  int facingRow;
  static sf::Texture& getSharedTexture();
};


#endif