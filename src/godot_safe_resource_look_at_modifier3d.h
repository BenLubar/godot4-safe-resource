#pragma once

#include "godot_safe_resource_skeleton_modifier3d.h"

#include <godot_cpp/classes/look_at_modifier3d.hpp>

class GSRLookAtModifier3D : public GSRSkeletonModifier3D {
	GDCLASS(GSRLookAtModifier3D, GSRSkeletonModifier3D);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY_CR(String, bone_name);

	DEFINE_PROPERTY(SkeletonModifier3D::BoneAxis, forward_axis, = SkeletonModifier3D::BONE_AXIS_PLUS_Z);
	DEFINE_PROPERTY(Vector3::Axis, primary_rotation_axis, = Vector3::AXIS_Y);
	DEFINE_PROPERTY_IS(bool, using_secondary_rotation, = true);
	DEFINE_PROPERTY_IS(bool, relative, = false);

	DEFINE_PROPERTY(LookAtModifier3D::OriginFrom, origin_from, = LookAtModifier3D::ORIGIN_FROM_SELF);
	DEFINE_PROPERTY_CR(String, origin_bone_name);
	DEFINE_PROPERTY(Vector3, origin_offset);
	DEFINE_PROPERTY(float, origin_safe_margin, = 0.1f);

	DEFINE_PROPERTY(float, duration, = 0.0f);
	DEFINE_PROPERTY(Tween::TransitionType, transition_type, = Tween::TRANS_LINEAR);
	DEFINE_PROPERTY(Tween::EaseType, ease_type, = Tween::EASE_IN);

	DEFINE_PROPERTY_IS(bool, using_angle_limitation, = false);
	DEFINE_PROPERTY_IS(bool, using_rest_for_limitation, = false);
	DEFINE_PROPERTY_IS(bool, symmetry_limitation, = true);

	DEFINE_PROPERTY(float, primary_limit_angle, = Math::TAU);
	DEFINE_PROPERTY(float, primary_positive_limit_angle, = Math::PI);
	DEFINE_PROPERTY(float, primary_negative_limit_angle, = Math::PI);

	DEFINE_PROPERTY(float, primary_damp_threshold, = 1.0f);
	DEFINE_PROPERTY(float, primary_positive_damp_threshold, = 1.0f);
	DEFINE_PROPERTY(float, primary_negative_damp_threshold, = 1.0f);

	DEFINE_PROPERTY(float, secondary_limit_angle, = Math::TAU);
	DEFINE_PROPERTY(float, secondary_positive_limit_angle, = Math::PI);
	DEFINE_PROPERTY(float, secondary_negative_limit_angle, = Math::PI);

	DEFINE_PROPERTY(float, secondary_damp_threshold, = 1.0f);
	DEFINE_PROPERTY(float, secondary_positive_damp_threshold, = 1.0f);
	DEFINE_PROPERTY(float, secondary_negative_damp_threshold, = 1.0f);

	GSR_CREATE_NODE3D_WRAPPER_SUB(LookAtModifier3D);

protected:
	friend class GSRSkeletonModifier3D;
	[[nodiscard]] SkeletonModifier3D *_create_modifier() const override;
};
