# Second check of the color results

`colw.cpp` is an independent proof of the lower bounds in [rectifiable-16](../rectifiable-16/PROOF.md) (12 pieces need 3 colors) and [four-colors](../four-colors/PROOF.md) (4 pieces need 4 colors).

**Method.** For a fixed number of colors, let L(r) be the set of colored bottom edges left by properly colored fillings of the first r rows of a strip between two walls, over all widths together. Each column records the color of its cell in row r and the colors of its covered cells below. Every copy that covers a new cell of row r has its top row there, so L(r) follows from L(r - 1) by a finite-state step, and each L(r) is kept as a minimal finite automaton. Copies that share an edge must differ in color.

A tiled and colored rectangle of height r leaves an edge with nothing covered below in L(r), and a taller one leaves some edge in L(r). If no such flat edge appears and some L(r) is empty, no rectangle has a coloring with that many colors.

**Result.** L(r) becomes empty for all sixteen pieces, after at most 12 rows. As controls, the program finds a colored rectangle for nine pieces where one is known. Output: `check_all.log`.

The program supports at most 3 colors.

    pip install python-sat
    g++ -O3 -std=c++20 -o colw colw.cpp
    python3 check_all.py
