#ifndef SFML_GRAPHICS_WASM_HPP
#define SFML_GRAPHICS_WASM_HPP

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

namespace sf {

template <typename T>
struct Vector2 {
  T x;
  T y;

  Vector2() : x(0), y(0) {}
  Vector2(T x_, T y_) : x(x_), y(y_) {}

  template <typename U>
  explicit Vector2(const Vector2<U>& other)
      : x(static_cast<T>(other.x)), y(static_cast<T>(other.y)) {}

  Vector2 operator+(const Vector2& rhs) const {
    return Vector2(x + rhs.x, y + rhs.y);
  }
  Vector2 operator-(const Vector2& rhs) const {
    return Vector2(x - rhs.x, y - rhs.y);
  }
  Vector2 operator*(T scalar) const { return Vector2(x * scalar, y * scalar); }
  bool operator==(const Vector2& rhs) const { return x == rhs.x && y == rhs.y; }
  bool operator!=(const Vector2& rhs) const { return !(*this == rhs); }
};

using Vector2f = Vector2<float>;
using Vector2u = Vector2<unsigned int>;
using Vector2i = Vector2<int>;

template <typename T>
struct Rect {
  T left;
  T top;
  T width;
  T height;

  Rect() : left(0), top(0), width(0), height(0) {}
  Rect(T left_, T top_, T width_, T height_)
      : left(left_), top(top_), width(width_), height(height_) {}

  bool contains(T x, T y) const {
    T minX = std::min(left, static_cast<T>(left + width));
    T maxX = std::max(left, static_cast<T>(left + width));
    T minY = std::min(top, static_cast<T>(top + height));
    T maxY = std::max(top, static_cast<T>(top + height));
    return (x >= minX) && (x < maxX) && (y >= minY) && (y < maxY);
  }

  bool contains(const Vector2<T>& point) const {
    return contains(point.x, point.y);
  }

  bool intersects(const Rect<T>& rect) const {
    T r1MinX = std::min(left, static_cast<T>(left + width));
    T r1MaxX = std::max(left, static_cast<T>(left + width));
    T r1MinY = std::min(top, static_cast<T>(top + height));
    T r1MaxY = std::max(top, static_cast<T>(top + height));

    T r2MinX = std::min(rect.left, static_cast<T>(rect.left + rect.width));
    T r2MaxX = std::max(rect.left, static_cast<T>(rect.left + rect.width));
    T r2MinY = std::min(rect.top, static_cast<T>(rect.top + rect.height));
    T r2MaxY = std::max(rect.top, static_cast<T>(rect.top + rect.height));

    T interLeft = std::max(r1MinX, r2MinX);
    T interTop = std::max(r1MinY, r2MinY);
    T interRight = std::min(r1MaxX, r2MaxX);
    T interBottom = std::min(r1MaxY, r2MaxY);

    return (interLeft < interRight) && (interTop < interBottom);
  }
};

using FloatRect = Rect<float>;
using IntRect = Rect<int>;

struct Color {
  std::uint8_t r;
  std::uint8_t g;
  std::uint8_t b;
  std::uint8_t a;

  Color() : r(0), g(0), b(0), a(255) {}
  Color(std::uint8_t r_, std::uint8_t g_, std::uint8_t b_,
        std::uint8_t a_ = 255)
      : r(r_), g(g_), b(b_), a(a_) {}

  bool operator==(const Color& rhs) const {
    return r == rhs.r && g == rhs.g && b == rhs.b && a == rhs.a;
  }
  bool operator!=(const Color& rhs) const { return !(*this == rhs); }

  static const Color Black;
  static const Color White;
  static const Color Red;
  static const Color Green;
  static const Color Blue;
  static const Color Yellow;
  static const Color Cyan;
  static const Color Transparent;
};

class Time {
 public:
  explicit Time(double seconds = 0.0) : seconds_(seconds) {}
  float asSeconds() const { return static_cast<float>(seconds_); }
  std::int32_t asMilliseconds() const {
    return static_cast<std::int32_t>(seconds_ * 1000.0);
  }

 private:
  double seconds_;
};

class Clock {
 public:
  Clock();
  Time getElapsedTime() const;
  Time restart();

 private:
  double startMs_;
};

struct VideoMode {
  unsigned int width;
  unsigned int height;
  VideoMode(unsigned int w = 0, unsigned int h = 0) : width(w), height(h) {}
};

class RenderWindow;

class Keyboard {
 public:
  enum Key {
    Unknown = -1,
    A = 0,
    D,
    M,
    W,
    Escape,
    Space,
    BackSpace,
    Left,
    Right,
    Up,
    Down,
    KeyCount
  };

  static bool isKeyPressed(Key key);
};

class Mouse {
 public:
  enum Button { Left = 0, Right, Middle, ButtonCount };

  static bool isButtonPressed(Button button);
  static Vector2i getPosition(const RenderWindow& relativeTo);
};

class Event {
 public:
  enum EventType {
    Closed = 0,
    KeyPressed,
    KeyReleased,
    MouseButtonPressed,
    MouseButtonReleased,
    Count
  };

  struct KeyEvent {
    Keyboard::Key code;
  };

  struct MouseButtonEvent {
    Mouse::Button button;
    int x;
    int y;
  };

  EventType type;
  union {
    KeyEvent key;
    MouseButtonEvent mouseButton;
  };

  Event() : type(Count) { key.code = Keyboard::Unknown; }
};

class View {
 public:
  View() : center_(500.0f, 500.0f), size_(1000.0f, 1000.0f) {}
  explicit View(const FloatRect& rectangle)
      : center_(rectangle.left + rectangle.width * 0.5f,
                rectangle.top + rectangle.height * 0.5f),
        size_(rectangle.width, rectangle.height) {}

  void setCenter(float x, float y) { center_ = Vector2f(x, y); }
  void setCenter(const Vector2f& center) { center_ = center; }
  const Vector2f& getCenter() const { return center_; }

  void setSize(float width, float height) { size_ = Vector2f(width, height); }
  void setSize(const Vector2f& size) { size_ = size; }
  const Vector2f& getSize() const { return size_; }

 private:
  Vector2f center_;
  Vector2f size_;
};

class Texture {
 public:
  Texture() : id_(-1), size_(0, 0), repeated_(false) {}

  bool loadFromFile(const std::string& filename);
  bool create(unsigned int width, unsigned int height);
  Vector2u getSize() const { return size_; }
  void setRepeated(bool repeated) { repeated_ = repeated; }
  bool isRepeated() const { return repeated_; }

  int wasmId() const { return id_; }

 private:
  int id_;
  Vector2u size_;
  bool repeated_;
};

class Sprite {
 public:
  Sprite()
      : texture_(nullptr),
        textureRect_(0, 0, 0, 0),
        position_(0.0f, 0.0f),
        scale_(1.0f, 1.0f),
        color_(Color::White) {}

  explicit Sprite(const Texture& texture) : Sprite() {
    setTexture(texture, true);
  }

  void setTexture(const Texture& texture, bool resetRect = false) {
    if (resetRect || texture_ == nullptr) {
      Vector2u sz = texture.getSize();
      textureRect_ = IntRect(0, 0, static_cast<int>(sz.x),
                             static_cast<int>(sz.y));
    }
    texture_ = &texture;
  }

  void setTextureRect(const IntRect& rectangle) { textureRect_ = rectangle; }
  const IntRect& getTextureRect() const { return textureRect_; }

  void setPosition(float x, float y) { position_ = Vector2f(x, y); }
  void setPosition(const Vector2f& position) { position_ = position; }
  const Vector2f& getPosition() const { return position_; }

  void move(float offsetX, float offsetY) {
    position_.x += offsetX;
    position_.y += offsetY;
  }
  void move(const Vector2f& offset) {
    position_.x += offset.x;
    position_.y += offset.y;
  }

  void setScale(float factorX, float factorY) {
    scale_ = Vector2f(factorX, factorY);
  }
  void setScale(const Vector2f& factors) { scale_ = factors; }
  const Vector2f& getScale() const { return scale_; }

  void setColor(const Color& color) { color_ = color; }
  const Color& getColor() const { return color_; }

  FloatRect getGlobalBounds() const {
    if (texture_ == nullptr) {
      return FloatRect(position_.x, position_.y, 0.0f, 0.0f);
    }
    return FloatRect(position_.x, position_.y,
                     std::abs(static_cast<float>(textureRect_.width) * scale_.x),
                     std::abs(static_cast<float>(textureRect_.height) * scale_.y));
  }

  const Texture* getTexture() const { return texture_; }

 private:
  const Texture* texture_;
  IntRect textureRect_;
  Vector2f position_;
  Vector2f scale_;
  Color color_;
};

class Font {
 public:
  Font() : id_(-1) {}
  bool loadFromFile(const std::string& filename);
  int wasmId() const { return id_; }

 private:
  int id_;
};

class Text {
 public:
  Text()
      : font_(nullptr),
        characterSize_(30),
        fillColor_(Color::White),
        outlineColor_(Color::Black),
        outlineThickness_(0.0f),
        position_(0.0f, 0.0f) {}

  void setFont(const Font& font) { font_ = &font; }
  void setString(const std::string& string) { string_ = string; }
  void setCharacterSize(unsigned int size) { characterSize_ = size; }
  void setFillColor(const Color& color) { fillColor_ = color; }
  void setOutlineColor(const Color& color) { outlineColor_ = color; }
  void setOutlineThickness(float thickness) { outlineThickness_ = thickness; }
  void setPosition(float x, float y) { position_ = Vector2f(x, y); }
  void setPosition(const Vector2f& position) { position_ = position; }

  const Vector2f& getPosition() const { return position_; }
  const Font* getFont() const { return font_; }
  const std::string& getString() const { return string_; }
  unsigned int getCharacterSize() const { return characterSize_; }
  const Color& getFillColor() const { return fillColor_; }
  const Color& getOutlineColor() const { return outlineColor_; }
  float getOutlineThickness() const { return outlineThickness_; }

  FloatRect getGlobalBounds() const;

 private:
  const Font* font_;
  std::string string_;
  unsigned int characterSize_;
  Color fillColor_;
  Color outlineColor_;
  float outlineThickness_;
  Vector2f position_;
};

class RenderWindow {
 public:
  RenderWindow(VideoMode mode, const std::string& title);

  bool isOpen() const { return open_; }
  void close() { open_ = false; }
  void setFramerateLimit(unsigned int /*limit*/) {}

  bool pollEvent(Event& event);
  void clear(const Color& color = Color::Black);
  void draw(const Sprite& sprite);
  void draw(const Text& text);
  void display() {}

  void setView(const View& view) { currentView_ = view; }
  const View& getView() const { return currentView_; }
  const View& getDefaultView() const { return defaultView_; }
  Vector2u getSize() const { return size_; }

  Vector2f mapPixelToCoords(const Vector2i& point) const;

 private:
  Vector2u size_;
  bool open_;
  View defaultView_;
  View currentView_;
};

}  // namespace sf

#endif
