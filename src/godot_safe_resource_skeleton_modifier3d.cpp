#include "dry.h"

#include "godot_safe_resource_skeleton_modifier3d.h"

#include "godot_safe_resource_look_at_modifier3d.h"
#include "godot_safe_resource_spring_bone_simulator3d.h"

void GSRSkeletonModifier3D::_bind_methods() {
	BIND_PROPERTY_IS(Variant::BOOL, active);
	BIND_PROPERTY(Variant::FLOAT, influence);

	GSR_BIND_CREATE_NODE;
}

GSR_CREATE_FROM_NODE_SUBCLASS(SkeletonModifier3D,
		GSR_NODE_SUBCLASS(LookAtModifier3D);
		GSR_NODE_SUBCLASS(SpringBoneSimulator3D););

Node3D *GSRSkeletonModifier3D::_create_node_3d() const {
	SkeletonModifier3D *modifier = _create_modifier();
	ERR_FAIL_NULL_V(modifier, nullptr);

	modifier->set_active(_active);
	modifier->set_influence(_influence);

	return modifier;
}

void GSRSkeletonModifier3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);

	SkeletonModifier3D *node = Object::cast_to<SkeletonModifier3D>(p_node);
	ERR_FAIL_NULL(node);

	_active = node->is_active();
	_influence = node->get_influence();
}
