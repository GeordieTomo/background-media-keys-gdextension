# Background Media Keys GDExtension

A simple GDExtension for Godot 4.5+ that provides background media key functionality on Windows.

## Prerequisites

- Python 3.6+
- SCons build system: `pip install scons`
- Visual Studio 2019 or later (for Windows compilation)
- Git
- Godot 4.1+ (tested with 4.5)

## Building the Extension

### 1. Clone godot-cpp

```bash
cd C:/
git clone https://github.com/godotengine/godot-cpp.git
cd godot-cpp
git checkout 4.5  # Use the version matching your Godot version
cd ..
```

### 2. Build godot-cpp

**Debug build:**
```bash
cd godot-cpp

scons platform=windows target=template_debug
```

**Release build:**
```bash
scons platform=windows target=template_release
```

This will take several minutes. The compiled libraries will be in `C:/godot-cpp/bin/`.

### 3. Build the Extension

**Debug build:**
```bash
cd background-media-keys-gdextension

scons platform=windows target=template_debug
```

**Release build:**
```bash
scons platform=windows target=template_release
```

The compiled DLL will be created in `bin/`.

## Installation

### File Structure

Place these files in your Godot project:

```
your_godot_project/
└── media_keys/
│    ├── media_keys.gdextension
│    └── bin/
│        ├── libmedia_keys.windows.template_debug.x86_64.dll
│        └── libmedia_keys.windows.template_release.x86_64.dll
└── main.gd
```

## API Reference

### Signals

`media_key_pressed(key: String)`

- **Description:** Emitted when a media key is pressed.
- **Parameters:**
  - `key` (`String`) — Indicates which media key was pressed. Possible values:
    - `"play_pause"` — Play/Pause key
    - `"next"` — Next track key
    - `"previous"` — Previous track key


## Usage Examples

### Listening for media keys in background

```gdscript
extends Node

func ready():
	# media key background detection
	var mk = MediaKeys.new()
	add_child(mk)
	mk.media_key_pressed.connect(_on_media_key)

# background media key detection
func _on_media_key(key: String):
	match key:
		"play_pause":
			print("play/pause pressed")
		"next":
			print("next pressed")
		"previous":
			print("prev pressed")

```
