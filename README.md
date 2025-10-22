# HaveFun - Dynamic Terminal Visualization

A mesmerizing, never-ending terminal visualization program that creates mathematically interesting patterns using plasma effects and wave interference.

## Features

- **Real-time Animation**: Continuously evolving patterns that never repeat
- **Mathematical Beauty**: Uses wave interference, trigonometric functions, and plasma algorithms
- **Dynamic Scaling**: Automatically adjusts to terminal window size
- **True Color Support**: Utilizes RGB colors for smooth gradients
- **Performance**: Runs at ~30 FPS with optimized rendering
- **Clean Exit**: Press 'q' or Ctrl+C to quit gracefully

## Technical Details

### Mathematics Behind the Visualization

The visualization uses a plasma effect algorithm that combines multiple sine waves:

1. **Horizontal waves**: `sin(x * frequency + time)`
2. **Vertical waves**: `sin(y * frequency + time)`
3. **Diagonal waves**: `sin((x + y) * frequency + time)`
4. **Radial waves**: `sin(distance_from_center - time)`
5. **Spiral patterns**: `sin(angle + distance + time)`

The interference of these waves creates organic, flowing patterns. The color mapping uses phase-shifted sine waves for R, G, and B components, creating a continuously cycling color palette through the spectrum.

### Implementation

- **Terminal Control**: Raw (non-canonical) mode for real-time input
- **ANSI Escape Codes**: For colors and cursor positioning
- **Signal Handling**: Clean shutdown on SIGINT/SIGTERM
- **Frame Rate Control**: Precise timing using nanosleep()

## Building

### Requirements

- GCC compiler
- Standard Unix libraries (termios, ioctl, math)
- Works on macOS and Linux (including Pop_OS)

### Compilation

```bash
make
```

This will create the `havefun` executable.

### Cleaning

```bash
make clean
```

## Usage

Simply run:

```bash
./havefun
```

**Controls:**
- Press `q` to quit
- Press `Ctrl+C` to quit

The visualization will automatically adapt to your terminal size. Try resizing your terminal window while it's running!

## Project Structure

```
.
├── Makefile              # Build configuration
├── README.md             # This file
├── src/
│   ├── main.c           # Main program loop and initialization
│   ├── terminal.c       # Terminal control implementation
│   ├── terminal.h       # Terminal control interface
│   ├── visualization.c  # Plasma effect implementation
│   └── visualization.h  # Visualization interface
└── build/               # Build artifacts (generated)
```

## Code Style

This project follows the Linux kernel coding style:

- Tab indentation (8 spaces)
- K&R brace style
- Descriptive function and variable names
- Comprehensive comments
- Error checking on system calls

## Compatibility

- **macOS**: Fully supported
- **Linux** (Pop_OS, Ubuntu, etc.): Fully supported
- **Terminal Requirements**: True color support recommended for best experience

## Performance Notes

The program renders approximately 30 frames per second. On modern hardware, it should consume minimal CPU while providing smooth animation.

## License

This is free and unencumbered software released into the public domain.

## Acknowledgments

Inspired by classic demoscene plasma effects and mathematical visualizations.
