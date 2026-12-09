# AiConnectSerial

This library lets an Arduino sketch register device functions as tools and handle MCP JSON-RPC messages. For example, an AI tool can read a sensor or change a device setting.

## Important: connect through a host bridge

The first version reads and writes newline-delimited JSON-RPC over an Arduino `Stream`, such as `Serial`. Serial is **not** an MCP client transport, so an AI client cannot connect to the board directly. A host bridge is needed between the board and an MCP client. The AI Connect app does not have this Arduino bridge yet.

Use a board with an Arduino `Stream`, C++ standard-library support for `<functional>` and `<vector>`, and enough RAM for tools and JSON messages.

The BasicTools example builds for Raspberry Pi Pico (RP2040) and ESP8266. The classic Arduino Uno (AVR) toolchain lacks `<functional>`, which this library requires.

## Install in Arduino IDE

1. Install your board's package in Boards Manager and ArduinoJson 7 in Library Manager.
2. Use **Sketch → Include Library → Add .ZIP Library** to add the AiConnectSerial ZIP.
3. Open **File → Examples → AiConnectSerial → BasicTools** and select your board and port.

## Add a tool

```cpp
#include <AiConnectSerial.h>

AiConnectSerial ai_tools;

String sayHello(JsonObjectConst arguments) {
    const char* name = arguments["name"] | "there";
    return String("Hello, ") + name + "!";
}

void setup() {
    Serial.begin(115200);

    ai_tools.add(
        "say_hello",
        "Say hello to a person.",
        sayHello,
        R"({"type":"object","properties":{"name":{"type":"string"}},"required":["name"]})"
    );

    ai_tools.begin(Serial, "my-arduino", "0.1.0");
}

void loop() {
    ai_tools.loop();
}
```

`add()` takes a unique tool name, a description, a callback, and an optional JSON Schema object for its arguments. The callback returns text that becomes the tool result. Call `loop()` repeatedly so the library can process incoming requests.

## Current scope

- Tool registration with JSON Schema inputs.
- MCP `initialize`, `tools/list`, and `tools/call` JSON-RPC methods.
- Newline-delimited messages over an Arduino `Stream`.
- For a direct Wi-Fi connection on ESP32, use AiConnectHTTP. Devices using serial still need a host bridge.

Keep messages and tool results small to fit the board's available memory. Validate arguments in each callback before using them to control hardware.
