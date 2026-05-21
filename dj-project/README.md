# DJ Track Session Manager

A C++ project that simulates a DJ track management workflow. The project demonstrates object-oriented design, polymorphism, manual resource management, a custom pointer wrapper, LRU caching, and basic DJ mixing logic.

## Features

- MP3 and WAV track models with format-specific behavior
- Playlist management using a linked-list structure
- Rule of Five implementation for owned audio data
- Custom move-only `PointerWrapper` for ownership handling
- LRU cache for loaded tracks
- Mixing engine with BPM compatibility and auto-sync support
- Interactive session mode using `bin/dj_config.txt`

## Project Structure

```text
include/   Header files
src/       Source files
bin/       Runtime configuration and build output
examples/  Sample configuration
Makefile   Build commands
```

## Build

```bash
make
```

## Run Demo

```bash
./bin/dj_manager
```

## Run Interactive Mode

```bash
./bin/dj_manager -I
```

To run interactive mode with automatic playlist playback:

```bash
./bin/dj_manager -I -A
```

## Useful Commands

```bash
make clean        # remove build files
make debug        # build with debug symbols
make test         # build and run the demo
make test-leaks   # run with valgrind
```

## Requirements

- C++11-compatible compiler
- Make
- Valgrind optional, only for `make test-leaks`
