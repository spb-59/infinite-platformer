#if __has_include(<catch2/catch_test_macros.hpp>)
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
using Catch::Approx;
#else
#define CATCH_CONFIG_MAIN
#include <catch2/catch.hpp>
#endif

#include <fstream>
#include <sstream>

#include "../include/Animation.hpp"
#include "../include/Button.hpp"
#include "../include/Colision.hpp"
#include "../include/Entity.hpp"
#include "../include/Game.hpp"
#include "../include/Gamestate.hpp"
#include "../include/Generation.hpp"
#include "../include/LavaPit.hpp"
#include "../include/LavaWall.hpp"
#include "../include/Menu.hpp"
#include "../include/Object.hpp"
#include "../include/Obstacle.hpp"
#include "../include/Physics.hpp"
#include "../include/Platform.hpp"
#include "../include/Player.hpp"
#include "../include/Rock.hpp"
#include "../include/Spikes.hpp"

class TestObject : public Platform {
 public:
  TestObject(float x, float y, float width, float height)
      : Platform(x, y, sf::Vector2f(width, height)) {}
};

// TESTING FOR CLASS PLAYER //

TEST_CASE("Player class tests", "[Player]") {
  // Create an Object instance for testing
  Player ob(10.0f, 20.0f, sf::Vector2f(2.0f, 2.0f));

  SECTION("Position and size getters and setters") {
    REQUIRE(ob.get_x_cord() == 10.0f);
    REQUIRE(ob.get_y_cord() == 20.0f);
    REQUIRE(ob.get_size() == sf::Vector2f(2.0f, 2.0f));

    ob.set_size(sf::Vector2f(3.0f, 3.0f));

    REQUIRE(ob.get_size() == sf::Vector2f(3.0f, 3.0f));

    ob.set_position(50.0f, 60.0f);
    REQUIRE(ob.get_x_cord() == 50.0f);
    REQUIRE(ob.get_y_cord() == 60.0f);
  }

  SECTION("Movement functions") {
    // Test move_position
    ob.move_position(10.0f, 20.0f);
    REQUIRE(ob.get_x_cord() == 20.0f);
    REQUIRE(ob.get_y_cord() == 40.0f);
  }

  SECTION("Off-stage detection and reset") {
    sf::Vector2f viewCenter(640.0f, 360.0f);
    ob.reset(200.0f, 380.0f);
    REQUIRE(ob.get_x_cord() == Approx(200.0f));
    REQUIRE(ob.get_y_cord() == Approx(380.0f));
    REQUIRE(ob.getSpeed().x == Approx(0.0f));
    REQUIRE(ob.getSpeed().y == Approx(0.0f));
    REQUIRE(ob.get_landed() == false);
    REQUIRE(ob.get_can_jump() == true);
    REQUIRE(ob.detectOffStage(viewCenter) == false);

    // Falling below bottom threshold
    ob.set_position(200.0f, viewCenter.y + 421.0f);
    REQUIRE(ob.detectOffStage(viewCenter) == true);

    // Falling off the left edge
    ob.set_position(viewCenter.x - 800.0f, 300.0f);
    REQUIRE(ob.detectOffStage(viewCenter) == true);
  }

  SECTION("Running and jumping leg animation") {
    ob.reset(100.0f, 300.0f);
    ob.resetAnimation();
    ob.set_landed(true);
    ob.setSpeed(sf::Vector2f(220.0f, 0.0f));

    REQUIRE(ob.getTextureRect().width == 50);
    REQUIRE(ob.getTextureRect().height == 50);
    REQUIRE(ob.getTextureRect().left == 0);
    REQUIRE(ob.getTextureRect().top == 50);

    // Advance past switchTime while running right -> col 1, row 1
    ob.updateAnimation(0.15f);
    REQUIRE(ob.getTextureRect().left == 50);
    REQUIRE(ob.getTextureRect().top == 50);

    // Advance again -> cycles back to col 0, row 1
    ob.updateAnimation(0.15f);
    REQUIRE(ob.getTextureRect().left == 0);
    REQUIRE(ob.getTextureRect().top == 50);

    // Moving left flips to row 0
    ob.setSpeed(sf::Vector2f(-160.0f, 0.0f));
    ob.updateAnimation(0.15f);
    REQUIRE(ob.getTextureRect().top == 0);

    // Airborne holds striding frame (col 1)
    ob.set_landed(false);
    ob.updateAnimation(0.01f);
    REQUIRE(ob.getTextureRect().left == 50);
    REQUIRE(ob.getTextureRect().top == 0);
  }
}

// TESTING FOR CLASS  PLATFORM //

TEST_CASE("Platform class tests", "[Platform]") {
  // Create an Object instance for testing
  Platform ob(10.0f, 20.0f, sf::Vector2f(2.0f, 2.0f));

  SECTION("Position and size getters and setters") {
    REQUIRE(ob.get_x_cord() == 10.0f);
    REQUIRE(ob.get_y_cord() == 20.0f);
    REQUIRE(ob.get_size() == sf::Vector2f(2.0f, 2.0f));

    ob.set_size(sf::Vector2f(3.0f, 3.0f));

    REQUIRE(ob.get_size() == sf::Vector2f(3.0f, 3.0f));

    ob.set_position(50.0f, 60.0f);
    REQUIRE(ob.get_x_cord() == 50.0f);
    REQUIRE(ob.get_y_cord() == 60.0f);
  }

  SECTION("Movement functions") {
    // Test move_position
    ob.move_position(10.0f, 20.0f);
    REQUIRE(ob.get_x_cord() == 20.0f);
    REQUIRE(ob.get_y_cord() == 40.0f);
  }
}

// TESTING FOR CLASS  LAVAPIT //

TEST_CASE("LavaPit class tests", "[LavaPit]") {
  // Create an Object instance for testing
  LavaPit ob(10.0f, 20.0f, sf::Vector2f(2.0f, 2.0f));

  SECTION("Position and size getters and setters") {
    REQUIRE(ob.get_x_cord() == 10.0f);
    REQUIRE(ob.get_y_cord() == 20.0f);
    REQUIRE(ob.get_size() == sf::Vector2f(2.0f, 2.0f));

    ob.set_size(sf::Vector2f(3.0f, 3.0f));

    REQUIRE(ob.get_size() == sf::Vector2f(3.0f, 3.0f));

    ob.set_position(50.0f, 60.0f);
    REQUIRE(ob.get_x_cord() == 50.0f);
    REQUIRE(ob.get_y_cord() == 60.0f);
  }

  SECTION("Movement functions") {
    // Test move_position
    ob.move_position(10.0f, 20.0f);
    REQUIRE(ob.get_x_cord() == 20.0f);
    REQUIRE(ob.get_y_cord() == 40.0f);
  }

  SECTION("Get type test") { REQUIRE(ob.get_type() == "LAVA"); }
}

// TESTING FOR CLASS  SPIKES//

TEST_CASE("Spikes class tests", "[Spikes]") {
  // Create an Object instance for testing
  Spikes ob(10.0f, 20.0f, sf::Vector2f(2.0f, 2.0f));

  SECTION("Position and size getters and setters") {
    REQUIRE(ob.get_x_cord() == 10.0f);
    REQUIRE(ob.get_y_cord() == 20.0f);
    REQUIRE(ob.get_size() == sf::Vector2f(2.0f, 2.0f));

    ob.set_size(sf::Vector2f(3.0f, 3.0f));

    REQUIRE(ob.get_size() == sf::Vector2f(3.0f, 3.0f));

    ob.set_position(50.0f, 60.0f);
    REQUIRE(ob.get_x_cord() == 50.0f);
    REQUIRE(ob.get_y_cord() == 60.0f);
  }

  SECTION("Movement functions") {
    // Test move_position
    ob.move_position(10.0f, 20.0f);
    REQUIRE(ob.get_x_cord() == 20.0f);
    REQUIRE(ob.get_y_cord() == 40.0f);
  }

  SECTION("Get type test") { REQUIRE(ob.get_type() == "SPIKES"); }
}

// TESTING CASE FOR CLASS COLLISION //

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
    player.set_position(150.0f, 150.0f);

    bool collisionDetected = collision.detect_collision(objects, player);
    REQUIRE(collisionDetected == true);
  }

  SECTION("Axis-separated resolution snaps cleanly without ceiling jump bug") {
    Platform plat(100.0f, 500.0f, sf::Vector2f(1.0f, 1.0f));
    std::vector<Object*> platVec = {&plat};

    // Landing on top snaps flush and marks landed
    player.reset(100.0f, 455.0f);
    player.setSpeed(sf::Vector2f(0.0f, 100.0f));
    collision.resolve_movement(platVec, player, 0.1f);
    REQUIRE(player.get_y_cord() ==
            Approx(plat.getHitBox().top - player.getHitBox().height));
    REQUIRE(player.getSpeed().y == Approx(0.0f));
    REQUIRE(player.get_landed() == true);

    // Walking off ledge clears landed
    player.set_position(500.0f, 450.0f);
    player.setSpeed(sf::Vector2f(0.0f, 10.0f));
    collision.resolve_movement(platVec, player, 0.1f);
    REQUIRE(player.get_landed() == false);

    // Ceiling collision snaps underneath without marking landed
    player.reset(100.0f, 555.0f);
    player.setSpeed(sf::Vector2f(0.0f, -150.0f));
    collision.resolve_movement(platVec, player, 0.1f);
    REQUIRE(player.get_y_cord() ==
            Approx(plat.getHitBox().top + plat.getHitBox().height));
    REQUIRE(player.getSpeed().y == Approx(0.0f));
    REQUIRE(player.get_landed() == false);

    // Side collision snaps flush against left side without bounce
    player.reset(55.0f, 500.0f);
    player.setSpeed(sf::Vector2f(200.0f, 0.0f));
    collision.resolve_movement(platVec, player, 0.1f);
    REQUIRE(player.get_x_cord() ==
            Approx(plat.getHitBox().left - player.getHitBox().width));
    REQUIRE(player.getSpeed().x == Approx(0.0f));
  }

  SECTION("Deadly object detection") {
    LavaPit lava(100.0f, 500.0f, sf::Vector2f(1.0f, 1.0f));
    std::vector<Object*> hazards = {&lava};
    player.reset(100.0f, 460.0f);
    player.setSpeed(sf::Vector2f(0.0f, 100.0f));
    collision.resolve_movement(hazards, player, 0.1f);
    REQUIRE(collision.get_deadlyCollision() == true);
  }
}

// TESTING FOR THE GENERATION CLASS

TEST_CASE("Generation Methods", "[Generation]") {
  Generation generation;
  std::vector<Object*> boxes(4, nullptr);

  SECTION("Test makeTerrain method") {
    generation.makeTerrain(boxes, sf::Vector2f(0.0f, 0.0f));

    REQUIRE(boxes.size() == 4);  // Assuming 4 objects were created
    REQUIRE(boxes[1]->get_x_cord() == Approx(150.0f));
    generation.clearTerrain(boxes);
  }

  generation.makeTerrain(boxes, sf::Vector2f(0.0f, 0.0f));

  SECTION("Test makeInfinite method") {
    size_t initialSize = boxes.size();

    while (boxes.size() <= 20) {
      generation.makeInfinite(boxes, sf::Vector2f(200.0f, 200.0f));
    }

    REQUIRE(boxes.size() > initialSize);
    generation.clearTerrain(boxes);
  }

  SECTION("Test transition method") {
    float randomValue = 100.0f;
    float addY = 20.0f;

    generation.transition(boxes, randomValue, addY);

    REQUIRE(boxes.size() == 12);
    generation.clearTerrain(boxes);
  }

  SECTION("Test optimize method") {
    generation.optimize(boxes, sf::Vector2f(10000.0f, 0.0f));

    REQUIRE(boxes.size() < 2);
    generation.clearTerrain(boxes);
  }

  SECTION("Test applyRules handles fewer than 5 boxes safely") {
    generation.clearTerrain(boxes);
    boxes.push_back(new LavaPit(0.0f, 500.0f, sf::Vector2f(1.0f, 1.0f)));
    boxes.push_back(new LavaPit(50.0f, 500.0f, sf::Vector2f(1.0f, 1.0f)));
    generation.applyRules(boxes);
    REQUIRE(boxes.size() == 2);

    boxes.push_back(new LavaPit(100.0f, 500.0f, sf::Vector2f(1.0f, 1.0f)));
    boxes.push_back(new LavaPit(150.0f, 500.0f, sf::Vector2f(1.0f, 1.0f)));
    generation.applyRules(boxes);
    REQUIRE(boxes.size() == 8);
    generation.clearTerrain(boxes);
  }

  generation.clearTerrain(boxes);
}

TEST_CASE("Entity class tests", "[Entity]") {
  // Create an Object instance for testing
  Entity ob(10.0f, 20.0f, sf::Vector2f(2.0f, 2.0f));

  SECTION("Position and size getters and setters") {
    REQUIRE(ob.get_x_cord() == 10.0f);
    REQUIRE(ob.get_y_cord() == 20.0f);
    REQUIRE(ob.get_size() == sf::Vector2f(2.0f, 2.0f));

    ob.set_size(sf::Vector2f(3.0f, 3.0f));

    REQUIRE(ob.get_size() == sf::Vector2f(3.0f, 3.0f));

    ob.set_position(50.0f, 60.0f);
    REQUIRE(ob.get_x_cord() == 50.0f);
    REQUIRE(ob.get_y_cord() == 60.0f);
  }

  SECTION("Movement functions") {
    // Test move_position
    ob.move_position(10.0f, 20.0f);
    REQUIRE(ob.get_x_cord() == 20.0f);
    REQUIRE(ob.get_y_cord() == 40.0f);
  }

  SECTION("Jump input accepts Up, W, and Space") {
    sf::Event keyEvent;
    keyEvent.type = sf::Event::KeyPressed;

    ob.set_landed(true);
    keyEvent.key.code = sf::Keyboard::W;
    ob.handleEvent(keyEvent);
    REQUIRE(ob.getSpeed().y < -100.0f);

    ob.reset(0.0f, 0.0f);
    ob.set_landed(true);
    keyEvent.key.code = sf::Keyboard::Space;
    ob.handleEvent(keyEvent);
    REQUIRE(ob.getSpeed().y < -100.0f);

    ob.reset(0.0f, 0.0f);
    ob.set_landed(true);
    keyEvent.key.code = sf::Keyboard::Up;
    ob.handleEvent(keyEvent);
    REQUIRE(ob.getSpeed().y < -100.0f);
  }
}

TEST_CASE("Physics gravity accumulation", "[Physics]") {
  Physics phy(1500.0f);
  Entity e(0.0f, 0.0f, sf::Vector2f(1.0f, 1.0f));
  e.setSpeed(sf::Vector2f(0.0f, -620.0f));

  phy.addGravity(e, 0.1f);
  REQUIRE(e.getSpeed().y == Approx(-470.0f));

  phy.addGravity(e, 0.1f);
  REQUIRE(e.getSpeed().y == Approx(-320.0f));

  // Terminal velocity cap
  for (int i = 0; i < 20; ++i) {
    phy.addGravity(e, 0.1f);
  }
  REQUIRE(e.getSpeed().y <= 900.0f);
}

TEST_CASE("LavaWall texture and speed", "[LavaWall]") {
  LavaWall wall(-100.0f, 0.0f, sf::Vector2f(2.0f, 2.0f),
                sf::Vector2f(180.0f, 0.0f));
  REQUIRE(wall.getHitBox().width > 0.0f);
  REQUIRE(wall.getHitBox().height > 0.0f);
  REQUIRE(wall.getSpeed().x == Approx(180.0f));

  wall.wallMovement(0.5f);
  REQUIRE(wall.get_x_cord() == Approx(-10.0f));

  wall.setSpeed(sf::Vector2f(200.0f, 0.0f));
  REQUIRE(wall.getSpeed().x == Approx(200.0f));
}

TEST_CASE("Rock moves in update rather than render", "[Rock]") {
  Rock rock(500.0f, -60.0f, sf::Vector2f(1.0f, 1.0f));
  float initialY = rock.get_y_cord();

  // Far away player should not trigger drop yet
  rock.update(0.1f, 0.0f);
  REQUIRE(rock.get_y_cord() == Approx(initialY));

  // Nearby player triggers drop
  rock.update(0.1f, 200.0f);
  REQUIRE(rock.get_y_cord() > initialY);
}

TEST_CASE("Animation frame timing", "[Animation]") {
  sf::Texture tex;
  tex.create(100, 50);
  Animation anim(&tex, sf::Vector2u(2, 1), 0.1f);

  REQUIRE(anim.isForward() == true);
  REQUIRE(anim.getIntRect().width == 50);
  REQUIRE(anim.getIntRect().left == 0);

  anim.update(0, 0.11f);
  REQUIRE(anim.getIntRect().left == 50);

  anim.update(0, 0.11f);
  REQUIRE(anim.getIntRect().left == 0);
}

TEST_CASE("Gamestate handles malformed score file lines", "[Gamestate]") {
  std::string originalContents;
  {
    std::ifstream in("score.txt");
    std::ostringstream ss;
    if (in.is_open()) {
      ss << in.rdbuf();
      originalContents = ss.str();
    }
  }

  {
    std::ofstream out("score.txt", std::ios::trunc);
    out << "Score: invalid_entry\n";
    out << "Score: 50 points\n";
  }

  Gamestate gs;
  gs.calculateScore(2.5);
  REQUIRE(gs.getCurrentScore() == 25);
  REQUIRE(gs.getHighScore() == 50);

  {
    std::ofstream restore("score.txt", std::ios::trunc);
    restore << originalContents;
  }
}
