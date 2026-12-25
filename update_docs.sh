#!/bin/bash -e

mkdir -p .cache
test -e godot-cpp || git clone https://github.com/godotengine/godot-cpp.git
test -e godot4-cpp-ext || git clone https://github.com/BenLubar/godot4-cpp-ext.git

SCONS_CACHE=.cache/docs scons api_version=4.8

cd project

godot --headless --import
godot --headless --doctool .. --gdextension-docs
