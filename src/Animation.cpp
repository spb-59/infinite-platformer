// Include the Animation header file.
#include "../include/Animation.hpp"

// Include the SFML Graphics library.
#include <SFML/Graphics.hpp>

// Define the constructor for the Animation class.
Animation::Animation(sf::Texture* texture_, sf::Vector2u imageCount_,
                     float switchTime_) {
  // Initialize member variables with values provided in the constructor.
  imageCount = imageCount_;
  switchTime = switchTime_;
  totalTime = 0.0f;
  currentImage.x = 0;
  currentImage.y = 0;
  forward = true;

  // Calculate the width and height of each frame in the texture.
  if (texture_ != nullptr && imageCount.x > 0 && imageCount.y > 0) {
    uvRect.width = static_cast<int>(texture_->getSize().x / float(imageCount.x));
    uvRect.height = static_cast<int>(texture_->getSize().y / float(imageCount.y));
  } else {
    uvRect = sf::IntRect(0, 0, 0, 0);
  }
  uvRect.left = 0;
  uvRect.top = 0;
}

// Define the destructor for the Animation class.
Animation::~Animation() {}

// Define a function to set the switch time for animation.
void Animation::setSwitchTime(float switchTime_) { switchTime = switchTime_; }

bool Animation::isForward() { return forward; }

// Define a function to update the animation frame.
void Animation::update(int row, float deltaTime) {
  // Set the current row for the animation.
  currentImage.y = static_cast<unsigned int>(row);

  // Accumulate the time passed since the last frame update.
  totalTime += deltaTime;

  // Advance frames whenever accumulated time reaches switchTime.
  while (switchTime > 0.0f && totalTime >= switchTime && imageCount.x > 1) {
    totalTime -= switchTime;
    currentImage.x++;

    // Reset to the first frame if the end of the animation is reached.
    if (currentImage.x >= imageCount.x) {
      currentImage.x = 0;
    }
  }

  // Update the UV rectangle to display the current frame.
  uvRect.left = static_cast<int>(currentImage.x) * uvRect.width;
  uvRect.top = static_cast<int>(currentImage.y) * uvRect.height;
}

sf::IntRect Animation::getIntRect() { return uvRect; }
