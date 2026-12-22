#pragma once

#include <utility>
#include <SDL3/SDL.h>
#include <SDL3_layer.h>

namespace sdl {
  [[noreturn]] void throw_error(const char *origin);

  class Init {
  public:
    inline Init(SDL_InitFlags flags) {
      if (!SDL_Init(flags)) {
        sdl::throw_error("SDL_Init");
      }
    }
    inline ~Init() { SDL_Quit(); }
  private:
    Init(Init &&) = delete;
    Init(const Init &) = delete;
    Init &operator=(Init &&) = delete;
    Init &operator=(const Init &) = delete;
  };

  class Properties {
  public:
    inline Properties() {
      if ((raw_ = SDL_CreateProperties()) == 0) {
        sdl::throw_error("SDL_CreateProperties");
      }
    }
    inline ~Properties() {
      if (raw_ != 0) SDL_DestroyProperties(raw_);
    }
    inline Properties(Properties &&other)
      : raw_(std::exchange(other.raw_, 0)) {}
    inline Properties &operator=(Properties &&other) {
      if (other.raw_ != raw_) {
        if (raw_ != 0) SDL_DestroyProperties(raw_);
        raw_ = std::exchange(other.raw_, 0);
      }
      return *this;
    }
    inline Properties &set_number(const char *name, Sint64 value) {
      if (!SDL_SetNumberProperty(raw_, name, value)) {
        sdl::throw_error("SDL_SetNumberProperty");
      }
      return *this;
    }
    inline Properties &set_boolean(const char *name, bool value) {
      if (!SDL_SetBooleanProperty(raw_, name, value)) {
        sdl::throw_error("SDL_SetBooleanProperty");
      }
      return *this;
    }
    constexpr operator SDL_PropertiesID() const { return raw_; }
  private:
    SDL_PropertiesID raw_;
    Properties(const Properties &) = delete;
    Properties &operator=(const Properties &) = delete;
  };

  class Renderer {
  public:
    inline Renderer(SDL_Window *window, const char *name) {
      if ((raw_ = SDL_CreateRenderer(window, name)) == nullptr) {
        sdl::throw_error("LYR_CreateRenderer");
      }
    }
    inline ~Renderer() {
      if (raw_ != nullptr) SDL_DestroyRenderer(raw_);
    } 
    inline Renderer(Renderer &&other)
      : raw_(std::exchange(other.raw_, nullptr)) {}
    inline Renderer &operator=(Renderer &&other) {
      if (other.raw_ != raw_) {
        if (raw_ != nullptr) SDL_DestroyRenderer(raw_);
        raw_ = std::exchange(other.raw_, nullptr);
      }
      return *this;
    }
    constexpr operator SDL_Renderer *() { return raw_; }
  private:
    SDL_Renderer *raw_;
    Renderer(const Renderer &) = delete;
    Renderer &operator=(const Renderer &) = delete;
  };

  class Surface {
  public:
    inline Surface(const char *path) {
      if ((raw_ = SDL_LoadPNG(path)) == nullptr) {
        sdl::throw_error("SDL_LoadPNG");
      }
    }
    inline ~Surface() {
      if (raw_ != nullptr) SDL_DestroySurface(raw_);
    } 
    inline Surface(Surface &&other)
      : raw_(std::exchange(other.raw_, nullptr)) {}
    inline Surface &operator=(Surface &&other) {
      if (other.raw_ != raw_) {
        if (raw_ != nullptr) SDL_DestroySurface(raw_);
        raw_ = std::exchange(other.raw_, nullptr);
      }
      return *this;
    }
    constexpr operator SDL_Surface *() { return raw_; }
  private:
    SDL_Surface *raw_;
    Surface(const Surface &) = delete;
    Surface &operator=(const Surface &) = delete;
  };

  class Texture {
  public:
    inline Texture(SDL_Renderer *renderer, SDL_Surface *surface) {
      if ((raw_ = SDL_CreateTextureFromSurface(renderer, surface)) == nullptr) {
        sdl::throw_error("SDL_CreateTextureFromSurface");
      }
    }
    inline Texture(SDL_Renderer *renderer, sdl::Surface &surface)
      : Texture(renderer, static_cast<SDL_Surface *>(surface)) {}
    inline ~Texture() {
      if (raw_ != nullptr) SDL_DestroyTexture(raw_);
    } 
    inline Texture(Texture &&other)
      : raw_(std::exchange(other.raw_, nullptr)) {}
    inline Texture &operator=(Texture &&other) {
      if (other.raw_ != raw_) {
        if (raw_ != nullptr) SDL_DestroyTexture(raw_);
        raw_ = std::exchange(other.raw_, nullptr);
      }
      return *this;
    }
    constexpr operator SDL_Texture *() { return raw_; }
  private:
    SDL_Texture *raw_;
    Texture(const Texture &) = delete;
    Texture &operator=(const Texture &) = delete;
  };

  template <typename Action>
  struct Timer {
  public:
    inline Timer(Uint32 interval, Action &&action): action_(action) {
      if ((raw_ = SDL_AddTimer(interval, callback, this)) == 0) {
        sdl::throw_error("SDL_AddTimer");
      }
    }
    inline ~Timer() { SDL_RemoveTimer(raw_); }
  private:
    Action action_;
    SDL_TimerID raw_;

    Timer(Timer &&) = delete;
    Timer(const Timer &) = delete;
    Timer &operator=(Timer &&) = delete;
    Timer &operator=(const Timer &) = delete;

    static Uint32 SDLCALL callback(void *userdata, SDL_TimerID timerID, Uint32 interval) {
      return reinterpret_cast<Timer *>(userdata)->action_();
    }
  };
};

namespace lyr {
  /** SDL_layer library initialization guard. */
  class Init {
  public:
    /** Initializes the SDL_layer library. */
    inline Init() {
      if (!LYR_Init()) sdl::throw_error("LYR_Init");
    }
    /** Deinitializes the SDL_layer library. */
    inline ~Init() { LYR_Quit(); }
  private:
    Init(Init &&) = delete;
    Init(const Init &) = delete;
    Init &operator=(Init &&) = delete;
    Init &operator=(const Init &) = delete;
  };

  class Window {
  public:
    inline Window(SDL_PropertiesID properties) {
      if ((raw_ = LYR_CreateWindow(properties)) == nullptr) {
        sdl::throw_error("LYR_CreateWindow");
      }
    }
    inline Window(const sdl::Properties &properties)
      : Window(static_cast<SDL_PropertiesID>(properties)) {}
    inline ~Window() {
      if (raw_ != nullptr) SDL_DestroyWindow(raw_);
    } 
    inline Window(Window &&other)
      : raw_(std::exchange(other.raw_, nullptr)) {}
    inline Window &operator=(Window &&other) {
      if (other.raw_ != raw_) {
        if (raw_ != nullptr) SDL_DestroyWindow(raw_);
        raw_ = std::exchange(other.raw_, nullptr);
      }
      return *this;
    }
    constexpr operator SDL_Window *() { return raw_; }
  private:
    SDL_Window *raw_;
    Window(const Window &) = delete;
    Window &operator=(const Window &) = delete;
  };
};
