# Lunar Lander 2.0.0

Independent C11/Vulkan 1.4 vector arcade game inspired by Lunar Lander. Not an Atari ROM or emulator.

## Build (Fedora)

```bash
sudo dnf5 install gcc cmake ninja-build vulkan-headers vulkan-loader-devel glfw-devel glslc vulkan-tools vulkan-validation-layers
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/lunar_lander
```

Requires Vulkan 1.4, dynamic rendering, synchronization2, maintenance4, swapchain support and a graphics/compute/present queue. Shaders are compiled with glslc at build time.

## Controls

- Left/Right: rotate; Up: 50% thrust; Space: full thrust.
- Enter: next level after landing, restart after crash. Esc: quit.
- Land on yellow pads (1x, 2x, 5x); absolute angle < 0.15 rad, horizontal speed < 8 units/s, descending speed <= 12 units/s. Fuel replenishes each level. Empty fuel causes ballistic flight.
- HUD numeric fields, from left to right: score, fuel, altitude, horizontal velocity, vertical velocity. Window title provides labels. Automatic camera zoom approaches 2x near the surface. Logical resolution 1280x720.

## Architecture

CPU handles input, frame timing, swapchain and submission. A persistent coherent host-visible SSBO holds GPU-authoritative game state and input fields. `scene.physics` runs fixed 120 Hz substeps, procedural terrain generation, fuel, collision, scoring and level progression. Physics uses one invocation because successive integration steps are dependent. CPU reads telemetry only after queue completion; no CPU physics is used by the game executable.

`scene.comp` uses eight workgroups of 64 invocations. Terrain segments and stars are generated independently. Atomic append of pairs of vertices into a device-local buffer produces a compact line list and indirect vertex count. `vkCmdFillBuffer` resets the indirect command, then synchronization2 orders transfer/physics writes before geometry generation. A second barrier orders compute writes before vertex input and indirect draw. Dynamic rendering and FIFO presentation complete the frame. Numeric HUD, fuel bar, pad markers, flame and crash burst are generated on GPU. Camera transform is computed by the geometry shader (compute stage).

One frame in flight with queue-idle synchronization is deliberately retained for safe mapped state access; it is not an optimized asynchronous multi-frame pipeline. Geometry capacity is 8192 vertices; current scene is bounded far below this. Physics collision uses sampled hull points, not swept collision detection. No audio, animated particle system, prefix-sum implementation or GPU timestamp benchmark is included. Atomic append is used instead of prefix sum.

## Validation

```bash
VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation ./build/lunar_lander
```

`src/game.c` is a CPU reference used only by the test executable. The reference smoke tests pass with GCC. These do not validate the actual GPU shader. Vulkan/GLFW headers and glslc are unavailable in the generation environment; full build, shader compilation, visual inspection and GPU runtime validation remain outstanding. This is a source release candidate, not a certified tested binary.
