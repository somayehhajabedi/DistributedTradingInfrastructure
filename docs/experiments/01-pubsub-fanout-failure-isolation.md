# Experiment 01: PUB/SUB Fan-out and Failure Isolation

## Objective

Validate one-to-many messaging and process-level
failure isolation using ZeroMQ PUB/SUB.

## Environment

- OS: Linux (Ubuntu)
- Language: C++23
- Messaging library: ZeroMQ 4.3.5
- Transport: TCP
- Endpoint: 127.0.0.1:5555
- Build system: CMake + Ninja

## Architecture

Market Data Publisher (PUB)
    |
    +---- Strategy Engine 1 (SUB)
    |
    +---- Strategy Engine 2 (SUB)

Each component runs as an independent Linux process.

## Experiment 1: ZeroMQ Internal Threads

Command:

```bash
ps -T -p 2653151
```

Observed threads:

| TID | Thread |
|---|---|
| 2653151 | Main Thread |
| 2653152 | ZMQbg/Reaper |
| 2653153 | ZMQbg/IO/0 |

ZeroMQ manages background I/O and resource cleanup
without requiring application-managed network threads.

## Experiment 2: Fan-out

A single publisher was connected to two independent
strategy engine processes.

Command:

```bash
ss -tnp '( sport = :5555 or dport = :5555 )'
```

Observed TCP connections:

| Component | PID | FD | Local Port |
|---|---|---|---|
| Publisher | 2654012 | 10 | 5555 |
| Publisher | 2654012 | 11 | 5555 |
| Strategy 1 | 2654103 | 9 | 38728 |
| Strategy 2 | 2654108 | 9 | 55594 |

Results:

- Two independent TCP connections were established.
- Both subscribers received market data.
- No publisher code changes were required to add
  another subscriber.

Status: PASS

## Experiment 3: Failure Isolation

Strategy Engine 2 was stopped while the publisher
and Strategy Engine 1 remained operational.

Observed results:

- Strategy Engine 2 connection was removed.
- Publisher PID 2654012 remained operational.
- Strategy Engine 1 PID 2654103 remained connected.
- Strategy Engine 1 continued receiving market data.

Status: PASS

## Key Findings

- PUB/SUB supports one-to-many message distribution.
- Components have independent process lifecycles.
- Subscriber failure does not necessarily interrupt
  other subscribers.
- ZeroMQ manages individual TCP connections.

## Limitations

- All processes currently run on a single host.
- Publisher remains a single point of failure.
- Message delivery is not guaranteed.
- Messages missed during downtime are not replayed.
- State recovery has not been implemented.
- Latency and throughput have not been measured.

## Next Experiments

- Independent subscriber restart
- Sequence numbering
- Message loss detection
- State recovery and replay
- Slow consumer and backpressure
- Multi-host deployment
