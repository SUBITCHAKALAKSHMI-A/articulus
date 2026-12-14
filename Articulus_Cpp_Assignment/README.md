# Articulus C++ Graphics Assignment

This package contains two independent Visual Studio C++ projects for the mandatory tasks.

## Contents
- `Problem1_CircleRasterization`: mouse-drag circle rasterization on a 20 x 20 grid.
- `Problem2_BestFitCircle`: click-to-toggle points and algebraic least-squares circle fitting (`G`); clear (`C`).
- `Common`: shared GLUT canvas, grid model, geometry helpers and circle-fitting implementation.

## Requirements
- Windows and Visual Studio with the Desktop development with C++ workload.
- FreeGLUT/GLUT development files compatible with the selected platform: `GL/glut.h`, `glut32.lib`, and matching runtime DLL if required.
- OpenGL and GLU Windows SDK libraries.

The company starter package was not attached to this conversation. Therefore this is a self-contained starter implementation based on the supplied written specification, not a patch to the company's original Canvas classes. Compare/merge with the official starter before submission if required.

## Build
1. Install a GLUT/FreeGLUT development package matching the target architecture.
2. Open either `.vcxproj` file.
3. Set `GLUT_INCLUDE_DIR` and `GLUT_LIB_DIR` to the package's include and library directories.
4. Select Win32/x64 and build.
5. Ensure the matching GLUT runtime DLL is beside the executable or on `PATH`.

The projects use the Visual Studio 2022 `v143` toolset and C++14. Retarget if using another Visual Studio version.

## Controls
### Problem 1
Hold left mouse, drag from the desired center to set radius, then release. A new drag clears the previous result. Blue points are selected raster points; thick blue is the requested circle; thin red circles show minimum and maximum selected-point radii.

Rasterization divides the circumference into 72 angular sectors and retains the grid point with the smallest radial error in each sector.

### Problem 2
Left-click near a grid point to toggle it. Press `G` to calculate/display the least-squares circle. Press `C` to clear selected points and the fitted circle.

The fitter solves `x² + y² + A*x + B*y + C = 0` using Gaussian elimination with partial pivoting, then derives the center and radius. Invalid or singular fits are rejected.

## Limitations
The normal-equation algebraic fit may be less numerically robust for badly scaled or nearly collinear points. Extra-credit ellipse fitting is not included. GLUT paths and builds still need verification on the target machine.
