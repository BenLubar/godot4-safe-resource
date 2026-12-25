#include "dry.h"

#include "godot_safe_resource_look_at_modifier3d.h"

void GSRLookAtModifier3D::_bind_methods() {
	BIND_PROPERTY_CR(Variant::STRING, bone_name);

	BIND_PROPERTY_ENUM(SkeletonModifier3D::BoneAxis, forward_axis);
	BIND_PROPERTY_ENUM(Vector3::Axis, primary_rotation_axis);
	BIND_PROPERTY_IS(Variant::BOOL, using_secondary_rotation);
	BIND_PROPERTY_IS(Variant::BOOL, relative);

	BIND_PROPERTY_ENUM(LookAtModifier3D::OriginFrom, origin_from);
	BIND_PROPERTY(Variant::STRING, origin_bone_name);
	BIND_PROPERTY(Variant::VECTOR3, origin_offset);
	BIND_PROPERTY(Variant::FLOAT, origin_safe_margin, PROPERTY_HINT_RANGE, "0,100,0.001,or_greater,suffix:m");

	BIND_PROPERTY(Variant::FLOAT, duration, PROPERTY_HINT_RANGE, "0,10,0.001,or_greater,suffix:s");
	BIND_PROPERTY_ENUM(Tween::TransitionType, transition_type);
	BIND_PROPERTY_ENUM(Tween::EaseType, ease_type);

	BIND_PROPERTY_IS(Variant::BOOL, using_angle_limitation);
	BIND_PROPERTY_IS(Variant::BOOL, using_rest_for_limitation);
	BIND_PROPERTY_IS(Variant::BOOL, symmetry_limitation);

	BIND_PROPERTY(Variant::FLOAT, primary_limit_angle, PROPERTY_HINT_RANGE, "0,360,0.01,radians_as_degrees");
	BIND_PROPERTY(Variant::FLOAT, primary_positive_limit_angle, PROPERTY_HINT_RANGE, "0,180,0.01,radians_as_degrees");
	BIND_PROPERTY(Variant::FLOAT, primary_negative_limit_angle, PROPERTY_HINT_RANGE, "0,180,0.01,radians_as_degrees");

	BIND_PROPERTY(Variant::FLOAT, primary_damp_threshold, PROPERTY_HINT_RANGE, "0,1,0.01");
	BIND_PROPERTY(Variant::FLOAT, primary_positive_damp_threshold, PROPERTY_HINT_RANGE, "0,1,0.01");
	BIND_PROPERTY(Variant::FLOAT, primary_negative_damp_threshold, PROPERTY_HINT_RANGE, "0,1,0.01");

	BIND_PROPERTY(Variant::FLOAT, secondary_limit_angle, PROPERTY_HINT_RANGE, "0,360,0.01,radians_as_degrees");
	BIND_PROPERTY(Variant::FLOAT, secondary_positive_limit_angle, PROPERTY_HINT_RANGE, "0,180,0.01,radians_as_degrees");
	BIND_PROPERTY(Variant::FLOAT, secondary_negative_limit_angle, PROPERTY_HINT_RANGE, "0,180,0.01,radians_as_degrees");

	BIND_PROPERTY(Variant::FLOAT, secondary_damp_threshold, PROPERTY_HINT_RANGE, "0,1,0.01");
	BIND_PROPERTY(Variant::FLOAT, secondary_positive_damp_threshold, PROPERTY_HINT_RANGE, "0,1,0.01");
	BIND_PROPERTY(Variant::FLOAT, secondary_negative_damp_threshold, PROPERTY_HINT_RANGE, "0,1,0.01");
}

void GSRLookAtModifier3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);

	LookAtModifier3D *node = Object::cast_to<LookAtModifier3D>(p_node);
	ERR_FAIL_NULL(node);

	_bone_name = node->get_bone_name();

	_forward_axis = node->get_forward_axis();
	_primary_rotation_axis = node->get_primary_rotation_axis();
	_using_secondary_rotation = node->is_using_secondary_rotation();
	_relative = node->is_relative();

	_origin_from = node->get_origin_from();
	_origin_bone_name = node->get_origin_bone_name();
	_origin_offset = node->get_origin_offset();
	_origin_safe_margin = node->get_origin_safe_margin();

	_duration = node->get_duration();
	_transition_type = node->get_transition_type();
	_ease_type = node->get_ease_type();

	_using_angle_limitation = node->is_using_angle_limitation();
	_using_rest_for_limitation = node->is_using_rest_for_limitation();
	_symmetry_limitation = node->is_limitation_symmetry();

	_primary_limit_angle = node->get_primary_limit_angle();
	_primary_positive_limit_angle = node->get_primary_positive_limit_angle();
	_primary_negative_limit_angle = node->get_primary_negative_limit_angle();

	_primary_damp_threshold = node->get_primary_damp_threshold();
	_primary_positive_damp_threshold = node->get_primary_positive_damp_threshold();
	_primary_negative_damp_threshold = node->get_primary_negative_damp_threshold();

	_secondary_limit_angle = node->get_secondary_limit_angle();
	_secondary_positive_limit_angle = node->get_secondary_positive_limit_angle();
	_secondary_negative_limit_angle = node->get_secondary_negative_limit_angle();

	_secondary_damp_threshold = node->get_secondary_damp_threshold();
	_secondary_positive_damp_threshold = node->get_secondary_positive_damp_threshold();
	_secondary_negative_damp_threshold = node->get_secondary_negative_damp_threshold();
}

SkeletonModifier3D *GSRLookAtModifier3D::_create_modifier() const {
	LookAtModifier3D *modifier = memnew(LookAtModifier3D);

	modifier->set_bone_name(_bone_name);

	modifier->set_forward_axis(_forward_axis);
	modifier->set_primary_rotation_axis(_primary_rotation_axis);
	modifier->set_use_secondary_rotation(_using_secondary_rotation);
	modifier->set_relative(_relative);

	modifier->set_origin_from(_origin_from);
	modifier->set_origin_bone_name(_origin_bone_name);
	modifier->set_origin_offset(_origin_offset);
	modifier->set_origin_safe_margin(_origin_safe_margin);

	modifier->set_duration(_duration);
	modifier->set_transition_type(_transition_type);
	modifier->set_ease_type(_ease_type);

	modifier->set_use_angle_limitation(_using_angle_limitation);
	modifier->set_use_rest_for_limitation(_using_rest_for_limitation);
	modifier->set_symmetry_limitation(_symmetry_limitation);

	modifier->set_primary_limit_angle(_primary_limit_angle);
	modifier->set_primary_positive_limit_angle(_primary_positive_limit_angle);
	modifier->set_primary_negative_limit_angle(_primary_negative_limit_angle);

	modifier->set_primary_damp_threshold(_primary_damp_threshold);
	modifier->set_primary_positive_damp_threshold(_primary_positive_damp_threshold);
	modifier->set_primary_negative_damp_threshold(_primary_negative_damp_threshold);

	modifier->set_secondary_limit_angle(_secondary_limit_angle);
	modifier->set_secondary_positive_limit_angle(_secondary_positive_limit_angle);
	modifier->set_secondary_negative_limit_angle(_secondary_negative_limit_angle);

	modifier->set_secondary_damp_threshold(_secondary_damp_threshold);
	modifier->set_secondary_positive_damp_threshold(_secondary_positive_damp_threshold);
	modifier->set_secondary_negative_damp_threshold(_secondary_negative_damp_threshold);

	return modifier;
}
