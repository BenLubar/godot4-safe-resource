#pragma once

#include "godot_safe_resource_node3d.h"

#include <godot_cpp/classes/skeleton3d.hpp>

class GSRSkeleton3DBone : public godot::Resource {
	GDCLASS(GSRSkeleton3DBone, godot::Resource);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY_CR(String, bone_name);
	DEFINE_PROPERTY_CR(String, parent);
	DEFINE_PROPERTY(Transform3D, rest);
};

class GSRSkeleton3D : public GSRNode3D {
	GDCLASS(GSRSkeleton3D, GSRNode3D);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY_REF_ARRAY(GSRSkeleton3DBone, bones);

	GSR_CREATE_NODE3D_WRAPPER(Skeleton3D);
};
