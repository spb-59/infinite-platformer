#pragma once
#if __has_include(<catch2/catch_test_macros.hpp>)
#include <catch2/catch_test_macros.hpp>
#else
#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#endif

#include "../include/Colision.hpp"
#include "../include/Platform.hpp"

class TestObject : public Platform {
 public:
  TestObject(float x, float y, float width, float height)
      : Platform(x, y, sf::Vector2f(width, height)) {}
};

TEST_CASE("Collision detection", "[Collision]") {
  Collision collision;

  Player player(10.0f, 10.0f, sf::Vector2f(1.0f, 1.0f));
  TestObject object1(150.0f, 150.0f, 2.0f, 2.0f);  // Object to test collision
  TestObject object2(300.0f, 300.0f, 2.0f, 2.0f);  // Object not colliding

  // Create a vector of Object pointers
  std::vector<Object*> objects = {&object1, &object2};

  SECTION("No collision detected") {
    bool collisionDetected = collision.detect_collision(objects, player);
    REQUIRE(collisionDetected == false);
  }

  SECTION("Collision detected") {
    // Move the player to overlap with object1
    player.set_position(155.0f, 155.0f);

    bool collisionDetected = collision.detect_collision(objects, player);
    REQUIRE(collisionDetected == true);
  }
}
