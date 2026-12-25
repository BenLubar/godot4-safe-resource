#include "dry.h"

#include "godot_safe_resource_node3d.h"

void GSRNode3D::_bind_methods() {
	BIND_PROPERTY_CR(Variant::STRING_NAME, node_name);
	BIND_PROPERTY(Variant::TRANSFORM3D, transform);
	BIND_PROPERTY_IS(Variant::BOOL, visible);

	ClassDB::bind_method(D_METHOD("create_node_3d"), &GSRNode3D::create_node_3d);
}

Node3D *GSRNode3D::create_node_3d() const {
	Node3D *node = _create_node_3d();
	ERR_FAIL_NULL_V(node, nullptr);

	if (!_node_name.is_empty()) {
		node->set_name(_node_name);
	}
	node->set_transform(_transform);
	node->set_visible(_visible);

	return node;
}

Node3D *GSRNode3D::_create_node_3d() const {
	return memnew(Node3D);
}

void GSRNode3D::_set_from_node_3d(Node3D *p_node) {
	ERR_FAIL_NULL(p_node);
	_node_name = p_node->get_name();
	_transform = p_node->get_transform();
	_visible = p_node->is_visible();
}
