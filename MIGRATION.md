# Migrating AiConnectSerial to AiConnectMCP

This guide is for sketches using the earlier `AiConnectSerial` API. The new design moves tool registration and MCP handling into the separate **AiConnectMCP** library. **AiConnectSerial** now only handles the serial connection.

## 1. Install the new core

Install ArduinoJson 7, AiConnectMCP and the updated AiConnectSerial library. See the [AiConnectMCP repository](https://github.com/syraio/Arduino_AiConnectMCP) and [AiConnectSerial repository](https://github.com/syraio/Arduino_AiConnectSerial). These changes must be published or installed locally before a sketch can use them.

## 2. Create the core and serial connection

Before:

```cpp
#include <AiConnectSerial.h>

AiConnectSerial ai_tools;
```

After:

```cpp
#include <AiConnectSerial.h>

AiConnectMCP mcp;
AiConnectSerial aiConnect(mcp, Serial);
```

The serial adapter includes `AiConnectMCP.h`. Keep both objects alive while the sketch runs.

## 3. Update tool registration

Change `ai_tools.add(...)` to `mcp.addTool(...)`. The tool name, description, callback and optional JSON schema are unchanged:

```cpp
mcp.addTool("temperature", "Read the temperature", readTemperature);
```

## 4. Update setup and loop

Before:

```cpp
void setup() {
    Serial.begin(115200);
    ai_tools.begin(Serial, "my-device", "1.0.0");
}

void loop() {
    ai_tools.loop();
}
```

After:

```cpp
void setup() {
    Serial.begin(115200);
    // Register tools with mcp.addTool(...) here.
}

void loop() {
    aiConnect.loop();
}
```

`aiConnect.loop()` continues to exchange newline-delimited JSON-RPC over the selected stream. Use AI Connect to connect the board and share its tools with an AI assistant. Do not write unrelated logs to the same serial port.

**Server identity change:** the old `begin()` accepted a name and version. The current core reports `ai-connect-device` and `0.1.0`; configuring a custom MCP server name or version is not supported yet.

Open **File > Examples > AiConnectSerial > BasicTools** for a complete updated sketch. See the [AI Connect website](https://syraio.com/ai-connect/) for the project overview.
