# ConsoleCalculatorClient
A C++ command-line client for sending calculation requests to ConsoleCalculatorServer.

![Static Badge](https://img.shields.io/badge/otus--25--masik--52-ConsoleCalculatorClient-darkblue)
![GitHub top language](https://img.shields.io/github/languages/top/otus-25-masik-52/ConsoleCalculatorClient)
![GitHub](https://img.shields.io/github/license/otus-25-masik-52/ConsoleCalculatorClient)
![GitHub Repo stars](https://img.shields.io/github/stars/otus-25-masik-52/ConsoleCalculatorClient)

## Documentation

### Components overview
| Component             | Description                              | Main responsibility                                 | Notes                                                   |
|----------------------|------------------------------------------|-----------------------------------------------------|---------------------------------------------------------|
| ClientApplication     | Main client application layer            | Builds requests, sends them and prints responses    | Does not parse raw command-line arguments directly      |
| CommandLineParser     | CLI arguments parser                     | Converts `argv` into `CommandLineOptions`           | Validates command-line shape before execution           |
| CommandLineOptions    | Parsed client options                    | Stores host, port, timeout, operation and operands  | Can also store raw JSON and custom request id           |
| TcpJsonClient         | TCP JSON transport client                | Sends one JSON request and receives one JSON reply  | Uses newline-delimited JSON framing                     |
| ClientError           | Client-side exception type               | Reports local client errors with protocol status    | Uses `StatusCode` from ConsoleCalculatorProtocol        |
| ConsoleCalculatorProtocol | External protocol dependency         | Provides DTOs, status codes and JSON serialization  | Pulled from GitHub through CMake `FetchContent`         |

> This repository implements the command-line client. It does not implement the server, mathematical calculations, PostgreSQL storage or protocol DTOs.

### Client boundaries

The client is a separate executable that uses the shared protocol repository:

```text
ConsoleCalculatorClient
        |
        | uses
        v
ConsoleCalculatorProtocol
        ^
        | uses
        |
ConsoleCalculatorServer
        |
        | adapts
        v
ConsoleCalculatorMathLib
```

`ConsoleCalculatorClient` knows how to parse command-line arguments, build `CalculationRequest`, serialize it through `JsonCodec`, send it to a server and print `CalculationResponse`.
It must not know about server internals, PostgreSQL, server cache repositories or MathLib internal error enums.

### Transport strategy

The first implemented transport is TCP JSON:

```text
client -> one JSON request + '\n'
server -> one JSON response + '\n'
```

Typical request produced by the client:

```json
{
  "protocol_version": 1,
  "request_id": "req-550e8400-e29b-41d4-a716-446655440000",
  "operation": "addition",
  "operands": [1, 2],
  "client": {
    "name": "console-calculator-client",
    "version": "1.0.0",
    "transport": "tcp-json"
  },
  "options": {
    "timeout_ms": 3000,
    "debug_enabled": false
  }
}
```

Typical response printed by the client:

```text
request_id: req-550e8400-e29b-41d4-a716-446655440000
status: ok (0)
result: 3
```

### Request id strategy

If `--request-id` is not provided, the client generates a UUID-based correlation id:

```text
req-550e8400-e29b-41d4-a716-446655440000
```

The request id is used to match requests, responses and logs. It must not be used as an operation-cache key.
A cache key should be based on operation semantics, for example `operation + normalized operands`.

## Usage

### Basic request

```bash
./build/calculator_client \
  --host 127.0.0.1 \
  --port 5555 \
  --operation addition \
  --operands 1 2
```

### Request with debug metadata

```bash
./build/calculator_client \
  --host 127.0.0.1 \
  --port 5555 \
  --operation division \
  --operands 10 2 \
  --debug
```

### Request with custom id

```bash
./build/calculator_client \
  --host 127.0.0.1 \
  --port 5555 \
  --request-id req-manual-1 \
  --operation multiplication \
  --operands 6 7
```

### Raw JSON mode

```bash
./build/calculator_client \
  --host 127.0.0.1 \
  --port 5555 \
  --json '{"protocol_version":1,"request_id":"req-1","operation":"addition","operands":[1,2]}'
```

Raw JSON mode is useful for protocol compatibility checks and manual transport testing.

## Build

### As a standalone project

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
ctest --test-dir build --output-on-failure
```

By default, CMake downloads the protocol repository from GitHub:

```cmake
set(CALCULATOR_PROTOCOL_GIT_REPOSITORY
        "https://github.com/otus-25-masik-52/ConsoleCalculatorProtocol.git")

set(CALCULATOR_PROTOCOL_GIT_TAG "master")
```

For reproducible builds, replace `master` with a concrete commit hash or release tag:

```bash
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Release \
  -DCALCULATOR_PROTOCOL_GIT_TAG=<commit-or-tag>
```

If the protocol repository URL changes:

```bash
cmake -S . -B build \
  -DCMAKE_BUILD_TYPE=Debug \
  -DCALCULATOR_PROTOCOL_GIT_REPOSITORY=https://github.com/otus-25-masik-52/ConsoleCalculatorProtocol.git
```

## Install

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
cmake --install build --prefix /usr/local
```

After installation:

```bash
calculator_client \
  --host 127.0.0.1 \
  --port 5555 \
  --operation addition \
  --operands 1 2
```

The client is a CLI executable, not a background service. The server should run as a daemon/service, while the client is started by the user when a calculation request is needed.

## Support
If you have any difficulties or questions about using this client, create a [discussion](https://github.com/otus-25-masik-52/ConsoleCalculatorClient/issues/new/choose) in this repository.

## Dependencies
This client is implemented in C++20.
To use it, you need:
- a **C++20-compatible compiler**
- **CMake**
- **Boost headers** for Boost.Asio and UUID helpers
- **ConsoleCalculatorProtocol** for DTOs, status codes and JSON serialization
- **GoogleTest** for tests

Project dependencies are pulled by CMake through `FetchContent` where applicable.

## Description of commits
All comments are written according to [Conventional Commits](https://www.conventionalcommits.org/en/v1.0.0/).