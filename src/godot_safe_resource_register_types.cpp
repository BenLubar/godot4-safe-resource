#include "dry.h"

#include "godot_safe_resource_collision_shape3d.h"
#include "godot_safe_resource_look_at_modifier3d.h"
#include "godot_safe_resource_node3d.h"
#include "godot_safe_resource_skeleton3d.h"
#include "godot_safe_resource_skeleton_modifier3d.h"
#include "godot_safe_resource_spring_bone_collision3d.h"
#include "godot_safe_resource_spring_bone_simulator3d.h"

void initialize_safe_resource_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	GDREGISTER_CLASS(GSRNode3D);

	GDREGISTER_CLASS(GSRCollisionShape3D);

	GDREGISTER_CLASS(GSRSkeleton3DBone);
	GDREGISTER_CLASS(GSRSkeleton3D);

	GDREGISTER_ABSTRACT_CLASS(GSRSkeletonModifier3D);
	GDREGISTER_CLASS(GSRLookAtModifier3D);

	GDREGISTER_ABSTRACT_CLASS(GSRSpringBoneCollision3D);
	GDREGISTER_CLASS(GSRSpringBoneCollisionCapsule3D);
	GDREGISTER_CLASS(GSRSpringBoneCollisionPlane3D);
	GDREGISTER_CLASS(GSRSpringBoneCollisionSphere3D);

	GDREGISTER_CLASS(GSRSpringBoneSimulator3DJoint);
	GDREGISTER_CLASS(GSRSpringBoneSimulator3DChain);
	GDREGISTER_CLASS(GSRSpringBoneSimulator3D);
}

void uninitialize_safe_resource_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

#ifdef GODOT_SAFE_RESOURCE_STANDALONE
extern "C" GDExtensionBool GDE_EXPORT safe_resource_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
	GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

	init_obj.register_initializer(initialize_safe_resource_module);
	init_obj.register_terminator(uninitialize_safe_resource_module);
	init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

	return init_obj.init();
}
#endif
