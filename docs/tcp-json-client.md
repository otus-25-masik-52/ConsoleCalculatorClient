# TCP JSON Client

The client sends exactly one newline-delimited JSON request and reads one newline-delimited JSON response.

The client does not calculate anything locally. It only:

1. parses command-line arguments;
2. builds `CalculationRequest` using `ConsoleCalculatorProtocol`;
3. serializes request through `JsonCodec`;
4. sends request to the server;
5. receives response;
6. parses response through `JsonCodec`;
7. prints a user-readable result.
