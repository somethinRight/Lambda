# Archetecture

## Outline

The core is plain cpp, completely divorcable from Godot.

GDExtension is the boundary between core and Godot.

Cmake is the initial build system for native core and CLI,

Godot extension build workflow validated seperately

Framework code lives FULLY OUTSIDE game-specific folders.

The framework must be buildable and testable without a game.

## Spike A: Two MultiplayerScenes in one process

Created a unit test for byte-transfer over two MultiplayerScenes within the same process. 

After testing, and reading on documentation, my current plans for server architecture
seem more than feasible going forward.

