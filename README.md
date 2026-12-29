<p align="center">
  <img src="https://raw.githubusercontent.com/raidos23/skrash/main/docs/img/skrash.png" alt="Skrash logo" width="80%"/>
</p>

# SKRASH

**Skrash** is a native Scratch 3.0 runtime that executes `.sb3` projects. It also provides an optional Python API for control, debugging, and automation.

## Requirements

- GCC
- GNU Make
- Python 3 and `python3-config`
- SDL2 development libraries
- libzip development libraries
- pytest (for running the Python tests)

## Build and Test

Build the native Python extension and compile the C test executables:

```bash
make
```

Run the complete test suite:

```bash
make test
```

This runs both the native C tests and the Python tests.

You can also run the test suites individually:

```bash
make ctest   # Build and run C tests
make pytest  # Build the native extension and run Python tests
```

Clean generated build files:

```bash
make clean
```

## Skrash Player

Build the standalone player:

```bash
make play
```

Run it with an SB3 project:

```bash
./build/skrash-play path/to/project.sb3
```

## Broadcasts

`broadcast` starts matching scripts and continues immediately. `broadcast and wait`
pauses until the scripts started by that send finish. A receiver can itself
wait for another broadcast. Unrelated scripts do not delay the sender.

## Runtime Design References

The primary goal of Skrash's runtime is to expose its capabilities through a Python API while maintaining compatibility with Scratch 3.0. Its behavior and implementation decisions are guided by:

- [Scratch VM source code and behavioral tests](https://github.com/scratchfoundation/scratch-editor/tree/develop/packages/scratch-vm): The official Scratch VM implementation and its test suite.
- [Scratch Specification](https://scratchspec.github.io/full/): An independent reference documenting Scratch 3.0's behavior and semantics.
- [Scratch Everywhere!](https://github.com/ScratchEverywhere/ScratchEverywhere): An existing alternative Scratch runtime implemented in C++, primarily targeting gaming consoles and handheld platforms. It serves as a related implementation and architectural point of comparison.

The Scratch VM and Scratch Specification guide implementation decisions and behavioral compatibility. Scratch Everywhere! is included as a related runtime for architectural context.

## Python API

The Python API can be used to load and control Scratch projects programmatically.

```python
import skrash

project = skrash.load("game.sb3")

player = project.sprites["Player"]
score = project.variables["Score"]


@skrash.when_green_flag_clicked
def start():
    player.show()
    player.x = 0
    player.y = 0
    player.direction = 90

    score.value = 0
    player.say("Let's play!")

    player.move(50)
    score.value += 1


project.run()
```

See the [Python API documentation](docs/api.md) for details about the currently available API.

For additional ideas about how the Python API could evolve, see [Python API Ideas](docs/api_ideas.md). This file is a collection of design ideas inspired by the way the official Scratch editor organizes projects, sprites, the stage, and variables. It is not documentation of implemented features or a specification of the current API.

## Project Status

See [Todo.md](Todo.md) for the detailed list of implemented Scratch blocks and remaining work.

## Contributing

Contributions are welcome! Please read the [Contributing Guide](CONTRIBUTING.md) before opening an issue or submitting a pull request.

## License

Skrash is licensed under the [MIT License](LICENSE).
