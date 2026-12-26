#pragma once

#include "godot_safe_resource_skeleton_modifier3d.h"
#include "godot_safe_resource_spring_bone_collision3d.h"

#include <godot_cpp/classes/curve.hpp>
#include <godot_cpp/classes/spring_bone_simulator3d.hpp>

class GSRSpringBoneSimulator3DJoint : public Resource {
	GDCLASS(GSRSpringBoneSimulator3DJoint, Resource);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY(SkeletonModifier3D::RotationAxis, rotation_axis, = SkeletonModifier3D::ROTATION_AXIS_ALL);
	DEFINE_PROPERTY(Vector3, rotation_axis_vector, = Vector3(1, 0, 0));
	DEFINE_PROPERTY(float, radius, = 0.1f);
	DEFINE_PROPERTY(float, stiffness, = 1.0f);
	DEFINE_PROPERTY(float, drag, = 0.0f);
	DEFINE_PROPERTY(float, gravity, = 0.0f);
	DEFINE_PROPERTY(Vector3, gravity_direction, = Vector3(0, -1, 0));

	void _load_joint(SpringBoneSimulator3D *p_simulator, int32_t p_setting, int32_t p_joint);
	void _store_joint(SpringBoneSimulator3D *p_simulator, int32_t p_setting, int32_t p_joint) const;
};

class GSRSpringBoneSimulator3DChain : public Resource {
	GDCLASS(GSRSpringBoneSimulator3DChain, Resource);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY_CR(String, root_bone_name);
	DEFINE_PROPERTY_CR(String, end_bone_name);

	DEFINE_PROPERTY(bool, extend_end_bone, = false);
	DEFINE_PROPERTY(SkeletonModifier3D::BoneDirection, end_bone_direction, = SkeletonModifier3D::BONE_DIRECTION_FROM_PARENT);
	DEFINE_PROPERTY(float, end_bone_length, = 0.0f);

	DEFINE_PROPERTY(SpringBoneSimulator3D::CenterFrom, center_from, = SpringBoneSimulator3D::CENTER_FROM_WORLD_ORIGIN);
	DEFINE_PROPERTY_CR(String, center_bone_name);

	DEFINE_PROPERTY(bool, individual_config, = false);

	DEFINE_PROPERTY(float, radius, = 0.02f);
	DEFINE_PROPERTY(float, stiffness, = 1.0f);
	DEFINE_PROPERTY(float, drag, = 0.4f);
	DEFINE_PROPERTY(float, gravity, = 0.0f);
	DEFINE_PROPERTY_REF(Curve, radius_damping_curve);
	DEFINE_PROPERTY_REF(Curve, stiffness_damping_curve);
	DEFINE_PROPERTY_REF(Curve, drag_damping_curve);
	DEFINE_PROPERTY_REF(Curve, gravity_damping_curve);
	DEFINE_PROPERTY(Vector3, gravity_direction, = Vector3(0, -1, 0));
	DEFINE_PROPERTY(SkeletonModifier3D::RotationAxis, rotation_axis, = SkeletonModifier3D::ROTATION_AXIS_ALL);
	DEFINE_PROPERTY(Vector3, rotation_axis_vector, = Vector3(1, 0, 0));

	DEFINE_PROPERTY_REF_ARRAY(GSRSpringBoneSimulator3DJoint, joints);

	DEFINE_PROPERTY(bool, enable_all_child_collisions, = true);
	DEFINE_PROPERTY_ARRAY(NodePath, collisions);

	void _load_chain(SpringBoneSimulator3D *p_simulator, int32_t p_setting);
	void _store_chain(SpringBoneSimulator3D *p_simulator, int32_t p_setting) const;
};

class GSRSpringBoneSimulator3D : public GSRSkeletonModifier3D {
	GDCLASS(GSRSpringBoneSimulator3D, GSRSkeletonModifier3D);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY(Vector3, external_force);
	DEFINE_PROPERTY_REF_ARRAY(GSRSpringBoneSimulator3DChain, chains);
	DEFINE_PROPERTY_REF_ARRAY(GSRSpringBoneCollision3D, collisions);

	GSR_CREATE_NODE3D_WRAPPER_SUB(SpringBoneSimulator3D);

protected:
	friend class GSRSkeletonModifier3D;
	[[nodiscard]] SkeletonModifier3D *_create_modifier() const override;
};
