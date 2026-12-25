# fcfec080: unfinished proof that it tiles no rectangle

**Status: not proved.** Working notes from 24-25 December 2026, to be picked up later. Everything below is a single computer check unless marked otherwise.

## Why this piece
Exact least width of a strip (two side walls, closed top) whose first h rows can be filled, over all widths at once:

| Rows h | 11-18 | 19-26 | 27-34 |
|---|---|---|---|
| Least width | 26 | 42 | 58 |

So 8 more rows cost 16 more columns. If that held forever, w >= 2h - 10 and h >= 2w - 10 for any w x h rectangle, which forces both sides to be at most 10. All rectangles with a side up to 64 are already excluded (`../../no-rectangle/allwidths.cpp`, 64 rows completed with no flat edge). That also raises the least number of copies to 265, since both sides are at least 65.

## Edge pattern
Write the bottom edge after 8k rows as one number per column: the bit mask of covered cells below the row line. In deep fillings the edge consists of 8-wide blocks and flat stretches:

    left blocks    A = 3 3 3 3 3 3 1 0      B = 0 0 0 0 0 0 1 3
    right blocks   A' = 0 1 3 3 3 3 3 3     B' = 3 1 0 0 0 0 0 0   (mirror images)

- Loose family K: ( left blocks, flat stretch, right blocks ) repeated from wall to wall.
- Tight family K2: also, the innermost left and right blocks have opposite types (A with B', B with A'), flat stretches have length 2 mod 4, and a right block is directly followed by a left block only as A' A (a "seam").

**Goal.** Show that every edge in the family that can be filled further leads, 8 rows later, to an edge in the family. The leftmost 8 columns are then never flat, so no rectangle closes.

## Checks
| Claim | Program | Result |
|---|---|---|
| Start: any filling at least 11 rows deep has its row-8 edge in K | `closed_family.cpp`, START=flat AT=8 | holds, every width |
| Finish: from an edge in K, no flat edge within 20 rows | `closed_family.cpp`, START=K AT=0 | holds, every width |
| K leads to K, whole edge | `closed_family.cpp`, START=K AT=8 | not finished (too many states after row 12) |
| Same, starting edges of width up to 36 (20 rows deep) and up to 33 (28 rows deep) | `small_widths.py` | no escape |
| Same, in a window with free surroundings, for K and K2 | `window_step.py` | FAILS: a long chain of blocks can be read shifted by 3 columns |
| Next to a wall, the next block is aligned, for blocks 1 to 3 (edges in K2, 12 rows of lookahead) | `outward_step.py` without the straight-line condition | holds |

## What is left
1. **Chains of any length.** Run `outward_step.py`. It adds to the hypothesis that copies started in the 8 rows do not cross the lines between blocks. The contexts without a wall must come out ALWAYS ALIGNED. It was stopped before giving a result.
2. **Flat stretches and seams.** Between the two new blocks, show that the edge is flat, apart from seams. Only the seam A' A has been seen; others would have to be added to the family. A seam must also be shown to stay in place.
3. **Short flat stretches** (under 16 or so): show that they cannot be filled further.
4. Redo the Start check with K2 (Finish carries over, since K2 is part of K).
5. Confirm every step with a second program.

## Tried and rejected
A clean 8-thick border that can be peeled off every rectangle. It is false for wide strips: at a seam, copies cross the line 8 rows below the top.

## Running
    pip install python-sat
    g++ -O3 -std=c++20 -o closed_family closed_family.cpp
    START=flat AT=8 ./closed_family 40 6000000 200 "<orientations>"
    python3 outward_step.py

`<orientations>` lists the cells of each orientation as `x,y x,y ...`, separated by `|`; `orients(parse("fcfec080"))` in `../../rectifiable-16/lib.py` gives them.
