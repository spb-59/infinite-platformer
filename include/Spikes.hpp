
#ifndef SPIKE_HPP
#define SPIKE_HPP

#include <SFML/Graphics.hpp>

#include "Obstacle.hpp"

class Spikes : public Obstacle {
 private:
  static sf::Texture& getSharedTexture();

 public:
  Spikes(float x_cord, float y_cord, sf::Vector2f size);
  Spikes();

  std::string get_type();
  ~Spikes();
};

#endif
