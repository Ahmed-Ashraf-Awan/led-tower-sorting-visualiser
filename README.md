# RGB LED tower — sorting algorithm visualiser

A 128-LED RGB tower driven by an Arduino Mega, built to **watch a sorting
algorithm run**. Each LED's colour encodes one array element; the tower redraws
after every swap, so a bubble sort becomes something you can see happening in
the air in front of you.

Built as a combined Digital Logic Design and Data Structures project at NUST,
with its own hand-routed PCB.

## The hardware

- **8 levels × 16 columns** = 128 RGB LEDs
- **Arduino Mega** — 16 red, 16 green and 16 blue column pins, plus 8 level pins
- **Common-cathode layers**, multiplexed: one level is driven at a time with a
  5 ms dwell, and persistence of vision does the rest
- PCB designed in DipTrace — [`docs/PCB-schematic.pdf`](docs/PCB-schematic.pdf)

Six states per LED, chosen so they stay distinguishable at a glance:

| Value | Colour | Channels |
|---|---|---|
| 0 | off | — |
| 1 | white | R+G+B |
| 2 | red | R |
| 3 | green | G |
| 4 | blue | B |
| 5 | purple | R+G |

## The sketches

| Sketch | What it does |
|---|---|
| `Tower1/` | **The main one.** Fills the tower with random values, then bubble-sorts them, redrawing after every swap with a 500 ms hold so the pass structure is visible |
| `Tower/` | Earlier version of the tower driver |
| `Cube/` | The original cube display routines |
| `LED_CUBE/` | First prototype — display patterns only, no algorithm |

## How the visualisation works

The display buffer is 2D (`data[8][16]`, level × column) because that is how the
hardware is wired, but sorting wants a flat array. `copy()` moves between the
two:

```c
copy(true);              // flatten data[8][16] -> tmp[128] for sorting
bubbleSort(tmp, 128);    // sort, redrawing after each swap
copy(false);             // unflatten back for display
```

`bubbleSort()` calls `displayCube()` in a timed loop after every comparison, so
the refresh keeps running while the sort is paused mid-pass — without that the
tower would simply go dark between redraws.

`printData()` dumps the same buffer to the serial monitor, which is how the
display was debugged before the PCB existed.

## Running it

Open a sketch folder in the Arduino IDE, select **Arduino Mega 2560**, and
upload. Pin assignments are at the top of each sketch and match the PCB in
`docs/`; change them there if your wiring differs.

Serial monitor runs at 9600 baud.

## Status

Coursework from 2021, published as a record of the project rather than as
maintained code. The `copy(false)` path has an indexing bug
(`data[i / 16][i % 8]` where the display geometry wants `i % 16`), left in place
as it was submitted — worth knowing if you build on it.

Write-ups: [`docs/Design-report.docx`](docs/Design-report.docx) for the hardware,
[`docs/Algorithm-visualisation-report.docx`](docs/Algorithm-visualisation-report.docx)
for the algorithm side.

## Licence

MIT — see [LICENSE](LICENSE).
