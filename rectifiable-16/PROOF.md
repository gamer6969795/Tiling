# Sixteen results on rectifiable polyominoes

Computer-assisted proofs. All rotations and reflections are allowed. `verify16.py` reproduces every computation below; its output is `verify16.log`.

## Theorem 1 (fewest colors)
For each of the twelve pieces in the table, the fewest colors of a rectangle tiling (copies sharing an edge differ) is 3.

**Upper bound.** For each piece, a tiling stored in the catalogue was checked for exact cover, and a proper 3-coloring of it was found.

**Lower bound.** Suppose an a x b rectangle has a properly 2-colored tiling. One color is a special case: it is covered by the same search.

*Band sweep.* Fix h and suppose the rectangle has height at least h. Keep only the top h rows (the band), and replace each copy meeting the band by its part inside it. Order these parts by their first band cell, reading column by column from the left wall, top to bottom, and add them in that order. Then:

1. Each part added covers the first band cell not yet covered, because an earlier uncovered cell would belong to a part that comes earlier.
2. It overlaps no earlier part and has no edge-neighbor of its own color among the earlier parts.
3. What can be added later depends only on the *state*: the colors of the covered cells from the first unfinished column rightward, plus the colors in the preceding column. The search keeps those only beside uncovered cells, since only these can still matter. States are taken up to swapping the colors.
4. When the last part is added, the band is full up to the right wall and nothing extends past it. Call this a *flat* state.

The search explores every state reachable by moves obeying 1 and 2. It ignores the rows below the band, the right wall, and whether the hidden part of a copy crosses the left wall. This only admits more moves. Hence, if the reachable set is finite and contains no flat state, no rectangle with a side of length at least h has a 2-colored tiling.

*Thin rectangles.* The same search with a hard wall below row g, so that whole copies must fit, is exact for rectangles of height g and any width. No flat state means none has a 2-colored tiling.

*Conclusion.* If the band search at h and the strip searches at every g < h all end without a flat state, every rectangle is excluded: it has a side of length at least h, or its height is some g < h. This happens for all twelve pieces. Two colors are therefore impossible. QED

| Piece | h | States, band h | States, strips g = 1..h-1 | 3-colored tiling |
|---|---|---|---|---|
| f040 | 3 | 26 | 1, 3 | 10x10 |
| e0c040 | 3 | 20 | 1, 1 | 12x13 |
| f060 | 3 | 5 | 1, 2 | 12x12 |
| f8f020 | 4 | 21 | 1, 1, 3 | 5x8 |
| f0f8c080 | 5 | 34 | 1, 1, 1, 3 | 12x12 |
| f8fc80 | 6 | 44 | 1, 1, 3, 3, 6 | 12x12 |
| ff7e3c18 | 5 | 5 | 1, 1, 1, 2 | 10x8 |
| fffefc1810 | 6 | 16 | 1, 1, 1, 1, 3 | 12x8 |
| xff00.ff80.c000.8000 | 9 | 73 | 1, 1, 1, 3, 3, 4, 5, 11 | 16x20 |
| xff80.7e00.7800.2000 | 3 | 16 | 1, 1 | 20x10 |
| xffc0.ff80.3f00.3e00.0c00.0800 | 7 | 41 | 1, 1, 1, 1, 1, 3 | 11x12 |
| xfff0.ffe0.3fc0.3f80.0f00.0e00 | 7 | 11 | 1, 1, 1, 1, 1, 3 | 12x15 |

## Theorem 2 (orders)
The bar pieces with 28, 36, 44 and 52 cells have orders 16, 20, 24 and 28.

**Upper bound.** Tilings of 28x16, 36x20, 44x24 and 52x28 by 16, 20, 24 and 28 copies were found and checked cell by cell.

**Lower bound.** A rectangle tiled by k copies of an n-cell piece has area kn. Both sides are at least 3, the shorter side of the piece's bounding box. For each k below the claimed order, this leaves finitely many rectangles W x H with WH = kn and W >= H >= 3. Each was shown to have no tiling in two independent ways:

- a SAT solver (CaDiCaL), given one variable per placement and the condition that every cell is covered exactly once, reported unsatisfiable;
- the catalogue's own `rect_tiler.cpp`, an exhaustive column search, ran to completion without a tiling.

| Piece | Cells | Order | Smaller rectangles excluded | Tiling |
|---|---|---|---|---|
| xfff8.fffc.8000 | 28 | 16 | 70 | 28x16 |
| xffff80.ffffc0.800000 | 36 | 20 | 133 | 36x20 |
| xfffff8.fffffc.800000 | 44 | 24 | 121 | 44x24 |
| xffffff80.ffffffc0.80000000 | 52 | 28 | 154 | 52x28 |

No rectangle was left undecided. QED

## What the proofs rely on
The correctness of the programs. Theorem 1 rests on `band.cpp`; ten of its twelve lower bounds were also obtained by a separate SAT corner argument (all but f040 and xffc0.ff80.3f00.3e00.0c00.0800; script `sat_corner_colors.py`). Theorem 2 rests on either of its two programs. Nothing here has been formalized in a proof assistant.

## Running it
    git clone https://github.com/drakou111/RectifiablePolyominoes
    pip install python-sat
    g++ -O3 -std=c++20 -o band band.cpp
    g++ -O3 -std=c++20 -o rect_tiler RectifiablePolyominoes/tools/cpp/rect_tiler.cpp
    python3 verify16.py RectifiablePolyominoes

`rect_tiler.cpp` and the stored tilings belong to the catalogue and are read from its own repository, so they are not copied here.
