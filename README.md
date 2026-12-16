# Graphics925

Your Computer Graphics samples. Each sample is a small Vulkan program; they all
live in one `samples` program that opens a **sample browser**: pick a sample,
it runs in the window, and Escape brings you back to the list.

The Vulkan setup (window, instance, device, swapchain, frames in flight,
synchronisation, ImGui) is done by **RomulanLib**, a git submodule in
`external/RomulanLib`. You write what happens inside a frame. RomulanLib gets
bug fixes and new features during the course; you pull them with one command
(see "Updating RomulanLib").

## Toolchain

RomulanLib uses C++23 with modules and `import std`, which are still new in
the tools, so the toolchain is **not** flexible. Versions on the course's
development machine (2026-11-23):

| Component | Version | Notes |
|---|---|---|
| OS | Windows 11 ARM64 | Tested on NVIDIA RTX Spark N1X. |
| Visual Studio | Community 2026, **18.12** | Workload *Desktop development with C++*. Gives MSVC, CMake and Ninja. |
| MSVC toolset | **14.52** | |
| CMake | **4.2 or 4.3** (4.3.1 here) | CMake 4.4 also works. Older ones cannot do `import std`. |
| Generator | **Ninja Multi-Config** (Ninja 1.13.2) | Set by the presets. The Visual Studio generator cannot build modules with `import std`. |
| IDE | CLion (its bundled CMake must be 4.2+), or the VS ARM64 Developer PowerShell | Visual Studio itself cannot open this project (generator above). |
| Vulkan SDK | **1.4.357.0** or newer | Provides slangc (2026.13 minimum), which compiles the shaders, and the validation layers. |
| vcpkg | any recent checkout | `VCPKG_ROOT` must point to it. |
| GPU driver | **latest** from NVIDIA / AMD / Intel | RomulanLib needs Vulkan 1.4 and recent extensions (shader objects, descriptor heap). If your GPU cannot run it, the program shows a message box listing what is missing. Update the driver first. |

## Setup (once)

1. Install Visual Studio 2026 (C++ workload), the Vulkan SDK and CLion.
2. Install vcpkg and set the environment variable `VCPKG_ROOT` to its folder:
   ```bash
   git clone https://github.com/microsoft/vcpkg C:/dev/vcpkg
   C:/dev/vcpkg/bootstrap-vcpkg.bat
   ```
   then *Edit the system environment variables* > `VCPKG_ROOT` = `C:\dev\vcpkg`,
   and restart CLion.
3. Long paths: `git config --global core.longpaths true`.
4. Clone **with the submodules**, into a **short path**:
   ```bash
   git clone --recurse-submodules <your repository URL> C:/dev/graphics
   ```
   If you already cloned without them: `git submodule update --init --recursive`.

## Build and run

**CLion**: *Settings > Build, Execution, Deployment > Toolchains*: put the
**Visual Studio** toolchain first. Open the folder and choose a profile:

| Profile | Build folder | Use it for |
|---|---|---|
| **Debug (ARM64)** | `cmake-build-vscode-arm64-debug` | native build; Vulkan validation layers on |

Pick **Debug (ARM64)**, then choose **Graphics925: Hello Triangle** in the run
configurations and press **Play**. CLion builds the `samples` target first and
starts `hello_triangle` from the project root, where the staged shaders and
assets can be found. To open the sample browser instead, remove
`--sample hello_triangle` from that run configuration's program arguments.

**Visual Studio Code**: install the *CMake Tools* and *C/C++* extensions, then
open this folder. In the CMake sidebar or Command Palette, select the
**Debug (ARM64)** configure and build presets.
Choose **Run and Debug > Graphics925: Hello Triangle** (or press F5); VS Code
builds the active preset before launching `hello_triangle`. To return to the
sample browser, remove `--sample hello_triangle` from `.vscode/launch.json`.
The workspace setting in `.vscode/settings.json` points `VCPKG_ROOT` to
`C:/vcpkg`; change it there if vcpkg is installed elsewhere. The integrated
terminal opens as **Graphics925 ARM64 Developer PowerShell**, which loads the
Visual Studio CMake, Ninja and MSVC tools. If a terminal was already open,
create a new one to use this profile. CMake Tools is pinned to Visual Studio's
CMake 4.3.1 because CMake 4.5 is not yet supported by RomulanLib's `import std`
configuration.

The preset installs the manifest's existing ARM64 libraries and passes
vcpkg's `--allow-unsupported`
because Tracy does not officially support Windows ARM64; profiling remains
off. This native build was tested on the RTX Spark N1X: the 200-frame
Hello Triangle test completed in 3.7 seconds.

**The first configure installs the libraries with vcpkg and takes 15-30
minutes.** Do it before class. Later configures take seconds.

**Command line**: in the **Graphics925 ARM64 Developer PowerShell** terminal:

Visual Studio may replace `VCPKG_ROOT` while its Developer Shell starts. The
workspace terminal profile restores it to `C:\vcpkg` afterward. If you start
the Developer Shell manually, set `VCPKG_ROOT` only after loading it:

```powershell
. 'C:\Program Files\Microsoft Visual Studio\18\Community\Common7\Tools\Launch-VsDevShell.ps1' -Latest -Arch arm64 -HostArch arm64 -NoLogo
$env:VCPKG_ROOT = 'C:\vcpkg'
```

Close and reopen any terminal that was already running before using the
updated profile.

```powershell
cmake --preset arm64-debug
cmake --build --preset arm64-debug --target samples
.\cmake-build-vscode-arm64-debug\Debug\samples.exe
```

`samples.exe` options:

| Command | Does |
|---|---|
| `samples` | the browser |
| `samples --sample hello_triangle` | start directly in one sample (handy for debugging) |
| `samples --sample hello_triangle --test` | run it 200 frames, save frames 2 and 200 to `screenshots/`, exit |
| `samples --test-cycle` | the same for every sample |
| `samples --list` | print the sample ids |

## What is where

```
src/main.cc                     the sample list: one registry.Add<...>() per sample
samples/<id>/                   one folder per sample
  <id>.cppm                     its C++ module: a class deriving romulan::Sample
  *.slang                       its shaders -> <build>/data/shaders/<id>/<file>.<Entry>.spv
samples/hello_triangle/         course 1: the render loop and a triangle
assets/                         textures, models... copied to <build>/data/
external/RomulanLib/            the framework (do not edit, see below)
external/GPR925_EngineLib/      maths library (vectors, matrices, fixed point), target EngineLib
CMakeLists.txt                  the build; you should not need to change it
AGENTS.md                       instructions for AI coding assistants
```

## Writing a sample

A sample is a class deriving `romulan::Sample`:

```cpp
class MySample final : public romulan::Sample {
 public:
  void Begin() override;                    // once: load shaders, create buffers
  void Update(float dt) override;           // every frame, CPU work
  void Draw(vk::CommandBuffer cmd) override;  // every frame, record draw commands
  void OnGui() override;                    // every frame, ImGui widgets
  void End() override;                      // once, at the end
};
```

When `Draw(cmd)` runs, `cmd` is recording and **rendering to the swapchain image
has already begun** (cleared, with a depth attachment). Bind your shaders, set
the dynamic state, draw. Do not call `beginRendering`/`endRendering` yourself.
RomulanLib ends the pass, draws ImGui, submits and presents.
`samples/hello_triangle/hello_triangle.cppm` explains every call.

To add a sample:

1. Create `samples/my_sample/my_sample.cppm` (`export module samples.my_sample;`)
   and its `.slang` file(s) in the same folder.
2. Add it to `src/main.cc`:
   ```cpp
   import samples.my_sample;
   ...
   registry.Add<samples::MySample>({
       .id = "my_sample",          // = the folder name
       .title = "My Sample",
       .description = "What it shows, in one line.",
       .course = "Course 2 - ...",
   });
   ```
3. Build. The new folder is picked up automatically.

Load a shader with `romulan::ShaderPath("my_shader.VertexMain.spv")`: it
looks in the running sample's folder.

## Updating RomulanLib

```bash
git submodule update --remote external/RomulanLib
git add external/RomulanLib
git commit -m "Update RomulanLib"
```

Then rebuild. `external/RomulanLib/CHANGELOG.md` says what changed and whether
you need to do anything (usually nothing).

**Do not edit files in `external/RomulanLib`.** Your change would conflict
with the next update. If you find a bug in it, tell your teacher (or open an
issue on SAE-Geneve/RomulanLib) with the log and the steps to reproduce.

## Things that will bite you

- **The first configure is slow** (vcpkg). Do it at home, before class.
- **Long paths break the build** on Windows: keep the project in a short folder
  (`C:/dev/graphics`) and set `core.longpaths` (Setup step 3). Symptoms:
  `Filename too long` while cloning, `C1083` on a `.ddi` file while building.
- **`.id` must match the folder name.** Otherwise the log says
  `shader '...' does not exist` and the sample draws nothing.
- **Warnings are errors** (`/W4 /WX`, `romulan_enable_warnings` in
  `CMakeLists.txt`). Fix the code the warning points at; do not turn the
  warning off. `C4100: unreferenced parameter`, for example, means: use the
  parameter, or leave its name out (`void OnResize(vk::Extent2D) override`).
- **Validation messages are bugs.** In Debug, the Vulkan validation layer
  prints `VUID-...` messages in the console. Read them: the VUID names the
  rule you broke, and searching for it finds the spec paragraph.
- **Shader objects: every state must be set.** A missing `cmd.setXxx(...)`
  before a draw is a VUID naming the state. `romulan::SetDefaultDynamicState`
  sets the common ones; `hello_triangle` sets the rest.
- **Slang matrices: `mul(M, v)`, never `M * v`.** `*` is element by element.
- **`SV_VulkanVertexID`, not `SV_VertexID`**, in vertex shaders.
- **The swapchain is sRGB.** Do not apply `pow(colour, 1.0 / 2.2)` at the end
  of a fragment shader as OpenGL tutorials do; the hardware already does it.
- **`include(.../import_std.cmake)` must stay above `project()`** in
  `CMakeLists.txt`.
