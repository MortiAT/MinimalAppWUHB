# Minimal App

This is a minimal example app with logging and writing text to the screens.
It doesn't do anything else.

## Installation

Copy the file `MinimalApp.wuhb` into `sd:/wiiu/apps`.  

## Usage

The app can be started using [Homebrew on menu](https://github.com/wiiu-env/homebrew_on_menu_plugin) or any other way of starting a homebrew app.
It can be exited from the HOME button menu.

## Building

For building you need: 
- [wut](https://github.com/devkitPro/wut)

## Building using the Dockerfile

It's possible to use a docker image for building. This way you don't need anything installed on your host system.

```
# Build docker image (only needed once)
docker buildx build -t minimal-app .

# make 
docker run -it --rm -v ${PWD}:/project minimal-app make

# make DEBUG=VERBOSE
docker run -it --rm -v ${PWD}:/project minimal-app make DEBUG=VERBOSE

# make clean
docker run -it --rm -v ${PWD}:/project minimal-app make clean
```