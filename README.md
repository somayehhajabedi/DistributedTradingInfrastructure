# Distributed Trading Infrastructure

An experimental C++23 distributed trading infrastructure
focused on distributed systems engineering, messaging,
scalability, fault tolerance, and high availability.

## Project Objectives

- Distributed inter-process communication
- Horizontal scaling and workload partitioning
- Fault isolation and independent service lifecycles
- Backpressure and slow consumer management
- Message loss detection and state recovery
- State replication and consistency
- Leader election and failover
- Latency and throughput measurement

## Current Architecture

```text
          Market Data Publisher
                (ZeroMQ PUB)
                     |
          +----------+----------+
          |                     |
    Strategy Engine 1     Strategy Engine 2
       (ZeroMQ SUB)          (ZeroMQ SUB)
```

Each component runs as an independent Linux process.

## Technology Stack

- C++23
- Linux
- ZeroMQ / cppzmq
- TCP/IP
- CMake
- Ninja
- Linux networking and performance tools

## Implementation Status

| Feature | Status |
|---|---|
| Independent service processes | Implemented |
| ZeroMQ PUB/SUB messaging | Implemented |
| One-to-many message distribution | Validated |
| Subscriber failure isolation | Validated |
| Independent service restart | Planned |
| Symbol partitioning | Planned |
| Horizontal workload scaling | Planned |
| Sequence numbering | Planned |
| Gap detection | Planned |
| Message replay | Planned |
| State recovery | Planned |
| Distributed risk management | Planned |
| State replication | Planned |
| Leader election | Planned |
| Automatic failover | Planned |
| Multi-host deployment | Planned |
| Performance benchmarking | Planned |

## Build

Install dependencies on Ubuntu:

```bash
sudo apt install libzmq3-dev cppzmq-dev ninja-build
```

Requirements:

- CMake 3.25 or newer
- C++23-compatible compiler

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## Run

Terminal 1:

```bash
./build/market_data_publisher
```

Terminal 2:

```bash
./build/strategy_engine
```

Terminal 3:

```bash
./build/strategy_engine
```

Inspect TCP connections:

```bash
ss -tnp '( sport = :5555 or dport = :5555 )'
```

## Engineering Experiments

Experiments are documented with observed system behavior,
commands, results, and limitations.

- [Experiment 01: PUB/SUB Fan-out and Failure Isolation](docs/experiments/01-pubsub-fanout-failure-isolation.md)

## Current Limitations

- Single-host deployment
- Single publisher
- No guaranteed message delivery
- No persistent message storage
- No state recovery or replication
- No latency or throughput measurements yet

## Project Philosophy

The primary objective is to investigate distributed
systems behavior through incremental implementation,
controlled failure experiments, and measurable results,
rather than building a complete trading application.
