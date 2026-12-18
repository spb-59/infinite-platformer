// Include necessary headers and libraries.
#include "../include/Gamestate.hpp"

#include <chrono>
#include <fstream>
#include <iostream>
#include <thread>
#include <vector>

// Constructor for the Gamestate class.
Gamestate::Gamestate()
    : currentState(MENU), currentScore(0), highestScore(0), startTime(0) {}

// Set the current state to a new state.
void Gamestate::setState(state newState) { currentState = newState; }

// Get the current state.
Gamestate::state Gamestate::getState() const { return currentState; }

// Calculate the player's score based on elapsed time and update high scores.
void Gamestate::calculateScore(double time) {
  if (time < 0.0) {
    time = 0.0;
  }
  // Update the score based on points earned per second.
  currentScore = static_cast<int>(pointsPerSecond * time);

  // Append the score to a text file.
  std::ofstream outputFile(
      "score.txt", std::ios::app);  // Use ios::app to append to the file.
  if (outputFile.is_open()) {
    outputFile << "Score: " << currentScore << " points" << std::endl;
    outputFile.close();
  } else {
    std::cerr << "Unable to open the file for writing." << std::endl;
  }

  // Read and display all scores from the file and find the highest score.
  std::ifstream inputFile("score.txt");
  if (inputFile.is_open()) {
    highestScore = 0;
    std::string line;

    while (std::getline(inputFile, line)) {
      auto pos = line.find("Score:");
      if (pos != std::string::npos) {
        try {
          int parsedScore = static_cast<int>(std::stod(line.substr(pos + 6)));
          if (parsedScore > highestScore) {
            highestScore = parsedScore;
          }
        } catch (const std::exception&) {
          // Skip malformed score entries
        }
      }
    }
    inputFile.close();

  } else {
    std::cerr << "Unable to open the file for reading." << std::endl;
  }
}

// Get the highest score.
int Gamestate::getHighScore() { return highestScore; }

// Get the current score.
int Gamestate::getCurrentScore() { return currentScore; }
