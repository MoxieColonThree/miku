# Miku
## She's hiding in your kernel!
note: i didn't make the original version of this. yea. but i was told to publish it on my github soooo here u go have funnn

small linux program that gives you a randomized miku jumpscare!!! she pops up on your screen every now and then

what purpose does this have? i dunno its funny lmfao

uses sdl3 and a custom wayland layer-shell implementation.

## run instructions
running miku in a terminal with no arguments will give you a prompt asking you how many mikus you want to run.
by specifying a number, eg. `./miku 3`, the prompt will be bypassed and miku will launch as many instances as defined by the launch argument.
this can also be used to run miku without a terminal, for example with a desktop entry.

## WHY IS THERE CODE??? MAKE A FUCKING .EXE FILE AND GIVE IT TO ME.
uhhhhh nope youll need to compile yourself

or if you're on arch you can use the [pkgbuild](https://github.com/MoxieColonThree/miku/raw/refs/heads/main/PKGBUILD) or install the package from the [newest releases](https://github.com/MoxieColonThree/miku/releases) but you'll still need to install the [sdl-layer pkgbuild](https://github.com/spj02/SDL_layer_pkg) beforehand

make sure you have the meson build system and cmake installed.

you also need to compile and install [sdl-layer](https://github.com/spj02/SDL_layer). arch users can use the [PKGBUILD](https://github.com/spj02/SDL_layer_pkg).

clone the repo and run the following commands in the root directory:

`meson setup build`

`cd build`

`meson compile`

miku is now ready! just make sure to copy the image file (miku.png) located in assets to /opt/miku.
you can now run as many mikus as you want either in terminal windows or by running the desktop entry located in assets!
