# Shortest path algorithms benchmark

This project contain some common Shortest path algorithms and a benchmarking suite using gperftools for memory usage and Google Benchmark for speed (time).

## How does it works?

- Use Google Benchmark as the main benchmarking framework.
- A custom counter using the `MallocHook` from gperftools to calculate the memory usage.
- A custom graph generator to create random graph that guarantee connection between start and end node.
- Support outputting result from each benchmark run, and can be toggle by simply typing `1` to the prompt `Detail run results?:` when running the benchmark.

## Included Shortest path algorithms
The implementation of the following algorithms can be found under `src/algorithms/`:
- BFS
- DFS
- DijstraArray
- DijstraQueue
- BellmanFord
- FloydWarshall
- DEsopoPape

## Building the Project

To build and run this benchmark, you'll need the Clang++ or g++ compiler and CMake.

You can run the provided **very simple** batch script to download all the required library (gperftools and Google Benchmark):
```bash
.\setup.sh
```

And build the project using:
```bash
.\build.sh
```

If you prefer building it manually, just build it like any CMake project:

```bash
mkdir ./build
cmake -S . -B build
cmake --build build
```

You can now find and run benchmark under the `build/` directory and execute `project`. If you want it to run in the background, you can use the `nuhup` POSIX command with ampersand (&).

## Known Issues & Future Plans

This project is a proof-of-concept and has a few limitations:
- **Doesn't allow various stepping option:** Currently doesn't offer other nodes stepping option other then the default $step = 10^{\lfloor \log_{10}{(\lfloor \frac{N}{10} \rfloor)} \rfloor +1}$ ($N$ is the number of nodes).
- **Special types of graph:** Currently doesn't support generating any special type of algorithms but only random graph with set number of nodes and edges.

## Credits
- ![Google Benchmark](https://github.com/google/benchmark.git)
- ![Google Test](https://github.com/google/googletest.git)
- ![gperftools](https://github.com/gperftools/gperftools)

## License
This project is licensed under the MIT - see LICENSE for details.
