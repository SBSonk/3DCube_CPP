## FINALS SUBMISSION 
## https://github.com/SBSonk/AppMathFinalsBackup

Post from above ^ pertaining to this repo.
> Originally wanted to do a basic bare c++ game engine implementation for this but ended up running short on time. The repo for that is:

>ECS, Material loading, opengl rendering, input handling, shader compiling, rudimentary physics, matrix transformations were already implemented here but had to suddenly transfer to this repository as I figured I wasn't gonna have enough time implementing the rest of the gameplay as I had spent the past week setting up the boilerplate for the project and tackling another topic I haven't previously handled which was text rendering using a texture atlas.

## 3DCUBE
- Basic platformer movement implementation heavily inspired by Super Mario 64 in C++.

### Dependencies:
- SDL2 / OpenGL / GLAD Loader | Rendering
- GLM
- nlohmann/json | Json asset parsing

### Examples:
- https://drive.google.com/file/d/1wohctvH2BHnfiWwZUYHp9mldRwYb6MSB/view?usp=drivesdk (Basic Rendering, UNFINISHED, FINALS SUBMISSION)

## How to Build

1. **Clone the Repository:**
   ```sh
   git clone https://github.com/SBSonk/3DCube_CPP.git
   cd 3DCube_CPP
   ```

2. **Install Dependencies**
Ensure you have the necessary tools needed to build the project:
   - CMake
   - MSVC Build Tools 

3. **Run CMake**
    ```cmake -S . -B build```
    
4. **Build the project**
    ```cmake --build build```

5. **Run the executable**
    ```
    cd ./build/Debug
    ./spinning-shapes.exe
    ```

### Materials & Shaders

Materials are defined as `.json` files stored in `assets/materials/` and are automatically discovered, parsed, and compiled at startup via `RendererSystem::CompileShaders()`.

Each material JSON file requires three string fields:
- `name` — Unique identifier used to look up the compiled shader program at runtime (e.g., `"BASE"`).
- `vertex_path` — Path to the vertex shader GLSL file.
- `fragment_path` — Path to the fragment shader GLSL file.

Note: Material indexes are currently stored as `std::string` types but should be transitions into hashed ints later on.

**Example (`assets/materials/base.json`):**
```json
{
    "name": "BASE",
    "vertex_path": "src/rendering/shaders/vertex.glsl",
    "fragment_path": "src/rendering/shaders/frag.glsl"
}
```

### References:
- [Make spinning 3D shapes in SDL2 and OpenGL | Hadi](https://hadicya.dev/part-1-make-spinning-3d-shapes-in-sdl2-and-opengl)
- [A Simple Entity Component System (ECS) [C++] | Austin Morlan](https://austinmorlan.com/posts/entity_component_system/);
- [Fix Your Timestep! | Glenn Fiedler](https://gafferongames.com/post/fix_your_timestep/)
- [Generating Meshes of a Sphere | Daniel Sieger](https://danielsieger.com/blog/2021/03/27/generating-spheres.html)
