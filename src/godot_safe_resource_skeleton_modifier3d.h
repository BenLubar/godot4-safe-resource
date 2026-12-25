#pragma once

#include "godot_safe_resource_node3d.h"

#include <godot_cpp/classes/skeleton_modifier3d.hpp>

class GSRSkeletonModifier3D : public GSRNode3D {
	GDCLASS(GSRSkeletonModifier3D, GSRNode3D);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY_IS(bool, active, = true);
	DEFINE_PROPERTY(float, influence, = 1.0f);

	GSR_CREATE_NODE3D_WRAPPER_PARENT(SkeletonModifier3D);

protected:
	[[nodiscard]] virtual SkeletonModifier3D *_create_modifier() const = 0;
};
