#include "media_keys.h"
#include <godot_cpp/variant/utility_functions.hpp>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

HHOOK hook_handle = nullptr;

// Windows multimedia virtual keys
#define VK_MEDIA_NEXT_TRACK  0xB0
#define VK_MEDIA_PREV_TRACK  0xB1
#define VK_MEDIA_PLAY_PAUSE  0xB3

// Forward declaration
LRESULT CALLBACK keyboard_proc(int nCode, WPARAM wParam, LPARAM lParam);
#endif

MediaKeys *MediaKeys::singleton = nullptr;

MediaKeys::MediaKeys() {}
MediaKeys::~MediaKeys() {}

void MediaKeys::_bind_methods() {
    ADD_SIGNAL(MethodInfo("media_key_pressed", PropertyInfo(Variant::STRING, "key")));
}

void MediaKeys::_register_singleton(MediaKeys *instance) {
    singleton = instance;
}

void MediaKeys::_ready() {
    MediaKeys::singleton = this;

#ifdef _WIN32
    hook_handle = SetWindowsHookEx(
        WH_KEYBOARD_LL,
        keyboard_proc,
        GetModuleHandle(nullptr),
        0
    );

    if (!hook_handle) {
        UtilityFunctions::print("Failed to install keyboard hook.");
    } else {
        UtilityFunctions::print("Media key hook active.");
    }
#endif
}

void MediaKeys::_exit_tree() {
#ifdef _WIN32
    if (hook_handle) {
        UnhookWindowsHookEx(hook_handle);
        hook_handle = nullptr;
    }
#endif
}

// Called from the Windows hook
void MediaKeys::emit_media_key(const StringName &key_name) {
    emit_signal("media_key_pressed", key_name);
}

#ifdef _WIN32
LRESULT CALLBACK keyboard_proc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && wParam == WM_KEYDOWN) {
        KBDLLHOOKSTRUCT *kb = (KBDLLHOOKSTRUCT *)lParam;

        if (MediaKeys::singleton) {
            switch (kb->vkCode) {
                case VK_MEDIA_PLAY_PAUSE:
                    MediaKeys::singleton->emit_media_key("play_pause");
                    break;
                case VK_MEDIA_NEXT_TRACK:
                    MediaKeys::singleton->emit_media_key("next");
                    break;
                case VK_MEDIA_PREV_TRACK:
                    MediaKeys::singleton->emit_media_key("previous");
                    break;
            }
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}
#endif
