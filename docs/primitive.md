# softpoint mark primitive

the softpoint mark is a round point pressed on flat glass, with the half circle of pressure that hertz's contact puts under a round finger taken out over its pad. the figure stands on the glass only at the pad's two ends.

## invariant

the law names three exact things in a touch: the two ends of a path, the half circle of pressure under a round finger, and the gap that leaves the glass with no corner. the half circle of pressure defines the mark, and it is the one white shape in it. the other two follow from it. the half circle meets the glass at the pad's two ends, and beyond them the point leaves the glass on hertz's gap.

## construction

coordinates in this section run with x along the glass and y upward from the middle of the pad, in units of the finger's radius `r`.

- pad radius `a = r/2`, so the finger is pressed in by `d = a^2/r = r/4`
- the pressure over the pad is `p(x) = p0 sqrt(1 - x^2/a^2)`. drawn with `p0 = a` it is the half circle `y = sqrt(a^2 - x^2)` of radius `a` about the middle of the pad
- the gap beyond the pad is `g(x) = ((x^2 - 2a^2) arccos(a/x) + a sqrt(x^2 - a^2)) / (π r)` for `x ≥ a`, with slope `g'(x) = (2/(π r)) (x arccos(a/x) + a sqrt(x^2 - a^2)/x)`. `g(a) = g'(a) = 0`, and near the edge the gap grows as `(x - a)^(3/2)`
- the back is a circle centred on the axis that meets the gap tangentially at `x = ±b`. its centre height is `c = g(b) + b/g'(b)` and its radius `ρ = b sqrt(1 + 1/g'(b)^2)`
- one value of `b` makes that circle pass through the pad's two ends, `c^2 + a^2 = ρ^2`. bisection gives `b = 1.0229919 r`, `g(b) = 0.3264617 r`, `g'(b) = 0.9681131`, `c = 1.3831480 r` and `ρ = 1.4707476 r`
- the outline goes round once:
  1. from `(-a, 0)` up over the half circle to `(a, 0)`
  2. out along the gap to `(b, g(b))`
  3. counterclockwise over the back to `(-b, g(b))`
  4. down the gap to `(-a, 0)`
- at each end of the pad the half circle rises at a right angle and the gap leaves the glass flat. a bare circle through the pad's ends would meet the glass at `19.88°`. the gap fills that corner, so the point settles on the glass with no corner
- the scale is `k = 377/(2ρ) = 128.16611` frame units per `r`. the centre of the ink box goes to `(256, 256)`, with y pointing down
- each gap is 16 cubic hermite pieces on knots `a + (b - a)(i/16)^2`. the knots crowd at the edge, where the curvature is unbounded. each piece takes the exact value and slope at its ends, and the largest distance from the exact gap is `0.00045` frame units

## dimensions

| quantity | value |
|---|---|
| viewbox | 512 × 512 |
| white half circle, the pressure | radius 64.083 about (256, 438.886) |
| back | radius 188.5 about (256, 261.614) |
| tangent points | (124.887, 397.045) and (387.113, 397.045) |
| the two ends of the pad, where the figure stands | (191.917, 438.886) and (320.083, 438.886) |
| top of the half circle | (256, 374.803) |
| ink box | 377 × 365.773, centred on (256, 256) |
| path | one `#mark` path, even-odd, one subpath: two arcs, 16 cubic pieces, two arcs, 16 cubic pieces |

## reading

| element | meaning |
|---|---|
| round back | the round finger, the point that carries the hand in |
| white half circle | the pressure hertz's contact puts under it. turned about its axis it is the half ball whose volume is the whole push |
| line through the two ends, left undrawn | the glass |
| the two ends | the ends of the pad, where pressure and gap both vanish |
| soft rise beyond them | the gap, leaving the glass with no corner |

## sibling

liquidlight's mark is the observer's frustum seen along its axis: ink lines around one solid square. softpoint's mark looks across the same line: one solid round figure with one white half circle at its base. the square, hard aperture becomes a round, soft point. the solid observer at the centre becomes the white pressure at the base, where the point stands on the glass the light came through. `sibling.png` sets softshell, liquidlight and softpoint side by side at 256, 48 and 16 px, on white and on black.

## favicon

`favicon.svg` is the same figure at the same scale, moved down 9.114. at 16 px the glass then lies on the pixel edge 14 px from the top, and the top of the half circle on the edge 12 px from the top. the pad is 128.17 wide, a quarter of the frame, so its two ends already fall on pixel edges at 16, 32, 48 and 64 px.

## social preview

in the repository preview, the [softpoint mark](../assets/mark.svg) spans 330 px. dotted axes place it at the centre of the white drawing sheet. the white half circle at its base shows the pressure under the finger.

## pressure diagram

the original `social-preview.svg` is 1280 × 640 and carries no text. it draws the law's second use of the identity, across the pad.

- the glass is a lattice of square grains at pitch 32. a pad of radius 200 stands on it
- the pressure over the pad is the half ball `sqrt(a^2 - x^2 - y^2)`. its volume, `(2/3) π a^3`, is the whole push
- each grain's share is the volume of the half ball over its cell
- the shares run through one running total in reading order, and each grain takes the difference of its whole units. the 145 shares under the pad add up to the whole push of 2^16 units exactly
- each grain is a square whose area is a base of 2 × 2 plus its share, up to 26 × 26 at the middle. the grains off the pad keep the base and draw the lattice of the glass
- the hairline frame and corner marks are the family's plate furniture

## frame

- viewbox `0 0 512 512`, one `<path id="mark">` with `fill-rule="evenodd"`, fill `#000000` in `mark.svg` and `#ffffff` in `mark-dark.svg`
- ink box `377 x 365.773`, centred on `(256, 256)`
- one closed subpath in lowercase relative commands, `m`, `a`, `c` and `z`. every point is rounded to thousandths before the relative steps are taken, so nothing drifts

## checks

- resvg renders the mark at 512, 64 and 32 px. evenodd and nonzero renders match pixel for pixel at all three
- the dark file differs from the light file in its fill value alone
- the half circle stays open at 32 px. its middle reads `255` on white and `0` on black, and every midline row below its edge row reads `255` on white
- read back from the file, the path measures `377 x 365.772` about `(256, 256)`, with its arcs about `(256, 438.886)` and `(256, 261.614)`
- at 16 px the favicon sets the half circle on whole pixels, 4 wide and 2 high, under a 12 px round body
