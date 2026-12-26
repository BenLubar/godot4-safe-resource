#pragma once

#include "godot_safe_resource_node3d.h"

#include <godot_cpp/classes/spring_bone_collision_capsule3d.hpp>
#include <godot_cpp/classes/spring_bone_collision_plane3d.hpp>
#include <godot_cpp/classes/spring_bone_collision_sphere3d.hpp>

class GSRSpringBoneCollision3D : public GSRNode3D {
	GDCLASS(GSRSpringBoneCollision3D, GSRNode3D);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY_CR(String, bone_name);
	DEFINE_PROPERTY(Vector3, position_offset);
	DEFINE_PROPERTY(Quaternion, rotation_offset);

	GSR_CREATE_NODE3D_WRAPPER_PARENT(SpringBoneCollision3D);

protected:
	[[nodiscard]] virtual SpringBoneCollision3D *_create_collision() const = 0;
};

class GSRSpringBoneCollisionCapsule3D : public GSRSpringBoneCollision3D {
	GDCLASS(GSRSpringBoneCollisionCapsule3D, GSRSpringBoneCollision3D);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY(SpringBoneCollision3D::CollideMode, collide_mode, = SpringBoneCollision3D::COLLIDE_MODE_JOINT);
	DEFINE_PROPERTY(float, radius, = 0.1f);
	DEFINE_PROPERTY(float, height, = 0.5f);

	GSR_CREATE_NODE3D_WRAPPER_SUB(SpringBoneCollisionCapsule3D);

protected:
	friend class GSRSpringBoneCollision3D;
	[[nodiscard]] SpringBoneCollision3D *_create_collision() const override;
};

class GSRSpringBoneCollisionPlane3D : public GSRSpringBoneCollision3D {
	GDCLASS(GSRSpringBoneCollisionPlane3D, GSRSpringBoneCollision3D);

protected:
	static void _bind_methods();

public:
	GSR_CREATE_NODE3D_WRAPPER_SUB(SpringBoneCollisionPlane3D);

protected:
	friend class GSRSpringBoneCollision3D;
	[[nodiscard]] SpringBoneCollision3D *_create_collision() const override;
};

class GSRSpringBoneCollisionSphere3D : public GSRSpringBoneCollision3D {
	GDCLASS(GSRSpringBoneCollisionSphere3D, GSRSpringBoneCollision3D);

protected:
	static void _bind_methods();

public:
	DEFINE_PROPERTY(SpringBoneCollision3D::CollideMode, collide_mode, = SpringBoneCollision3D::COLLIDE_MODE_JOINT);
	DEFINE_PROPERTY(float, radius, = 0.1f);

	GSR_CREATE_NODE3D_WRAPPER_SUB(SpringBoneCollisionSphere3D);

protected:
	friend class GSRSpringBoneCollision3D;
	[[nodiscard]] SpringBoneCollision3D *_create_collision() const override;
};
