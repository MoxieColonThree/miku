// hi i didnt make the original version of this, my friend did
// yea thats all
// - mox

#include "sdl.hpp"
#include <iostream>
#include <thread>

#include <cmath>
#include <ctime>
#include <cstdlib>

int miku() {  
  sdl::Init sdl_init{SDL_INIT_VIDEO};
  lyr::Init lyr_init;

  lyr::Window window{
    sdl::Properties()
    .set_number(LYR_PROP_WINDOW_CREATE_LAYER_NUMBER, LYR_LAYER_OVERLAY)
    .set_number(LYR_PROP_WINDOW_CREATE_ANCHOR_NUMBER,
      LYR_ANCHOR_TOP | LYR_ANCHOR_BOTTOM | LYR_ANCHOR_LEFT | LYR_ANCHOR_RIGHT)
      .set_boolean(LYR_PROP_WINDOW_CREATE_IGNORE_POINTER_BOOLEAN, true)
      .set_boolean(SDL_PROP_WINDOW_CREATE_TRANSPARENT_BOOLEAN, true)
    };
    sdl::Renderer renderer{window, "gpu,software"};
    
    // lets hardcode the img path cause laziness. youre not welcome
    // yes youll need to copy the image to this path or edit the code yourself iggg
    // - mox
    sdl::Texture texture{renderer, sdl::Surface("/opt/miku/miku.png")};

    SDL_FRect source, target;
    if (!SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND)) {
      sdl::throw_error("SDL_SetTextureBlendMode");
    }
    if (!SDL_GetTextureSize(texture, &source.w, &source.h)) {
      sdl::throw_error("SDL_GetTextureSize");
    }
    source.x = source.y = 0;
    target.w = source.w;
    target.h = source.h;
    target.x = 0;
    target.y = -source.h;
    
    srand(time(nullptr));
    
    auto animate_state = false;
    auto animate_start = (Uint64)0;
    auto animate_event = SDL_RegisterEvents(1);
    auto animate_whole = 5.0;
    auto animate_scale = 1.0 / static_cast<double>(SDL_GetPerformanceFrequency()) / animate_whole;
    
    const auto move = [&](float time) -> float {
      const float t = time < 0.5f
      ? 0.5f * (1.0f - std::pow(1.0f - time * 2.0f, 3.0f))
      : 0.5f + 0.5f * std::pow((time - 0.5f) * 2.0f, 3.0f);
      return -target.h + std::sin(t * 2.0f * M_PI) * target.h / 2.0f;
    };
    
    const auto paint = [&] {
      int width;
      if (!SDL_GetCurrentRenderOutputSize(renderer, &width, nullptr)) {
        sdl::throw_error("SDL_GetCurrentRenderOutputSize");
      }
      target.x = float(width) / 2.0 - float(target.w) / 2.0;
      if (animate_state) {
        auto time = animate_scale * static_cast<double>(
          SDL_GetPerformanceCounter() - animate_start
        );
        if (time < 0.0) time = 0.0;
        if (time > 1.0) {
          time = 1.0;
          animate_state = false;
        }
        target.y = move(static_cast<float>(time));
      } else {
        target.y = -target.h;
      }
      
      if (!SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0)) {
        sdl::throw_error("SDL_SetRenderDrawColor");
      }
      if (!SDL_RenderClear(renderer)) {
        sdl::throw_error("SDL_RenderClear");
      }
      if (!SDL_RenderTextureRotated(
        renderer,
        texture,
        &source,
      &target,
      0.0, nullptr,
      SDL_FLIP_VERTICAL
    )) {
      sdl::throw_error("SDL_RenderTexture");
    }
    if (!SDL_RenderPresent(renderer)) {
      sdl::throw_error("SDL_RenderPresent");
    }
  };
  
  const auto handle = [&](const SDL_Event &event) -> bool {
    switch (event.type) {
      case SDL_EVENT_QUIT:
      return false;
      case SDL_EVENT_WINDOW_RESIZED:
      paint();
      break;
      default:
      if (event.type == animate_event) {
        animate_state = true;
        animate_start = SDL_GetPerformanceCounter();
        paint();
        }
        break;
      }
    return true;
  };
  
  sdl::Timer timer(1000, [&] {
    SDL_Event event = {};
    event.type = animate_event;
    SDL_PushEvent(&event);
    return 120000 /* 2 min */ + (rand() % 600000) /* 10 min */;
  });
  
  SDL_Event event;
  paint();
  for (;;) {
    if (animate_state) {
      while (SDL_PollEvent(&event)) {
        if (!handle(event)) return 0;
      }
      paint();
    } else {
      if (!SDL_WaitEvent(&event)) {
        sdl::throw_error("SDL_WaitEvent");
      }
      do {
        if (!handle(event)) return 0;
      } while (SDL_PollEvent(&event));
    }
  }
}

int main(int argc, char* argv[]) {
  int amnt;
  if(argv[1]) {
    amnt = std::stoi(argv[1]);
  } else {
    std::cout << "Input number of desired mikus: ";
    std::cin >> amnt;
  }

  for(int i = 0; i < amnt; i++){
    std::thread t(miku);
    std::cout << "started thread no. ";
    std::cout << i;
    std::cout << "\n";
    // this delay is required so layer init doesnt fail
    std::this_thread::sleep_for(std::chrono::seconds(i + 1));
    if(i != amnt -1) {
    t.detach();
    } else {
      // put it to eep for an ungodly amount of time so it doesnt segfault
      std::this_thread::sleep_for(std::chrono::seconds(99999999));
    }
  }
}