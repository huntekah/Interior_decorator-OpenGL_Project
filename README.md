# Interior Decorator — OpenGL 3.3 Project

A 3D interactive interior decorator written in C++ and OpenGL 3.3 Core in **2016** for the Computer Graphics course at **Poznań University of Technology (PUT)** — refreshed with a cross-platform CMake build so it compiles and runs cleanly on macOS, Linux, and Windows while preserving the original scenes, shaders, and [`TODO.txt`](TODO.txt) from 2016.

![Tower House exterior with lake skybox](screenshots/tower_house_exterior.png)

## Gallery

| 2nd-Floor Bedroom & Room Lighting | Live Edit Mode (Object Selection Highlight) |
| :---: | :---: |
| ![Bedroom with local lamp lighting and armchair](screenshots/bedroom.png) | ![Edit mode highlighting the selected armchair](screenshots/edit_mode.png) |

| Rooftop Terrace & Skybox | Ground-Floor Garage |
| :---: | :---: |
| ![Rooftop terrace with wooden table and nanosuit overlooking the lake](screenshots/rooftop_terrace.png) | ![Race car parked in the ground-floor garage](screenshots/garage_racecar.png) |

## Features

- **Free-roam 3D exploration**: First-person mouse look and arrow-key movement through a multi-story Tower House.
- **Interactive Edit Mode**: Select any movable furniture/object (highlighted via the fragment shader's `shine` uniform) and translate, scale, or rotate it using quaternions in real time.
- **Scene Persistence**: Save modified object transforms back to the scene file (`S`) and load custom scenes via command-line argument.
- **OpenGL 3.3 Core Pipeline**: Custom Phong lighting shader with global + per-object room lights, Assimp `.obj`/`.mtl` mesh & texture loading, and a cubemap skybox.
- **Built-in Screenshots**: Press `F12` at any time to capture a PNG of the current view.

## Controls

### Exploration Mode

| Key | Action |
| --- | --- |
| **Mouse** | Look around |
| **Arrow Keys** | Move forward / backward / strafe left / right |
| **`E`** | Enter edit mode |
| **`S`** | Save current scene layout |
| **`F12`** | Save a PNG screenshot |
| **`ESC`** | Exit the program |

### Edit Mode (after pressing `E`)

| Key | Action |
| --- | --- |
| **`1`** / **`2`** | Select previous / next movable object |
| **`E`** | Transform mode: **Translation** |
| **`D`** | Transform mode: **Scaling** |
| **`C`** | Transform mode: **Rotation** (quaternion) |
| **`Q`** / **`W`** | Transform along **±X** axis |
| **`A`** / **`S`** | Transform along **±Y** axis |
| **`Z`** / **`X`** | Transform along **±Z** axis |
| **`-`** / **`=`** | Decrease / increase transform speed |
| **`ESC`** | Return to exploration mode |

## Building & Running

### Prerequisites

- A C++17 compiler (Clang, GCC, or MSVC)
- **CMake 3.16+**
- **Git** (used automatically by CMake `FetchContent` if dependencies aren't installed locally)
- **Linux only**: OpenGL + X11/Wayland development headers if building GLFW from source (e.g. on Ubuntu/Debian: `sudo apt install build-essential cmake libgl1-mesa-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev`, or install `libglfw3-dev libglm-dev libassimp-dev` directly).

CMake automatically uses system-installed `glfw3`, `glm`, and `assimp` when available, and falls back to `FetchContent` if any of them are missing. GLAD (OpenGL 3.3 Core) and `stb_image` are bundled in `third_party/`.

### Build

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

### Run

```bash
# macOS / Linux
./build/Interior_decorator

# Windows (MSVC multi-config)
.\build\Release\Interior_decorator.exe
```

You can also pass an alternate scene file from `assets/scenes/`:

```bash
./build/Interior_decorator tower_house.txt
./build/Interior_decorator one_model_testing.txt
```

## Project Structure

```text
├── CMakeLists.txt       # Cross-platform CMake build (macOS / Linux / Windows)
├── README.md
├── TODO.txt             # Original 2016 Polish working notes (kept as-is!)
├── screenshots/         # Captured screenshots of the running app
├── src/                 # C++17 OpenGL 3.3 engine & scene editor
├── shaders/             # GLSL 330 core vertex & fragment shaders
├── assets/
│   ├── Models/          # 3D models & textures
│   ├── scenes/          # Scene layout definitions (default: tower_house_opt.txt)
│   └── skybox/          # Cubemap skybox textures
└── third_party/         # Bundled GLAD (OpenGL 3.3 Core) and stb headers
```

## Original Authors (2016)

- **Krzysztof Jurkiewicz** — huntekah@gmail.com
- **Agnieszka Gontarek** — agazgon@gmail.com
