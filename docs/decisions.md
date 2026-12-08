# Archetecture

## Native Core

The core is plain cpp, completely divorcable from Godot.

## Godot Integration

GDExtension is the boundary between core and Godot.

## Build Systems

Cmake is the initial build system for native core and CLI,
Godot extension build workflow validated seperately

## Framework and game seperation

Framework code lives FULLY OUTSIDE game-specific folders.

The framework must be buildable and testable without a game.

