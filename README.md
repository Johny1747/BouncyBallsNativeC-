# Custom C++ / OpenGL Engine Foundation

![Physics Demo](Example.gif) 

A modular, custom-built 3D game engine foundation written in native C++17. This project demonstrates a clean separation of core engine subsystems, including window management, event-driven input, a custom shader pipeline, and 6DOF camera mathematics.

## 🏗️ Architecture & Features

The codebase is structured around a classic `Init()` → `Update()` → `Render()` game loop, separating logic from graphics.

* **Renderer:** Custom OpenGL 3.3 Core Profile rendering pipeline with vertex/fragment shaders and queued drawing for primitives.
* **Camera System:** Full 6-Degree-of-Freedom (6DOF) camera controller featuring dynamic aspect ratio calculation and real-time matrix generation.
* **Math & Transforms:** Implements spatial mathematics for 3D transformations, utilizing GLM for matrix multiplication and projection.
* **Input Handling:** Event-driven keyboard state tracking with O(1) lookup.

## ⚙️ Dependencies & Linker Requirements

To build this project from source, you will need to link the following libraries. The project relies on manual linking via Visual Studio (or your preferred build system).

* **`SDL2.lib`**: Handles cross-platform window creation, OS-level event polling, and OpenGL context initialization.
* **`OpenGL32.Lib` & `GlU32.Lib`**: The core native Windows implementation of the OpenGL API and its utility library.
* **`glew32.lib`**: The OpenGL Extension Wrangler. Used to query and load modern OpenGL 3.3+ functions securely at runtime.
* **`glm.lib`**: OpenGL Mathematics. A header-only/static library used for all heavy 3D math, including `Vector3`, quaternions, and view/projection matrices.

## 🚀 Getting Started

1.  Clone the repository.
2.  Open the `.sln` file in Visual Studio 2022.
3.  Ensure your **Include Directories** and **Library Directories** are pointing to your local installations of SDL2, GLEW, and GLM.
4.  Add the `.lib` files listed above to your **Linker > Input > Additional Dependencies**.
5.  Build in `Release` mode and run.

*(Note: Ensure `SDL2.dll` and `glew32.dll` are present in your build directory or system PATH).*

## 🎮 Controls

| Input | Action |
| **W / S** | Move Forward / Backward |
| **A / D** | Strafe Left / Right |
| **E / Q** | Elevate Up / Down |
| **← / →** | Rotate Camera (Y-Axis) |
| **B** | Respawn |
