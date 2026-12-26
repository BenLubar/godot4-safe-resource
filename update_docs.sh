#!/bin/bash -e

GODOT=godot
if command -v godot-latest >/dev/null 2>&1; then
	GODOT=godot-latest
fi
if command -v godot-dev >/dev/null 2>&1; then
	GODOT=godot-dev
fi
$GODOT --headless --dump-extension-api

mkdir -p .cache
test -e godot-cpp || git clone https://github.com/godotengine/godot-cpp.git
test -e godot4-cpp-ext || git clone https://github.com/BenLubar/godot4-cpp-ext.git

SCONS_CACHE=.cache/docs scons custom_api_file=extension_api.json generate_bindings=yes no_pch=yes

cd project

$GODOT --headless --import
$GODOT --headless --doctool .. --gdextension-docs
