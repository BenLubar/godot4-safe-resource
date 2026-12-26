#pragma once

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/resource.hpp>

#define GSR_CREATE_NODE3D_WRAPPER(m_class) \
public: \
	[[nodiscard]] _FORCE_INLINE_ m_class *create_node() const { \
		return Object::cast_to<m_class>(create_node_3d()); \
	} \
	[[nodiscard]] static Ref<GSR##m_class> create_from_node(m_class *p_node) { /* NOLINT(bugprone-macro-parentheses) */ \
		Ref<GSR##m_class> node{ memnew(GSR##m_class) }; \
		node->_set_from_node_3d(p_node); \
		return node; \
	} \
\
protected: \
	[[nodiscard]] Node3D *_create_node_3d() const override; \
	void _set_from_node_3d(Node3D *p_node) override; \
\
public:

#define GSR_CREATE_NODE3D_WRAPPER_PARENT(m_class) \
public: \
	[[nodiscard]] _FORCE_INLINE_ m_class *create_node() const { \
		return Object::cast_to<m_class>(create_node_3d()); \
	} \
	[[nodiscard]] static Ref<GSR##m_class> create_from_node(m_class *p_node); /* NOLINT(bugprone-macro-parentheses) */ \
\
protected: \
	[[nodiscard]] Node3D *_create_node_3d() const override final; \
	void _set_from_node_3d(Node3D *p_node) override; \
\
public:

#define GSR_CREATE_NODE3D_WRAPPER_SUB(m_class) \
public: \
	[[nodiscard]] static Ref<GSR##m_class> _create_from_node(m_class *p_node) { /* NOLINT(bugprone-macro-parentheses) */ \
		Ref<GSR##m_class> node{ memnew(GSR##m_class) }; \
		node->_set_from_node_3d(p_node); \
		return node; \
	} \
\
protected: \
	void _set_from_node_3d(Node3D *p_node) override; \
\
public:

#define GSR_BIND_CREATE_NODE \
	ClassDB::bind_method(D_METHOD("create_node"), &self_type::create_node); \
	ClassDB::bind_static_method(get_class_static(), D_METHOD("create_from_node", "node"), &self_type::create_from_node)

#define GSR_NODE_SUBCLASS(m_child) \
	if (m_child *node = Object::cast_to<m_child>(p_node)) { /* NOLINT(bugprone-macro-parentheses) */ \
		return GSR##m_child::_create_from_node(node); \
	}

#define GSR_CREATE_FROM_NODE_SUBCLASS(m_parent, ...) \
	Ref<GSR##m_parent> GSR##m_parent::create_from_node(m_parent *p_node) { /* NOLINT(bugprone-macro-parentheses) */ \
		ERR_FAIL_NULL_V(p_node, nullptr); \
\
		__VA_ARGS__ \
\
		ERR_FAIL_V_MSG(nullptr, "unhandled subclass of " #m_parent ": " + p_node->get_class()); \
	}
