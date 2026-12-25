#include "dry.h"

#include "godot_safe_resource_skeleton3d.h"

void GSRSkeleton3DBone::_bind_methods() {
	BIND_PROPERTY_CR(Variant::STRING, bone_name);
	BIND_PROPERTY_CR(Variant::STRING, parent);
	BIND_PROPERTY(Variant::TRANSFORM3D, rest);
}

void GSRSkeleton3D::_bind_methods() {
	BIND_PROPERTY_RESOURCE_ARRAY(GSRSkeleton3DBone, bones);

	GSR_BIND_CREATE_NODE;
}

Node3D *GSRSkeleton3D::_create_node_3d() const {
	Skeleton3D *skeleton = memnew(Skeleton3D);

	HashMap<String, int32_t> name_to_bone;
	for (const Ref<GSRSkeleton3DBone> &bone : _bones) {
		ERR_CONTINUE(bone.is_null());
		name_to_bone[bone->get_bone_name()] = skeleton->add_bone(bone->get_bone_name());
	}

	for (const Ref<GSRSkeleton3DBone> &bone : _bones) {
		ERR_CONTINUE(bone.is_null());
		const int32_t bone_idx = name_to_bone.get(bone->get_bone_name());
		if (!bone->get_parent().is_empty()) {
			skeleton->set_bone_parent(bone_idx, name_to_bone.get(bone->get_parent()));
		}
		skeleton->set_bone_rest(bone_idx, bone->get_rest());
		skeleton->set_bone_pose(bone_idx, bone->get_rest());
	}

	return skeleton;
}

void GSRSkeleton3D::_set_from_node_3d(Node3D *p_node) {
	parent_type::_set_from_node_3d(p_node);

	Skeleton3D *node = Object::cast_to<Skeleton3D>(p_node);
	ERR_FAIL_NULL(node);

	_bones.resize(node->get_bone_count());

	for (int32_t i = 0; i < node->get_bone_count(); i++) {
		Ref<GSRSkeleton3DBone> bone{ memnew(GSRSkeleton3DBone) };

		bone->set_bone_name(node->get_bone_name(i));
		if (node->get_bone_parent(i) != -1) {
			bone->set_parent(node->get_bone_name(node->get_bone_parent(i)));
		}
		bone->set_rest(node->get_bone_rest(i));

		_bones.write(i) = bone;
	}
}
