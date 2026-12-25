#pragma once

#include "godot_safe_resource_internals.h" // IWYU pragma: export

class GSRNode3D : public Resource {
	GDCLASS(GSRNode3D, Resource);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY_CR(StringName, node_name);
	DEFINE_PROPERTY(Transform3D, transform);
	DEFINE_PROPERTY_IS(bool, visible, = true);

	[[nodiscard]] Node3D *create_node_3d() const;

protected:
	[[nodiscard]] virtual Node3D *_create_node_3d() const;
	virtual void _set_from_node_3d(Node3D *p_node);
};
