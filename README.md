# HaveFun - Dynamic Terminal Visualization

A mesmerizing terminal visualization with mathematically interesting, never-ending patterns.

## Features

- **3 Visual Patterns**: Plasma waves, ASCII art, and Matrix-style digital rain
- **Real-time Animation**: Continuously evolving patterns at ~30 FPS
- **Dynamic Scaling**: Automatically adapts to terminal size
- **Zero Dependencies**: Pure C with standard Unix libraries

## Quick Start

```bash
make
./havefun
```

Press `q` or `Ctrl+C` to quit.

## Patterns

### Plasma (Default)
Colorful wave interference using 7 simultaneous trigonometric functions creating organic flowing patterns with RGB gradients.

```bash
./havefun              # Default
./havefun -p plasma
```

### ASCII
Pure monochrome visualization using density-based character mapping. Works on any terminal without color support.

```bash
./havefun -p ascii
```

### Rain
Matrix-style digital rain with falling characters, glowing trails, and variable speeds.

```bash
./havefun -p rain
```

## Usage

```
Options:
  -h           Show help message
  -l           List all patterns
  -p PATTERN   Select pattern (plasma|ascii|rain)
  -v           Show version

Controls:
  q            Quit
  Ctrl+C       Quit
```

## Build

```bash
make              # Build
make clean        # Clean build artifacts
make run-plasma   # Build and run plasma
make run-ascii    # Build and run ASCII
make run-rain     # Build and run rain
```

**Requirements:**
- GCC compiler
- Standard Unix libraries (termios, ioctl, math)
- macOS or Linux (Pop_OS, Ubuntu, etc.)

## Project Structure

```
.
├── Makefile
├── README.md
├── src/
│   ├── main.c                 # CLI parsing, main loop
│   ├── terminal.c/h           # Terminal control
│   ├── visualization.c/h      # Pattern manager
│   └── patterns/
│       ├── pattern_plasma.c/h
│       ├── pattern_ascii.c/h
│       └── pattern_rain.c/h
└── build/                     # Build artifacts
```

## Architecture

Clean modular design following Linux kernel coding style:

- **Terminal Module**: Raw mode, ANSI codes, cursor/color control
- **Pattern Manager**: Registry-based pattern selection with function pointers
- **Pattern Implementations**: Self-contained with `init`, `update`, `render`, `cleanup`

## Adding Patterns

1. Create `src/patterns/pattern_name.c/h`
2. Implement: `init()`, `update()`, `render()`, `cleanup()`
3. Add to `enum pattern_type` in `visualization.h`
4. Register in `pattern_registry[]` in `visualization.c`
5. Update `Makefile` sources

## License

Public domain - free and unencumbered software.
