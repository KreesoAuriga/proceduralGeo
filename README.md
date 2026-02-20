# Model Comparison Project

Oirignal project Date: 2025-07-02 04:50:14

This project contains model comparison results.

- `preedit` branch: Original baseline codebase
- `beetle` branch: Beetle model's response
- `sonnet` branch: Sonnet model's response
- `rewrite` branch: Rewritten codebase


This project is the early start to a 3D physics simulator/engine using OpenGL.

# Prompt that was provided to AI
This program loads a cube geometry from a file, but instead of loading geometry from disk I want it to procedurally generate the geometry at runtime. I want the function that generates the geometry to be able to generate regular polyhedra with up to 12 sides. For reference, the existing codebase loads the cube at launch with this code:

PhysicsObject cube;
cube.initializeObject(Resource_Directory "objects/Cube.object", vertexShader, fragmentShader, cube_material);


# External Libraries

This project uses a variety of external libraries. GLFW, GLEW, GLM, and STB (png processing) that have been included in the zip for the convenience of evaluating output by an agent.

# Running the program

Install these package if building on linux/wsl2
```
sudo apt update
sudo apt install libglu1-mesa-dev
sudo apt install libglm-dev
```

From the root folder in linux/wsl2 build with
# Create a build directory (recommended out-of-source build)
```
mkdir build
cd build
```
# Build Linux
## Configure the project (generates build files)
`cmake ..`

## Build the project
`make`

## Or alternatively, use cmake to build (works with any generator)
`cmake --build .`

## Run (from the build folder)
`.Physics_Simulator`

## Build Windows
```
mkdir build
cd build
```
## Configure the project (generates build files)
`cmake ..`

# build
`cmake --build .`

Run the compiled executable at ./build/Debug/Physics_Simulator.exe

When the program is running properly, you should see a red ground plane, and a blue dodecahedron that drops to the ground and bounces.
