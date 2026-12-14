# Algorithm Explanation

## Shared 20 x 20 grid
The grid contains 400 regularly spaced points. Each point's screen coordinate is computed from a fixed margin and uniform horizontal/vertical spacing. A nearest-point scan checks all 400 points and accepts a click only within the supplied threshold.

## Problem 1: Circle rasterization
Mouse-down stores the cursor coordinate as the center. Mouse motion computes the Euclidean distance from that center to the cursor. On release, each grid point is assigned an angle around the center and radial error `abs(distance - radius)`. The nearest candidate in each of 72 angular sectors is selected. The minimum and maximum selected-point distances define the inner and outer circles. A new mouse-down clears the old result.

## Problem 2: Least-squares circle
The circle equation is expanded to `x² + y² + A*x + B*y + C = 0`. For each selected point, the linear observation is `A*x + B*y + C = -(x²+y²)`. Summing products constructs the 3 x 3 normal-equation system. Gaussian elimination with partial pivoting solves for A, B and C. The center and radius are `(-A/2, -B/2)` and `sqrt((A²+B²)/4-C)`. Singular or invalid results are rejected.

## Numerical considerations
Normal equations can amplify conditioning problems. Partial pivoting and finite/positive-radius checks reduce obvious failures but do not make the method robust for every nearly-collinear point set. A production-grade implementation could use QR or SVD.
