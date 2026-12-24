# Four pieces that need four colors

**Theorem.** The fewest colors of a rectangle tiling (copies sharing an edge differ) is 4 for `f8e0e0`, `fefe80`, `fefe8080c0` and `fcf0f0`. All rotations and reflections are allowed. The proof is computer-assisted; `verify4.py` reproduces it and `verify4.log` is its output.

**Upper bound.** The adjacency graph of a tiling is planar, so 4 colors suffice. A stored tiling of each piece was also 4-colored directly.

**Lower bound.** Suppose a rectangle has a properly 3-colored tiling (using fewer colors is included). Argument B excludes it for all four pieces; for the first three, Argument A excludes it as well.

*Thin rectangles (both arguments).* For a fixed height g and any width, the exact colored sweep of [Theorem 1](../rectifiable-16/PROOF.md), run with 3 colors, finds every reachable state and no flat one. This was done for every g in the column "Strips".

*Argument A: the corner.* If both sides are at least D, the D x D square in a corner is covered by copies that stay inside the two walls meeting there. Copies may leave the square on its other two sides. Two edge-adjacent cells of the square have the same color exactly when they lie in the same copy. A SAT solver shows that no such 3-colored covering exists. Any other rectangle has a side below D and is excluded by the strips. As a control, the same covering problem with 4 colors is solvable.

*Argument B: the band.* The colored band sweep of Theorem 1, run with 3 colors on the top h rows, reaches no flat state. This excludes every rectangle with a side of at least h, and the strips exclude the rest. QED

| Piece | Corner D | Band h | Band states | Strips |
|---|---|---|---|---|
| f8e0e0 | 10 | 9 | 1275 | 1-9 |
| fefe80 | 12 | 15 | 370860 | 1-14 |
| fefe8080c0 | 11 | 11 | 1305 | 1-10 |
| fcf0f0 | not used | 7 | 1513 | 1-6 |

Every sweep (bands and strips) was run with two programs: `../rectifiable-16/band.cpp` and `packed.cpp`, a compact version with one extra rule that discards closed pockets whose size is not a multiple of the piece size. They share the same method, and both agree on every case. State counts are from `band.cpp`. Nothing here has been formalized in a proof assistant.

## Running it
From this folder:

    git clone https://github.com/drakou111/RectifiablePolyominoes
    pip install python-sat
    g++ -O3 -std=c++20 -o ../rectifiable-16/band ../rectifiable-16/band.cpp
    g++ -O3 -std=c++20 -o packed packed.cpp
    python3 verify4.py RectifiablePolyominoes
