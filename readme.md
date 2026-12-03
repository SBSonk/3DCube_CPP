## 3DCUBE
- Basic platformer movement implementation heavily inspired by Super Mario 64 in C++.

### Dependencies:
- SDL2 / OpenGL / GLAD Loader | Rendering
- GLM

### Examples:
- TBA

## How to Build

1. **Clone the Repository:**
   ```sh
   git clone https://github.com/yourusername/3DCube_CPP.git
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

### References:
- [Make spinning 3D shapes in SDL2 and OpenGL | Hadi](https://hadicya.dev/part-1-make-spinning-3d-shapes-in-sdl2-and-opengl)
- [A Simple Entity Component System (ECS) [C++] | Austin Morlan](https://austinmorlan.com/posts/entity_component_system/);
- [Fix Your Timestep! | Glenn Fiedler](https://gafferongames.com/post/fix_your_timestep/)
- [Generating Meshes of a Sphere | Daniel Sieger](https://danielsieger.com/blog/2021/03/27/generating-spheres.html)
