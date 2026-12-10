# Lambda

![Version](https://img.shields.io/badge/dynamic/json?url=https%3A%2F%2Fraw.githubusercontent.com%2FsomethinRight%2FLambda%2Frefs%2Fheads%2Fmain%2Fversions.json&query=%24.framework_version&&label=Version) ![Core Tests](https://github.com/somethinRight/Lambda/actions/workflows/ci.yml/badge.svg)


A Source 2 inspired game framework build in godot.

## Project Goals

- Seperate framework code from game code
- Native cpp core independent of godot
- GDExtension to bridge cpp and gdscript
- Support source and compiled content
- Build toward server authoratatice multiplayer.
- FRAMEWORK MUST BE REUSABLE!!!!

## Status

### Slice 0: Foundations

Goal: build, CI, the determinism foundation, the console, and answers to the questions that could force a redesign. 
Do tasks 0.1 to 0.4 first; the spikes and the console can then proceed in parallel. 
A spike that fails triggers a design change recorded in this outline before Slice 1 starts.

| Done | ID | Task | Size | Depends on | Done when |
|---|---|---|---|---|---|
| <ul><li>- [x] </li></ul> | 0.1 | Repo skeleton and build | S | none | A fresh clone builds core/, cli/ and extension/ with one command, and an empty Godot project loads the extension, on Windows and Linux | 
| <ul><li>- [x] </li></ul> | 0.2 | Pin versions | S | 0.1 | Godot minor version, godot-cpp commit, Lua version and compilers are recorded in one versions file that CI reads |
| <ul><li>- [x] </li></ul> | 0.3 | CI matrix | M | 0.1 | Windows and Linux jobs build everything, run tests, run ASan and UBSan (TSan on Linux), run the license check and a description-check stub; a failing job blocks merging |
| <ul><li>- [x] </li></ul> | 0.4 | Deterministic math and golden tests | M | 0.3 | Core math library (sqrt, sin, cos, atan2 and so on) with no libm dependence in prediction paths; no fast-math and FMA contraction off on every target; a golden output generated on Linux verifies bit-identical on Windows in CI |
| <ul><li>- [ ] </li></ul> | 0.5 | Spike A: two worlds in one SceneTree | M | 0.1 | Two SceneMultiplayer instances scoped to subtrees exchange raw bytes over loopback, with separate World3D and physics spaces, and a dedicated boot runs with no rendering dependencies. Pass: works as assumed on the pinned Godot version. Fallback: hidden server process |
| <ul><li>- [ ] </li></ul> | 0.6 | Spike B: bridge cost | M | 0.1 | Benchmark GDScript writing networked properties for 24 players plus 500 entities per tick through the batched typed bridge versus per-property calls. Target to validate: bridge writes under 1 ms per tick. Fallback: native owns more entity state |
| <ul><li>- [ ] </li></ul> | 0.7 | Spike C: lightmap bake from the CLI path | M | 0.1 | Bake a small scene through a windowless, GPU-backed Godot started by script, and try a software Vulkan driver on a CI runner. Record reproducibility and timing. Fallbacks: GPU CI runner, native baker later, or unbaked lighting early |
| <ul><li>- [ ] </li></ul> | 0.8 | Spike D: Lua 5.4 embed | M | 0.4 | Library whitelist, instruction hook, allocator cap and deterministic math substitution work, and a test suite gives identical output on Windows and Linux |
| <ul><li>- [ ] </li></ul> | 0.9 | Spike E: transport | S | 0.5 | Raw-byte channels over ENet (unreliable snapshots, reliable events) and a network-simulation wrapper (latency, jitter, loss) are measured for overhead |
| <ul><li>- [ ] </li></ul> | 0.10 | Convar registry and command dispatcher | L | 0.3 | Native registry with sides, flags and metadata; dispatcher with permission checks; config file parser; GDScript registration; Lua registration shape stubbed; unit tests |
| <ul><li>- [ ] </li></ul> | 0.11 | Console UI v1 (high priority) | L | 0.10 | In-game console with autocomplete, history, filtering, colored output, help, find and cvarlist, and per-convar documentation, working in a blank Godot project |
| <ul><li>- [ ] </li></ul> | 0.12 | Logging and profiler scopes | S | 0.3 | Logging channels with levels and colors routed to console and file; named, thread-aware profiler scopes with an overlay stub |
| <ul><li>- [ ] </li></ul> | 0.13 | Test harness skeletons | M | 0.3 | Native unit-test framework, a libFuzzer scaffold with one trivial parser, a headless GDScript test runner, and a scenario-harness skeleton that boots a headless server and client on loopback and exits cleanly |
| <ul><li>- [ ] </li></ul> | 0.14 | Localization routing and docs check | S | 0.10 | One lookup function (English only, token files) used by console strings; the description-required check for convars and commands runs in CI |

Exit Criteria:
- [ ] CI is green on Windows and Linux with every job listed in 0.3.
- [ ] Each spike (0.5 to 0.9) has a written result in docs/ with pass or fail, the numbers measured, and a decision. Any failure has a design change recorded in this outline.
- [ ] The cross-platform determinism golden test passes.
- [ ] The console is usable in a blank Godot project and in a game window.

### Slice 1: First Walk

Goal: You can build a box room with a spawn point in the editor, press Run, and walk, jump and strafe in it with client prediction, even under simulated latency and loss.

In scope: map source and compiled formats v0, brush geometry, compiler fast mode, world collision, movement core, two-world session on loopback, snapshot pipeline v0, prediction and reconciliation, net simulation, minimal editor with one-click run, scripted test client, debug draw v0.

Out of scope: Lua, entity I/O, schema export, PVS, nav and bots, lighting, models and textures beyond one default material, packs, multiple human clients, lag compensation, shell UI beyond the console, chat and voice, administration.

| Done | ID | Task | Size | Depends on | Done when |
| --- | --- | --- | --- | --- | --- |
| <ul><li>- [ ] </li></ul> | 1.1 | Source map format v0 | M | 0.3 | Text parser and writer in the core for brushes (plane sets) and entities (classname, origin, keyvalues) with GUIDs and a version header; round-trip tests; fuzz target; binary cache stubbed |
| <ul><li>- [ ] </li></ul> | 1.2 | Brush geometry | L | 1.1, 0.4 | Plane-defined convex solids become polygons through clipping with a documented epsilon policy; validity checks; UV generation; per-brush mesh output; tests for degenerate brushes; deterministic |
| <ul><li>- [ ] </li></ul> | 1.3 | Compiled map format and loader v0 | M | 1.1 | Chunked lumps (geometry, collision, entities), header, version and content hash; bounds-checked loader; fuzz target; byte-identical output across platforms |
| <ul><li>- [ ] </li></ul> | 1.4 | Compiler CLI v0 (fast mode) | L | 1.2, 1.3 | lambda-compile turns a source map into a compiled map with merged mesh chunks, collision and entity lumps, structured JSON-lines progress and errors, and exit codes |
| <ul><li>- [ ] </li></ul> | 1.5 | World collision v0 | L | 1.2, 0.4 | BVH over convex brushes; AABB hull trace and point or box queries; tests against brute force; golden determinism; exposed through the GDExtension |
| <ul><li>- [ ] </li></ul> | 1.6 | Movement core v0 | L | 1.5, 0.4 | Usercmd struct; ground and air acceleration, friction, gravity, jump and step handling; the modifier struct (gravity scale, jump count, air acceleration, auto-hop) with defaults; hook points defined as a no-op API; unit tests; cross-platform golden |
| <ul><li>- [ ] </li></ul> | 1.7 | Session and two-world scaffold | L | 0.5, 0.9 | GameSession with an offline loopback peer; server and client worlds; fixed tick loop; minimal connection states (connect, load, active); compiled map loaded into both worlds (server: collision and entities; client: meshes and collision); dummy-render server boot |
| <ul><li>- [ ] </li></ul> | 1.8 | Entity layer and snapshot pipeline v0 | L | 0.6, 1.7 | Base entity with server and client pair and index; hand-written networked-property schema; native state arrays, bridge and dirty bits; full snapshots then delta encoding with baselines and acks; client interpolation; player entity; versioned snapshot format; decoder fuzz target; frozen-state API in place with a pool size of one |
| <ul><li>- [ ] </li></ul> | 1.9 | Prediction v0 | L | 1.6, 1.8 | Usercmds generated from input actions and resent redundantly; client prediction on the shared movement core; reconciliation by replay on snapshot ack; prediction-error metric; correction smoothing |
| <ul><li>- [ ] </li></ul> | 1.10 | Net simulation and net graph v0 | S | 0.9, 1.8 | Convars for fake latency, jitter and loss; a graph of ping, loss, snapshot rate and correction size |
| <ul><li>- [ ] </li></ul> | 1.11 | Editor shell v0 | L | 1.1, 0.10 | Main-screen workspace with perspective and top orthographic views, grid and snapping, camera controls, selection, and a command-based undo and redo system |
| <ul><li>- [ ] </li></ul> | 1.12 | Editor tools v0 | L | 1.11, 1.2 | Block tool for box brushes, move and resize, delete, entity placement (player start), save and load of the source map, one default material |
| <ul><li>- [ ] </li></ul> | 1.13 | One-click compile and run | M | 1.4, 1.12, 1.7 | A Run button invokes the CLI, shows progress and errors in the editor, and launches the game process on the compiled map (relaunch on rerun; hot reload through map change comes in Slice 4) |
| <ul><li>- [ ] </li></ul> | 1.14 | Scripted test client | M | 1.7, 0.13 | A headless client sends scripted usercmds, used for second-player interpolation tests and scenarios |
| <ul><li>- [ ] </li></ul> | 1.15 | Debug tools v0 | S | 1.5, 1.9 | Debug-draw categories for world collision, player bounds and traces; a basic entity list; the tick-budget overlay |
| <ul><li>- [ ] </li></ul> | 1.16 | CI additions | M | all above | Map round-trip, compile golden, trace and movement cross-platform goldens, loopback integration test with latency and loss asserting convergence, and a first scenario (two clients walking scripted routes) |

Exit Criteria 
- [ ] A box room with a spawn point built in the editor can be run with one click, and the player can walk, jump and strafe-jump in it.
- [ ] With 100 ms simulated latency, 20 ms jitter and 2% loss, movement feels unbroken: median correction under 0.5 units, 99th percentile under 8 units, and only occasional corrections per minute while moving.
- [ ] A second scripted client moves smoothly (interpolated) from the first client's view.
- [ ] The compiled map is byte-identical across Windows and Linux builds, and the movement and trace goldens are bit-identical across platforms.
- [ ] CI is green on every job, and each fuzz target has run for its fixed budget without a crash.
- [ ] The console works in the editor and the game, with convars for net simulation and debug draw
