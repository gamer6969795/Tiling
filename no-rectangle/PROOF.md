# Six pieces that tile no rectangle

**Theorem.** `fcc0c0c0`, `xfff0.8000.8000`, `xff80.e000.e000`, `xfff8.8000.8000`, `xfffc.8000.8000` and `xfffe.8000.8000` tile no rectangle. All rotations and reflections are allowed. The proof is computer-assisted; `verify_no.py` reproduces it and `verify_no.log` is its output.

## Argument A: corner and thin rectangles (all six pieces)
Fix the number D from the table.

*Both sides at least D.* The D x D square in a corner of the rectangle is covered by copies that do not cross the two walls meeting there. Allow copies to leave the square freely on its other two sides, which only admits more arrangements. Give each placement a variable, and require every cell of the square to be covered exactly once and every cell outside it at most once. Three SAT solvers (CaDiCaL, Glucose, MiniSat) report that this has no solution.

*Some side shorter than D.* Take that side as the height g. A sweep along the rectangle, always covering the first empty cell in column order, reaches finitely many states, where a state is the pattern of covered cells ahead of that cell. If a rectangle of height g and any width had a tiling, the sweep would reach a state with everything covered up to a straight edge. The full search finds no such state for any g from 1 to D - 1. QED

## Argument B: all widths at once (five pieces)
Let L(r) be the set of bottom edges left by fillings of the first r rows of a strip between two walls, over all widths together. An edge is written as a word with one letter per column, recording which lower cells of that column are already covered. Every copy covering a new cell of row r has its top row in row r, so L(r) follows from L(r - 1) by a finite-state step, and each L(r) is kept exactly as a minimal finite automaton.

A tiled rectangle of height at least r leaves an edge in L(r), and one of height exactly r leaves the flat edge. No flat edge appeared, and L(r) became empty at the row shown. So no rectangle of any size exists. QED

| Piece | Cells | A: corner D | A: heights excluded | B: empty at row |
|---|---|---|---|---|
| fcc0c0c0 | 12 | 20 | 1-19 | 10 |
| xfff0.8000.8000 | 14 | 14 | 1-13 | 4 |
| xff80.e000.e000 | 15 | 19 | 1-18 | not finished |
| xfff8.8000.8000 | 15 | 16 | 1-15 | 4 |
| xfffc.8000.8000 | 16 | 17 | 1-16 | 4 |
| xfffe.8000.8000 | 17 | 18 | 1-17 | 4 |

The two arguments use separate programs. `sweep.cpp` has an optional shortcut for closed pockets; it is switched off in every run behind this proof. Nothing here has been formalized in a proof assistant.

## Running it
From this folder:

    pip install python-sat
    g++ -O3 -std=c++20 -o sweep sweep.cpp
    g++ -O3 -std=c++20 -o allwidths allwidths.cpp
    python3 verify_no.py
