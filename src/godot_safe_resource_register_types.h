#pragma once

#include <godot_cpp/godot.hpp>

void initialize_safe_resource_module(godot::ModuleInitializationLevel p_level);
void uninitialize_safe_resource_module(godot::ModuleInitializationLevel p_level);
