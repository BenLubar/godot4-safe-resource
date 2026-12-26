#include "dry.h"

#include "godot_safe_resource_spring_bone_collision3d.h"

void GSRSpringBoneCollision3D::_bind_methods() {
	BIND_PROPERTY_CR(Variant::STRING, bone_name);
	BIND_PROPERTY(Variant::VECTOR3, position_offset);
	BIND_PROPERTY(Variant::QUATERNION, rotation_offset);

	GSR_BIND_CREATE_NODE;
}

GSR_CREATE_FROM_NODE_SUBCLASS(SpringBoneCollision3D,
		GSR_NODE_SUBCLASS(SpringBoneCollisionCapsule3D);
		GSR_NODE_SUBCLASS(SpringBoneCollisionPlane3D);
		GSR_NODE_SUBCLASS(SpringBoneCollisionSphere3D););

Node3D *GSRSpringBoneCollision3D::_create_node_3d() const {
	SpringBoneCollision3D *collision = _create_collision();
	ERR_FAIL_NULL_V(collision, nullptr);

	collision->set_bone_name(_bone_name);
	collision->set_position_offset(_position_offset);
	collision->set_rotation_offset(_rotation_offset);

	return collision;
}

void GSRSpringBoneCollision3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);

	SpringBoneCollision3D *node = Object::cast_to<SpringBoneCollision3D>(p_node);
	ERR_FAIL_NULL(node);

	_bone_name = node->get_bone_name();
	_position_offset = node->get_position_offset();
	_rotation_offset = node->get_rotation_offset();
}

void GSRSpringBoneCollisionCapsule3D::_bind_methods() {
	BIND_PROPERTY_ENUM(SpringBoneCollision3D::CollideMode, collide_mode);
	BIND_PROPERTY(Variant::FLOAT, radius, PROPERTY_HINT_RANGE, "0,1,0.001,or_greater,suffix:m");
	BIND_PROPERTY(Variant::FLOAT, height, PROPERTY_HINT_RANGE, "0,1,0.001,or_greater,suffix:m");
}

void GSRSpringBoneCollisionCapsule3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);

	SpringBoneCollisionCapsule3D *node = Object::cast_to<SpringBoneCollisionCapsule3D>(p_node);
	ERR_FAIL_NULL(node);

	_collide_mode = node->get_collide_mode();
	_radius = node->get_radius();
	_height = node->get_height();
}

SpringBoneCollision3D *GSRSpringBoneCollisionCapsule3D::_create_collision() const {
	SpringBoneCollisionCapsule3D *collision = memnew(SpringBoneCollisionCapsule3D);

	collision->set_collide_mode(_collide_mode);
	collision->set_radius(_radius);
	collision->set_height(_height);

	return collision;
}

void GSRSpringBoneCollisionPlane3D::_bind_methods() {
}

void GSRSpringBoneCollisionPlane3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);
}

SpringBoneCollision3D *GSRSpringBoneCollisionPlane3D::_create_collision() const {
	return memnew(SpringBoneCollisionPlane3D);
}

void GSRSpringBoneCollisionSphere3D::_bind_methods() {
	BIND_PROPERTY_ENUM(SpringBoneCollision3D::CollideMode, collide_mode);
	BIND_PROPERTY(Variant::FLOAT, radius, PROPERTY_HINT_RANGE, "0,1,0.001,or_greater,suffix:m");
}

void GSRSpringBoneCollisionSphere3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);

	SpringBoneCollisionSphere3D *node = Object::cast_to<SpringBoneCollisionSphere3D>(p_node);
	ERR_FAIL_NULL(node);

	_collide_mode = node->get_collide_mode();
	_radius = node->get_radius();
}

SpringBoneCollision3D *GSRSpringBoneCollisionSphere3D::_create_collision() const {
	SpringBoneCollisionSphere3D *collision = memnew(SpringBoneCollisionSphere3D);

	collision->set_collide_mode(_collide_mode);
	collision->set_radius(_radius);

	return collision;
}
