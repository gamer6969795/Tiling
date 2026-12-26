# Tiling

Computer-assisted results on open problems from the [Rectifiable Polyominoes](https://drakou111.github.io/RectifiablePolyominoes/#/open) catalogue.

## [Sixteen settled cases](rectifiable-16/PROOF.md)

**Fewest colors is 3** for 12 pieces: `f040`, `e0c040`, `f060`, `f8f020`, `f0f8c080`, `f8fc80`, `ff7e3c18`, `fffefc1810`, `xff00.ff80.c000.8000`, `xff80.7e00.7800.2000`, `xffc0.ff80.3f00.3e00.0c00.0800`, `xfff0.ffe0.3fc0.3f80.0f00.0e00`.

**Order** of 4 bar pieces:

| Piece | Order |
|---|---|
| `xfff8.fffc.8000` | 16 |
| `xffff80.ffffc0.800000` | 20 |
| `xfffff8.fffffc.800000` | 24 |
| `xffffff80.ffffffc0.80000000` | 28 |

The proofs are exhaustive computer searches, not formalized in a proof assistant. [PROOF.md](rectifiable-16/PROOF.md) has the argument and the commands to rerun it; [verify16.log](rectifiable-16/verify16.log) is the output of a full run.

## [Four pieces that need four colors](four-colors/PROOF.md)

**Fewest colors is 4** for `f8e0e0`, `fefe80`, `fefe8080c0` and `fcf0f0`: 3 colors are impossible in every rectangle.

## [Six pieces that tile no rectangle](no-rectangle/PROOF.md)

`fcc0c0c0`, `xfff0.8000.8000`, `xff80.e000.e000`, `xfff8.8000.8000`, `xfffc.8000.8000` and `xfffe.8000.8000` tile no rectangle of any size.

## [Second check of the color results](colors-second-check/README.md)

A separate program confirms the 2-color and 3-color impossibility results above.

## In progress

[Notes on `fcfec080`](in-progress/fcfec080/NOTES.md): a possible proof that it tiles no rectangle. Not finished.

The code and proofs were written with Claude.
