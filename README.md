# nessnd

Open `ness.bpr` to edit an NES volume envelope in Windows. Six sliders
control the start, peak and end volumes, the hold time and the two rates.
The form plots the envelope and displays four hexadecimal bytes.

| Byte | High bits | Low bits |
| --- | --- | --- |
| 1 | Rise ticks minus one | Start volume |
| 2 | Fall ticks minus one | Peak volume |
| 3 | Hold duration across all eight bits | |
| 4 | Duty selection in bits 7–6 and both bits 5–4 set | End volume |

The [original import](https://github.com/khansen/nessnd/tree/72d1dbe803b6f6270164fcaf77d1c5f475ed36a6)
keeps the project, sources, binary forms and resource file byte for byte.
The Windows project uses Borland C++Builder 3 and the VCL. Adjust the
local toolchain paths in the project file before building. Compiled
programs, IDE backups and external libraries are omitted.

## Portable tests

Use Make, Python 3 and a C++17 compiler on macOS or Linux.

```sh
make test
make sanitize
```

The tests check the project dependencies, binary form headers and event
handlers. They compile selected methods from the project sources with
test substitutes for platform APIs. The sanitizer build runs the same
tests with AddressSanitizer and UndefinedBehaviorSanitizer.

An in-memory canvas records every segment. The tests check the displayed
bytes, graph coordinates, slider labels, minimum and maximum values and
unexpected senders. They do not open a Windows form.
