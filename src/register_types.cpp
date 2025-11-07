#include <godot_cpp/godot.hpp>
#include <godot_cpp/core/class_db.hpp>

#include "media_keys.h"

using namespace godot;

// --- REQUIRED STATIC FUNCTIONS (no lambdas!) ---

static void initialize_media_keys_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE)
        return;

    ClassDB::register_class<MediaKeys>();
}

static void uninitialize_media_keys_module(ModuleInitializationLevel p_level) {
    // Nothing to clean up
}


extern "C" {

GDExtensionBool GDE_EXPORT media_keys_entry(
    GDExtensionInterfaceGetProcAddress proc_address,
    GDExtensionClassLibraryPtr library,
    GDExtensionInitialization* init
) {
    GDExtensionBinding::InitObject init_obj(proc_address, library, init);

    // Register correct callback functions
    init_obj.register_initializer(initialize_media_keys_module);
    init_obj.register_terminator(uninitialize_media_keys_module);

    // Correct enum type for Godot 4.3+
    init_obj.set_minimum_library_initialization_level(
        MODULE_INITIALIZATION_LEVEL_SCENE
    );

    return init_obj.init();
}

}
