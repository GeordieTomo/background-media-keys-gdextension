#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

using namespace godot;

class MediaKeys : public Node {
    GDCLASS(MediaKeys, Node);

protected:
    static void _bind_methods();

public:
    static void _register_singleton(MediaKeys *instance);
    static MediaKeys *singleton;

    MediaKeys();
    ~MediaKeys();

    void _ready() override;
    void _exit_tree() override;

    void emit_media_key(const StringName &key_name);
};
