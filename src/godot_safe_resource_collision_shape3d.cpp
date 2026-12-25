#include "dry.h"

#include "godot_safe_resource_collision_shape3d.h"

void GSRCollisionShape3D::_bind_methods() {
	BIND_PROPERTY_RESOURCE(Shape3D, shape);

	GSR_BIND_CREATE_NODE;
}

Node3D *GSRCollisionShape3D::_create_node_3d() const {
	CollisionShape3D *shape = memnew(CollisionShape3D);
	shape->set_shape(_shape);

	return shape;
}

void GSRCollisionShape3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);

	CollisionShape3D *node = Object::cast_to<CollisionShape3D>(p_node);
	ERR_FAIL_NULL(node);

	_shape = node->get_shape();
}
