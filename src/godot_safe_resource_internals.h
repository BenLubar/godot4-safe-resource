#pragma once

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/resource.hpp>

#define GSR_CREATE_NODE3D_WRAPPER(m_class) \
public: \
	[[nodiscard]] _FORCE_INLINE_ godot::m_class *create_node() const { \
		return godot::Object::cast_to<godot::m_class>(create_node_3d()); \
	} \
	[[nodiscard]] static godot::Ref<GSR##m_class> create_from_node(godot::m_class *p_node) { \
		godot::Ref<GSR##m_class> node{ memnew(GSR##m_class) }; \
		node->_set_from_node_3d(p_node); \
		return node; \
	} \
\
protected: \
	[[nodiscard]] godot::Node3D *_create_node_3d() const override; \
	void _set_from_node_3d(godot::Node3D *p_node) override; \
\
public:

#define GSR_CREATE_NODE3D_WRAPPER_PARENT(m_class) \
public: \
	[[nodiscard]] _FORCE_INLINE_ godot::m_class *create_node() const { \
		return godot::Object::cast_to<godot::m_class>(create_node_3d()); \
	} \
	[[nodiscard]] static godot::Ref<GSR##m_class> create_from_node(godot::m_class *p_node); \
\
protected: \
	[[nodiscard]] godot::Node3D *_create_node_3d() const override final; \
	void _set_from_node_3d(godot::Node3D *p_node) override; \
\
public:

#define GSR_CREATE_NODE3D_WRAPPER_SUB(m_class) \
public: \
	[[nodiscard]] static godot::Ref<GSR##m_class> _create_from_node(godot::m_class *p_node) { \
		godot::Ref<GSR##m_class> node{ memnew(GSR##m_class) }; \
		node->_set_from_node_3d(p_node); \
		return node; \
	} \
\
protected: \
	void _set_from_node_3d(godot::Node3D *p_node) override; \
\
public:

#define GSR_BIND_CREATE_NODE \
	ClassDB::bind_method(D_METHOD("create_node"), &self_type::create_node); \
	ClassDB::bind_static_method(get_class_static(), D_METHOD("create_from_node", "node"), &self_type::create_from_node)
