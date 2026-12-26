#include "dry.h"

#include "godot_safe_resource_spring_bone_simulator3d.h"

void GSRSpringBoneSimulator3DJoint::_bind_methods() {
	BIND_PROPERTY_ENUM(SkeletonModifier3D::RotationAxis, rotation_axis);
	BIND_PROPERTY(Variant::VECTOR3, rotation_axis_vector);
	BIND_PROPERTY(Variant::FLOAT, radius);
	BIND_PROPERTY(Variant::FLOAT, stiffness);
	BIND_PROPERTY(Variant::FLOAT, drag);
	BIND_PROPERTY(Variant::FLOAT, gravity);
	BIND_PROPERTY(Variant::VECTOR3, gravity_direction);
}

void GSRSpringBoneSimulator3DJoint::_load_joint(SpringBoneSimulator3D *p_simulator, int32_t p_setting, int32_t p_joint) {
	_rotation_axis = p_simulator->get_joint_rotation_axis(p_setting, p_joint);
	_rotation_axis_vector = p_simulator->get_joint_rotation_axis_vector(p_setting, p_joint);
	_radius = p_simulator->get_joint_radius(p_setting, p_joint);
	_stiffness = p_simulator->get_joint_stiffness(p_setting, p_joint);
	_drag = p_simulator->get_joint_drag(p_setting, p_joint);
	_gravity = p_simulator->get_joint_gravity(p_setting, p_joint);
	_gravity_direction = p_simulator->get_joint_gravity_direction(p_setting, p_joint);
}

void GSRSpringBoneSimulator3DJoint::_store_joint(SpringBoneSimulator3D *p_simulator, int32_t p_setting, int32_t p_joint) const {
	p_simulator->set_joint_rotation_axis(p_setting, p_joint, _rotation_axis);
	p_simulator->set_joint_rotation_axis_vector(p_setting, p_joint, _rotation_axis_vector);
	p_simulator->set_joint_radius(p_setting, p_joint, _radius);
	p_simulator->set_joint_stiffness(p_setting, p_joint, _stiffness);
	p_simulator->set_joint_drag(p_setting, p_joint, _drag);
	p_simulator->set_joint_gravity(p_setting, p_joint, _gravity);
	p_simulator->set_joint_gravity_direction(p_setting, p_joint, _gravity_direction);
}

void GSRSpringBoneSimulator3DChain::_bind_methods() {
	BIND_PROPERTY_CR(Variant::STRING, root_bone_name);
	BIND_PROPERTY_CR(Variant::STRING, end_bone_name);

	BIND_PROPERTY(Variant::BOOL, extend_end_bone);
	BIND_PROPERTY_ENUM(SkeletonModifier3D::BoneDirection, end_bone_direction);
	BIND_PROPERTY(Variant::FLOAT, end_bone_length);

	BIND_PROPERTY_ENUM(SpringBoneSimulator3D::CenterFrom, center_from);
	BIND_PROPERTY_CR(Variant::STRING, center_bone_name);

	BIND_PROPERTY(Variant::BOOL, individual_config);

	BIND_PROPERTY(Variant::FLOAT, radius);
	BIND_PROPERTY(Variant::FLOAT, stiffness);
	BIND_PROPERTY(Variant::FLOAT, drag);
	BIND_PROPERTY(Variant::FLOAT, gravity);
	BIND_PROPERTY_RESOURCE(Curve, radius_damping_curve);
	BIND_PROPERTY_RESOURCE(Curve, stiffness_damping_curve);
	BIND_PROPERTY_RESOURCE(Curve, drag_damping_curve);
	BIND_PROPERTY_RESOURCE(Curve, gravity_damping_curve);
	BIND_PROPERTY(Variant::VECTOR3, gravity_direction);
	BIND_PROPERTY_ENUM(SkeletonModifier3D::RotationAxis, rotation_axis);
	BIND_PROPERTY(Variant::VECTOR3, rotation_axis_vector);

	BIND_PROPERTY_RESOURCE_ARRAY(GSRSpringBoneSimulator3DJoint, joints);

	BIND_PROPERTY(Variant::BOOL, enable_all_child_collisions);
	BIND_PROPERTY_VARIANT_ARRAY(Variant::NODE_PATH, collisions);
}

void GSRSpringBoneSimulator3DChain::_load_chain(SpringBoneSimulator3D *p_simulator, int32_t p_setting) {
	_root_bone_name = p_simulator->get_root_bone_name(p_setting);
	_end_bone_name = p_simulator->get_end_bone_name(p_setting);

	_extend_end_bone = p_simulator->is_end_bone_extended(p_setting);
	_end_bone_direction = p_simulator->get_end_bone_direction(p_setting);
	_end_bone_length = p_simulator->get_end_bone_length(p_setting);

	_center_from = p_simulator->get_center_from(p_setting);
	_center_bone_name = p_simulator->get_center_bone_name(p_setting);

	_individual_config = p_simulator->is_config_individual(p_setting);

	_radius = p_simulator->get_radius(p_setting);
	_stiffness = p_simulator->get_stiffness(p_setting);
	_drag = p_simulator->get_drag(p_setting);
	_gravity = p_simulator->get_gravity(p_setting);
	_radius_damping_curve = p_simulator->get_radius_damping_curve(p_setting);
	_stiffness_damping_curve = p_simulator->get_stiffness_damping_curve(p_setting);
	_drag_damping_curve = p_simulator->get_drag_damping_curve(p_setting);
	_gravity_damping_curve = p_simulator->get_gravity_damping_curve(p_setting);
	_gravity_direction = p_simulator->get_gravity_direction(p_setting);
	_rotation_axis = p_simulator->get_rotation_axis(p_setting);
	_rotation_axis_vector = p_simulator->get_rotation_axis_vector(p_setting);

	if (_individual_config) {
		_joints.resize(p_simulator->get_joint_count(p_setting));
		for (int64_t i = 0; i < _joints.size(); i++) {
			Ref<GSRSpringBoneSimulator3DJoint> &joint = _joints.write(i);
			joint.instantiate();

			joint->_load_joint(p_simulator, p_setting, i);
		}
	} else {
		_joints.clear();
	}

	_enable_all_child_collisions = p_simulator->are_all_child_collisions_enabled(p_setting);
	if (_enable_all_child_collisions) {
		_collisions.resize(p_simulator->get_exclude_collision_count(p_setting));
		for (int64_t i = 0; i < _collisions.size(); i++) {
			_collisions.write(i) = p_simulator->get_exclude_collision_path(p_setting, i);
		}
	} else {
		_collisions.resize(p_simulator->get_collision_count(p_setting));
		for (int64_t i = 0; i < _collisions.size(); i++) {
			_collisions.write(i) = p_simulator->get_collision_path(p_setting, i);
		}
	}
}

void GSRSpringBoneSimulator3DChain::_store_chain(SpringBoneSimulator3D *p_simulator, int32_t p_setting) const {
	p_simulator->set_root_bone_name(p_setting, _root_bone_name);
	p_simulator->set_end_bone_name(p_setting, _end_bone_name);

	p_simulator->set_extend_end_bone(p_setting, _extend_end_bone);
	p_simulator->set_end_bone_direction(p_setting, _end_bone_direction);
	p_simulator->set_end_bone_length(p_setting, _end_bone_length);

	p_simulator->set_center_from(p_setting, _center_from);
	p_simulator->set_center_bone_name(p_setting, _center_bone_name);

	p_simulator->set_individual_config(p_setting, _individual_config);

	p_simulator->set_radius(p_setting, _radius);
	p_simulator->set_stiffness(p_setting, _stiffness);
	p_simulator->set_drag(p_setting, _drag);
	p_simulator->set_gravity(p_setting, _gravity);
	p_simulator->set_radius_damping_curve(p_setting, _radius_damping_curve);
	p_simulator->set_stiffness_damping_curve(p_setting, _stiffness_damping_curve);
	p_simulator->set_drag_damping_curve(p_setting, _drag_damping_curve);
	p_simulator->set_gravity_damping_curve(p_setting, _gravity_damping_curve);
	p_simulator->set_gravity_direction(p_setting, _gravity_direction);
	p_simulator->set_rotation_axis(p_setting, _rotation_axis);
	p_simulator->set_rotation_axis_vector(p_setting, _rotation_axis_vector);

	if (_individual_config) {
		WARN_PRINT("TODO: import individual config"); // TODO
	}

	p_simulator->set_enable_all_child_collisions(p_setting, _enable_all_child_collisions);
	if (_enable_all_child_collisions) {
		p_simulator->set_exclude_collision_count(p_setting, _collisions.size());
		for (int64_t i = 0; i < _collisions.size(); i++) {
			p_simulator->set_exclude_collision_path(p_setting, i, _collisions[i]);
		}
	} else {
		p_simulator->set_collision_count(p_setting, _collisions.size());
		for (int64_t i = 0; i < _collisions.size(); i++) {
			p_simulator->set_collision_path(p_setting, i, _collisions[i]);
		}
	}
}

void GSRSpringBoneSimulator3D::_bind_methods() {
	BIND_PROPERTY(Variant::VECTOR3, external_force);
	BIND_PROPERTY_RESOURCE_ARRAY(GSRSpringBoneSimulator3DChain, chains);
	BIND_PROPERTY_RESOURCE_ARRAY(GSRSpringBoneCollision3D, collisions);
}

void GSRSpringBoneSimulator3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);

	SpringBoneSimulator3D *node = Object::cast_to<SpringBoneSimulator3D>(p_node);
	ERR_FAIL_NULL(node);

	_external_force = node->get_external_force();

	_chains.resize(node->get_setting_count());
	for (int32_t i = 0; i < _chains.size(); i++) {
		Ref<GSRSpringBoneSimulator3DChain> &chain = _chains.write(i);
		chain.instantiate();
		chain->_load_chain(node, i);
	}

	_collisions.clear();
	for (Object *child : node->get_children()) {
		if (SpringBoneCollision3D *collision = Object::cast_to<SpringBoneCollision3D>(child)) {
			Ref<GSRSpringBoneCollision3D> converted = GSRSpringBoneCollision3D::create_from_node(collision);
			ERR_CONTINUE(converted.is_null());
			_collisions.append(converted);
		}
	}
}

SkeletonModifier3D *GSRSpringBoneSimulator3D::_create_modifier() const {
	SpringBoneSimulator3D *modifier = memnew(SpringBoneSimulator3D);

	modifier->set_external_force(_external_force);

	modifier->set_setting_count(_chains.size());
	for (int32_t i = 0; i < _chains.size(); i++) {
		const Ref<GSRSpringBoneSimulator3DChain> &chain = _chains[i];
		ERR_CONTINUE(chain.is_null());
		chain->_store_chain(modifier, i);
	}

	for (const Ref<GSRSpringBoneCollision3D> &collision : _collisions) {
		ERR_CONTINUE(collision.is_null());
		SpringBoneCollision3D *node = collision->create_node();
		ERR_CONTINUE(node == nullptr);
		modifier->add_child(node);
	}

	return modifier;
}
