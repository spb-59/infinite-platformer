#ifndef PHYSICS_H
#define PHYSICS_H

#include "Entity.hpp"

class Physics {
 private:
  float gravity;

 public:
 //constructor for Physics 
  Physics(float gravity);

  void addGravity(Entity& obj, float dt = 1.0f / 60.0f);
};

#endif
