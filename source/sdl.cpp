#include "sdl.hpp"

#include <sstream>
#include <stdexcept>

/** Throws the current SDL error as an exception. */
[[noreturn]] void sdl::throw_error(const char *origin) {
  throw std::runtime_error(
    (std::stringstream()
      << origin
      << "() failed: "
      << SDL_GetError())
    .str()
  );
}
