#pragma once

#include "godot_safe_resource_node3d.h"

#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/shape3d.hpp>

class GSRCollisionShape3D : public GSRNode3D {
	GDCLASS(GSRCollisionShape3D, GSRNode3D);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY_REF(Shape3D, shape);

	GSR_CREATE_NODE3D_WRAPPER(CollisionShape3D);
};
