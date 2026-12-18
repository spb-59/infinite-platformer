#include "SFML/Graphics.hpp"

#include <emscripten.h>

#include <cstdint>
#include <deque>
#include <fstream>
#include <iostream>
#include <vector>

namespace sf {

const Color Color::Black(0, 0, 0, 255);
const Color Color::White(255, 255, 255, 255);
const Color Color::Red(255, 0, 0, 255);
const Color Color::Green(0, 255, 0, 255);
const Color Color::Blue(0, 0, 255, 255);
const Color Color::Yellow(255, 255, 0, 255);
const Color Color::Cyan(0, 255, 255, 255);
const Color Color::Transparent(0, 0, 0, 0);

namespace {
bool g_keyState[Keyboard::KeyCount] = {};
bool g_mouseState[Mouse::ButtonCount] = {};
Vector2i g_mousePos(0, 0);
std::deque<Event> g_events;
int g_nextTextureId = 1;
int g_nextFontId = 1;

uint32_t readBigEndianU32(const unsigned char* p) {
  return (static_cast<uint32_t>(p[0]) << 24) |
         (static_cast<uint32_t>(p[1]) << 16) |
         (static_cast<uint32_t>(p[2]) << 8) |
         static_cast<uint32_t>(p[3]);
}
}  // namespace

// JS Bridge Functions
EM_JS(void, wasm_init_window, (int width, int height, const char* titlePtr), {
  const title = UTF8ToString(titlePtr);
  document.title = title;
  const canvas = document.getElementById('canvas');
  if (!canvas) return;
  canvas.width = width;
  canvas.height = height;
  const ctx = canvas.getContext('2d');
  window._sfmlCtx = ctx;
  window._sfmlTextures = window._sfmlTextures || {};
  window._sfmlTintedCache = window._sfmlTintedCache || {};
  window._sfmlFonts = window._sfmlFonts || {};

  const statusEl = document.getElementById('status');
  if (statusEl) {
    statusEl.style.display = 'none';
  }

  if (window._sfmlListenersInstalled) return;
  window._sfmlListenersInstalled = true;

  const mapKeyCode = (e) => {
    switch (e.code) {
      case 'ArrowUp': return 9;     // Up
      case 'ArrowDown': return 10;  // Down
      case 'ArrowLeft': return 7;   // Left
      case 'ArrowRight': return 8;  // Right
      case 'KeyW': return 3;        // W
      case 'KeyA': return 0;        // A
      case 'KeyD': return 1;        // D
      case 'KeyM': return 2;        // M
      case 'Space': return 5;       // Space
      case 'Backspace': return 6;   // BackSpace
      case 'Escape': return 4;      // Escape
      default: break;
    }
    switch (e.key) {
      case 'ArrowUp': return 9;
      case 'ArrowDown': return 10;
      case 'ArrowLeft': return 7;
      case 'ArrowRight': return 8;
      case 'w': case 'W': return 3;
      case 'a': case 'A': return 0;
      case 'd': case 'D': return 1;
      case 'm': case 'M': return 2;
      case ' ': return 5;
      case 'Backspace': return 6;
      case 'Escape': return 4;
      default: return -1;
    }
  };

  const toCanvasCoords = (e) => {
    const rect = canvas.getBoundingClientRect();
    if (!rect.width || !rect.height) return { x: 0, y: 0 };
    return {
      x: Math.round((e.clientX - rect.left) * (canvas.width / rect.width)),
      y: Math.round((e.clientY - rect.top) * (canvas.height / rect.height)),
    };
  };

  window.addEventListener('keydown', (e) => {
    const code = mapKeyCode(e);
    if (e.code === 'Space' || e.code === 'ArrowUp' || e.code === 'ArrowDown' ||
        e.code === 'ArrowLeft' || e.code === 'ArrowRight' ||
        e.code === 'Backspace') {
      e.preventDefault();
    }
    if (code >= 0) {
      _sfml_on_key(code, 1, e.repeat ? 1 : 0);
    }
  });

  window.addEventListener('keyup', (e) => {
    const code = mapKeyCode(e);
    if (code >= 0) {
      _sfml_on_key(code, 0, 0);
    }
  });

  window.addEventListener('blur', () => {
    _sfml_on_blur();
  });

  canvas.addEventListener('mousemove', (e) => {
    const p = toCanvasCoords(e);
    _sfml_on_mouse_move(p.x, p.y);
  });

  canvas.addEventListener('mousedown', (e) => {
    canvas.focus();
    const p = toCanvasCoords(e);
    _sfml_on_mouse_move(p.x, p.y);
    _sfml_on_mouse_button(e.button, 1, p.x, p.y);
  });

  canvas.addEventListener('mouseup', (e) => {
    const p = toCanvasCoords(e);
    _sfml_on_mouse_move(p.x, p.y);
    _sfml_on_mouse_button(e.button, 0, p.x, p.y);
  });

  canvas.addEventListener('contextmenu', (e) => e.preventDefault());
});

EM_JS(void, wasm_register_texture, (int id, const unsigned char* ptr, int len), {
  window._sfmlTextures = window._sfmlTextures || {};
  let binary = "";
  const chunkSize = 8192;
  for (let i = 0; i < len; i += chunkSize) {
    const end = Math.min(i + chunkSize, len);
    binary += String.fromCharCode.apply(null, HEAPU8.subarray(ptr + i, ptr + end));
  }
  const img = new Image();
  const entry = { img: img, ready: false };
  img.onload = () => {
    entry.ready = true;
  };
  img.src = 'data:image/png;base64,' + btoa(binary);
  window._sfmlTextures[id] = entry;
});

EM_JS(void, wasm_create_empty_texture, (int id, int w, int h), {
  window._sfmlTextures = window._sfmlTextures || {};
  const off = document.createElement('canvas');
  off.width = Math.max(1, w);
  off.height = Math.max(1, h);
  window._sfmlTextures[id] = { img: off, ready: true };
});

EM_JS(void, wasm_register_font, (int id, const unsigned char* ptr, int len), {
  window._sfmlFonts = window._sfmlFonts || {};
  const copy = HEAPU8.slice(ptr, ptr + len);
  const family = 'sfml_font_' + id;
  const entry = { family: family, ready: false };
  try {
    const face = new FontFace(family, copy.buffer);
    document.fonts.add(face);
    face.load().then(() => {
      entry.ready = true;
    }).catch(() => {});
  } catch (e) {}
  window._sfmlFonts[id] = entry;
});

EM_JS(void, wasm_clear, (int r, int g, int b, int a), {
  const ctx = window._sfmlCtx;
  if (!ctx) return;
  const canvas = ctx.canvas;
  ctx.setTransform(1, 0, 0, 1, 0, 0);
  ctx.fillStyle = `rgba(${r},${g},${b},${a / 255})`;
  ctx.fillRect(0, 0, canvas.width, canvas.height);
});

EM_JS(void, wasm_draw_sprite,
      (int texId, int repeated, int rectLeft, int rectTop, int rectWidth,
       int rectHeight, float posX, float posY, float scaleX, float scaleY,
       int r, int g, int b, int a, float viewCenterX, float viewCenterY,
       float viewW, float viewH, int winW, int winH), {
  const ctx = window._sfmlCtx;
  if (!ctx || !window._sfmlTextures) return;
  const entry = window._sfmlTextures[texId];
  if (!entry || !entry.ready) return;
  if (rectWidth === 0 || rectHeight === 0 || scaleX === 0 || scaleY === 0) return;

  let source = entry.img;
  if (r !== 255 || g !== 255 || b !== 255 || a !== 255) {
    const key = `${texId}_${r}_${g}_${b}_${a}`;
    let cached = window._sfmlTintedCache[key];
    if (!cached) {
      const off = document.createElement('canvas');
      off.width = source.width || source.naturalWidth || 1;
      off.height = source.height || source.naturalHeight || 1;
      const octx = off.getContext('2d');
      octx.drawImage(source, 0, 0);
      octx.globalCompositeOperation = 'multiply';
      octx.fillStyle = `rgb(${r},${g},${b})`;
      octx.fillRect(0, 0, off.width, off.height);
      octx.globalCompositeOperation = 'destination-in';
      octx.drawImage(source, 0, 0);
      octx.globalCompositeOperation = 'source-over';
      cached = off;
      window._sfmlTintedCache[key] = cached;
    }
    source = cached;
  }

  const vsx = winW / viewW;
  const vsy = winH / viewH;
  const vx = viewCenterX - viewW * 0.5;
  const vy = viewCenterY - viewH * 0.5;

  ctx.save();
  ctx.setTransform(vsx, 0, 0, vsy, -vx * vsx, -vy * vsy);
  ctx.imageSmoothingEnabled = false;
  if (a < 255) {
    ctx.globalAlpha = a / 255;
  }

  if (repeated) {
    const pattern = ctx.createPattern(source, 'repeat');
    if (pattern) {
      ctx.translate(posX, posY);
      ctx.scale(scaleX, scaleY);
      ctx.translate(-rectLeft, -rectTop);
      ctx.fillStyle = pattern;
      ctx.fillRect(rectLeft, rectTop, rectWidth, rectHeight);
    }
  } else {
    ctx.drawImage(source, rectLeft, rectTop, rectWidth, rectHeight, posX, posY,
                  rectWidth * scaleX, rectHeight * scaleY);
  }
  ctx.restore();
});

EM_JS(void, wasm_draw_text,
      (int fontId, const char* strPtr, int charSize, float posX, float posY,
       int r, int g, int b, int a, int outR, int outG, int outB, int outA,
       float outlineThickness, float viewCenterX, float viewCenterY,
       float viewW, float viewH, int winW, int winH), {
  const ctx = window._sfmlCtx;
  if (!ctx) return;
  const text = UTF8ToString(strPtr);
  if (!text) return;

  const fontEntry = window._sfmlFonts && window._sfmlFonts[fontId];
  const family = fontEntry ? fontEntry.family : 'monospace';

  const vsx = winW / viewW;
  const vsy = winH / viewH;
  const vx = viewCenterX - viewW * 0.5;
  const vy = viewCenterY - viewH * 0.5;

  ctx.save();
  ctx.setTransform(vsx, 0, 0, vsy, -vx * vsx, -vy * vsy);
  ctx.font = `${charSize}px "${family}", monospace`;
  ctx.textBaseline = 'top';
  ctx.textAlign = 'left';

  if (outlineThickness > 0) {
    ctx.lineJoin = 'round';
    ctx.lineWidth = outlineThickness * 2;
    ctx.strokeStyle = `rgba(${outR},${outG},${outB},${outA / 255})`;
    ctx.strokeText(text, posX, posY);
  }
  ctx.fillStyle = `rgba(${r},${g},${b},${a / 255})`;
  ctx.fillText(text, posX, posY);
  ctx.restore();
});

EM_JS(float, wasm_measure_text_width,
      (int fontId, const char* strPtr, int charSize), {
  const ctx = window._sfmlCtx;
  if (!ctx) return 0;
  const text = UTF8ToString(strPtr);
  if (!text) return 0;
  const fontEntry = window._sfmlFonts && window._sfmlFonts[fontId];
  const family = fontEntry ? fontEntry.family : 'monospace';
  ctx.save();
  ctx.font = `${charSize}px "${family}", monospace`;
  const w = ctx.measureText(text).width;
  ctx.restore();
  return w;
});

extern "C" {
EMSCRIPTEN_KEEPALIVE void sfml_on_key(int code, int pressed, int repeat) {
  if (code < 0 || code >= Keyboard::KeyCount) return;
  g_keyState[code] = (pressed != 0);
  if (pressed && repeat) return;

  Event ev;
  ev.type = pressed ? Event::KeyPressed : Event::KeyReleased;
  ev.key.code = static_cast<Keyboard::Key>(code);
  g_events.push_back(ev);
}

EMSCRIPTEN_KEEPALIVE void sfml_on_mouse_move(int x, int y) {
  g_mousePos = Vector2i(x, y);
}

EMSCRIPTEN_KEEPALIVE void sfml_on_mouse_button(int button, int pressed, int x,
                                               int y) {
  if (button < 0 || button >= Mouse::ButtonCount) return;
  g_mousePos = Vector2i(x, y);
  g_mouseState[button] = (pressed != 0);

  Event ev;
  ev.type = pressed ? Event::MouseButtonPressed : Event::MouseButtonReleased;
  ev.mouseButton.button = static_cast<Mouse::Button>(button);
  ev.mouseButton.x = x;
  ev.mouseButton.y = y;
  g_events.push_back(ev);
}

EMSCRIPTEN_KEEPALIVE void sfml_on_blur() {
  for (int i = 0; i < Keyboard::KeyCount; ++i) {
    g_keyState[i] = false;
  }
  for (int i = 0; i < Mouse::ButtonCount; ++i) {
    g_mouseState[i] = false;
  }
}
}  // extern "C"

Clock::Clock() : startMs_(emscripten_get_now()) {}

Time Clock::getElapsedTime() const {
  return Time((emscripten_get_now() - startMs_) / 1000.0);
}

Time Clock::restart() {
  double now = emscripten_get_now();
  Time elapsed((now - startMs_) / 1000.0);
  startMs_ = now;
  return elapsed;
}

bool Keyboard::isKeyPressed(Key key) {
  if (key < 0 || key >= KeyCount) return false;
  return g_keyState[key];
}

bool Mouse::isButtonPressed(Button button) {
  if (button < 0 || button >= ButtonCount) return false;
  return g_mouseState[button];
}

Vector2i Mouse::getPosition(const RenderWindow& /*relativeTo*/) {
  return g_mousePos;
}

bool Texture::loadFromFile(const std::string& filename) {
  std::ifstream file(filename, std::ios::binary | std::ios::ate);
  if (!file.is_open()) {
    std::cerr << "Failed to load image \"" << filename << "\"" << std::endl;
    return false;
  }

  std::streamsize size = file.tellg();
  if (size <= 24) {
    return false;
  }
  file.seekg(0, std::ios::beg);

  std::vector<unsigned char> buffer(static_cast<size_t>(size));
  if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
    return false;
  }

  // Parse PNG IHDR width & height synchronously so getGlobalBounds() is exact.
  const unsigned char pngSig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
  for (int i = 0; i < 8; ++i) {
    if (buffer[i] != pngSig[i]) {
      std::cerr << "Unsupported image format: " << filename << std::endl;
      return false;
    }
  }

  uint32_t w = readBigEndianU32(&buffer[16]);
  uint32_t h = readBigEndianU32(&buffer[20]);
  size_ = Vector2u(w, h);
  id_ = g_nextTextureId++;
  wasm_register_texture(id_, buffer.data(), static_cast<int>(buffer.size()));
  return true;
}

bool Texture::create(unsigned int width, unsigned int height) {
  size_ = Vector2u(width, height);
  id_ = g_nextTextureId++;
  wasm_create_empty_texture(id_, static_cast<int>(width),
                            static_cast<int>(height));
  return true;
}

bool Font::loadFromFile(const std::string& filename) {
  std::ifstream file(filename, std::ios::binary | std::ios::ate);
  if (!file.is_open()) {
    std::cerr << "Failed to load font \"" << filename << "\"" << std::endl;
    return false;
  }
  std::streamsize size = file.tellg();
  if (size <= 0) return false;
  file.seekg(0, std::ios::beg);

  std::vector<unsigned char> buffer(static_cast<size_t>(size));
  if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
    return false;
  }

  id_ = g_nextFontId++;
  wasm_register_font(id_, buffer.data(), static_cast<int>(buffer.size()));
  return true;
}

FloatRect Text::getGlobalBounds() const {
  if (string_.empty()) {
    return FloatRect(position_.x, position_.y, 0.0f, 0.0f);
  }
  int fontId = font_ ? font_->wasmId() : -1;
  float width = wasm_measure_text_width(fontId, string_.c_str(),
                                        static_cast<int>(characterSize_));
  float height = static_cast<float>(characterSize_) * 1.15f;
  return FloatRect(position_.x, position_.y, width, height);
}

RenderWindow::RenderWindow(VideoMode mode, const std::string& title)
    : size_(mode.width, mode.height),
      open_(true),
      defaultView_(FloatRect(0.0f, 0.0f, static_cast<float>(mode.width),
                             static_cast<float>(mode.height))),
      currentView_(defaultView_) {
  wasm_init_window(static_cast<int>(mode.width), static_cast<int>(mode.height),
                   title.c_str());
}

bool RenderWindow::pollEvent(Event& event) {
  if (g_events.empty()) {
    return false;
  }
  event = g_events.front();
  g_events.pop_front();
  return true;
}

void RenderWindow::clear(const Color& color) {
  wasm_clear(color.r, color.g, color.b, color.a);
}

void RenderWindow::draw(const Sprite& sprite) {
  const Texture* tex = sprite.getTexture();
  if (tex == nullptr || tex->wasmId() < 0) return;

  const IntRect& rect = sprite.getTextureRect();
  const Vector2f& pos = sprite.getPosition();
  const Vector2f& scale = sprite.getScale();
  const Color& col = sprite.getColor();
  const Vector2f& vc = currentView_.getCenter();
  const Vector2f& vs = currentView_.getSize();

  wasm_draw_sprite(tex->wasmId(), tex->isRepeated() ? 1 : 0, rect.left,
                   rect.top, rect.width, rect.height, pos.x, pos.y, scale.x,
                   scale.y, col.r, col.g, col.b, col.a, vc.x, vc.y, vs.x, vs.y,
                   static_cast<int>(size_.x), static_cast<int>(size_.y));
}

void RenderWindow::draw(const Text& text) {
  const Font* font = text.getFont();
  int fontId = font ? font->wasmId() : -1;
  const Color& fc = text.getFillColor();
  const Color& oc = text.getOutlineColor();
  const Vector2f& pos = text.getPosition();
  const Vector2f& vc = currentView_.getCenter();
  const Vector2f& vs = currentView_.getSize();

  wasm_draw_text(fontId, text.getString().c_str(),
                 static_cast<int>(text.getCharacterSize()), pos.x, pos.y, fc.r,
                 fc.g, fc.b, fc.a, oc.r, oc.g, oc.b, oc.a,
                 text.getOutlineThickness(), vc.x, vc.y, vs.x, vs.y,
                 static_cast<int>(size_.x), static_cast<int>(size_.y));
}

Vector2f RenderWindow::mapPixelToCoords(const Vector2i& point) const {
  if (size_.x == 0 || size_.y == 0) {
    return Vector2f(static_cast<float>(point.x), static_cast<float>(point.y));
  }
  const Vector2f& vc = currentView_.getCenter();
  const Vector2f& vs = currentView_.getSize();
  float nx = static_cast<float>(point.x) / static_cast<float>(size_.x);
  float ny = static_cast<float>(point.y) / static_cast<float>(size_.y);
  return Vector2f((vc.x - vs.x * 0.5f) + nx * vs.x,
                  (vc.y - vs.y * 0.5f) + ny * vs.y);
}

}  // namespace sf
