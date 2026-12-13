# 2D Boat Animation

A small 2D animation written in C++ with OpenGL and freeglut.

The scene has a sky, a sea, a sun and a sailboat. The boat sails to the right,
turns back at the edge of the window, sails to the left and turns back again,
over and over.

## What is in the code

- `main.cpp` holds the whole project.
- `display()` draws the scene: sky and sea in one block, the sun as an eight
  point polygon, then the boat (hull, mast and sail) drawn inside a
  `glPushMatrix` / `glTranslatef` / `glPopMatrix` block so the boat moves
  without moving the rest of the scene.
- `TimerFunction()` is the animation. A GLUT timer runs it about 60 times a
  second. It adds `0.08` to the boat's X position while it is heading right and
  flips the direction at `+8.0`; heading left it subtracts `0.08` and flips back
  at `-8.0`.
- `init()` sets the background colour and the coordinate system:
  `gluOrtho2D(-10, 10, -7.5, 7.5)`.
- `main()` creates an 800x600 double buffered window called "Boat" and starts
  the GLUT loop.

## Build (Visual Studio + freeglut)

1. Install freeglut. The easiest way in Visual Studio is the `freeglut` NuGet
   package, or add the freeglut headers, import library and DLL by hand.
2. Create an empty C++ project and add `main.cpp` to it.
3. Link `freeglut.lib`, `opengl32.lib` and `glu32.lib`.
4. Build and run.

The window opens at 800x600 and the boat starts moving immediately.
