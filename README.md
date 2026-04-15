# Philosophers

An implementation of the classic **Dining Philosophers** concurrency problem written in **C**.

This project focuses on coordinating multiple philosophers that alternate between **thinking**, **eating**, and **sleeping** while sharing limited resources (forks). The goal is to avoid deadlocks, starvation, and data races while meeting strict timing constraints.

## Features

- Written in C (POSIX)
- Deterministic logging of philosopher actions (timestamped)
- Synchronization using mutexes (and processes/semantics if your implementation includes the bonus)
- Clean shutdown when a philosopher dies or when all required meals are eaten
- Configurable runtime parameters

> Note: Many school versions of this project have a *mandatory* (threads + mutexes) and a *bonus* (processes + semaphores) target. If your repo includes both, document both below.

## Requirements

- A POSIX-compatible environment (Linux/macOS)
- `make`
- A C compiler (e.g. `cc`, `clang`, or `gcc`)

## Build

```sh
make
```

If your repo has a bonus target:

```sh
make bonus
```

## Usage

### Mandatory

```sh
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

### Parameters

- `number_of_philosophers`: number of philosophers (and forks)
- `time_to_die` (ms): time a philosopher can go without eating before dying
- `time_to_eat` (ms): time spent eating
- `time_to_sleep` (ms): time spent sleeping
- `number_of_times_each_philosopher_must_eat` (optional): simulation ends once all philosophers have eaten this many times

### Examples

Run 5 philosophers with typical timings:

```sh
./philo 5 800 200 200
```

Run 4 philosophers and stop after each has eaten 7 times:

```sh
./philo 4 410 200 200 7
```

## Output

The program prints lines similar to:

- `<timestamp_in_ms> <philo_id> has taken a fork>`
- `<timestamp_in_ms> <philo_id> is eating>`
- `<timestamp_in_ms> <philo_id> is sleeping>`
- `<timestamp_in_ms> <philo_id> is thinking>`
- `<timestamp_in_ms> <philo_id> died>`

Timestamps are relative to the start of the simulation.

## Cleaning

```sh
make clean
make fclean
make re
```

## Project Notes

- The core of this project is correct synchronization. Common pitfalls include:
  - deadlocks due to circular fork acquisition
  - starvation when one philosopher can never acquire forks
  - data races on shared state (death flag, last meal time, meal counters)

### Troubleshooting

- If you see inconsistent output or sporadic failures, try building with sanitizers (if supported by your toolchain):

```sh
CFLAGS="-g -O0 -fsanitize=thread" make re
```

- Timing on heavily loaded machines/VMs can cause borderline cases to fail. Consider running on a less loaded environment or increasing timings during debugging.

## Repository Structure

This repository typically contains:

- `Makefile`
- `*.c` / `*.h` source files
- (optional) `philo_bonus/` or bonus sources if implemented

## License

Unless stated otherwise in the repository, this project is provided as-is. If you want a specific license, add a `LICENSE` file and update this section.