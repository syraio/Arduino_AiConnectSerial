# AiConnectSerial

AiConnectSerial connects [AiConnectMCP](https://github.com/syraio/Arduino_AiConnectMCP) tools through USB serial or UART. It receives messages from the serial port, passes them to the MCP core, and sends the responses back.

Use it when an Arduino is connected to a computer or another device by serial. A host bridge is needed to expose that serial port through MCP. Internet-based AI services, such as ChatGPT or Claude, may also need a remote connection. You do not need a Syra account for this connection.

Find the [source code on GitHub](https://github.com/syraio/Arduino_AiConnectSerial) and learn more on [syraio.com](https://syraio.com/).

## What you need

- Arduino IDE and a supported board whose toolchain provides `<functional>` and `<vector>`. The classic AVR Arduino Uno toolchain does not provide the required support.
- ArduinoJson 7, AiConnectMCP and AiConnectSerial.

## Install

1. Install your board package in **Arduino IDE > Tools > Board > Boards Manager**.
2. Open **Sketch > Include Library > Manage Libraries** and install **ArduinoJson 7**.
3. Download the AiConnectMCP and AiConnectSerial library ZIPs from their GitHub repositories. Use a release ZIP when available, or **Code > Download ZIP**.
4. In Arduino IDE, select **Sketch > Include Library > Add .ZIP Library** for each ZIP.

## Example: make a hello tool

Copy this sketch into Arduino IDE:

```cpp
#include <AiConnectSerial.h>

AiConnectMCP mcp;
AiConnectSerial serial(mcp, Serial);

String sayHello(JsonObjectConst) {
    return "Hello from Arduino!";
}

void setup() {
    Serial.begin(115200);
    mcp.addTool("hello", "Say hello", sayHello);
}

void loop() {
    serial.loop();
}
```

`mcp` holds the tools. `serial` connects them to the Arduino `Serial` port. You can add more tools with `mcp.addTool(...)`.

## Try it

1. Select your board and port, then upload the sketch.
2. Open **Tools > Serial Monitor**. Set the speed to **115200** and the line ending to **Newline**.
3. Send this message to list the tools:

   ```json
   {"jsonrpc":"2.0","id":1,"method":"tools/list"}
   ```

4. The response should include a tool named `hello`. To call it, send:

   ```json
   {"jsonrpc":"2.0","id":2,"method":"tools/call","params":{"name":"hello","arguments":{}}}
   ```

The response contains `Hello from Arduino!`. Connecting an AI assistant requires a separate serial-to-MCP host bridge; the AI Connect app does not currently provide one. Keep other log messages off this serial port.

## More examples

Open **File > Examples > AiConnectSerial > BasicTools** for a tool that adds two numbers.

Updating an older sketch? Follow the [migration guide](MIGRATION.md).

## Connect an AI app

A standard AI app cannot connect to this serial port directly. First use a compatible serial-to-MCP host bridge; an internet-based app may also need a remote connection. The AI Connect app does not currently include that bridge.

## AI app setup guides

- [Claude: custom remote connectors](https://support.claude.com/en/articles/11175166-get-started-with-custom-connectors-using-remote-mcp)
- [ChatGPT: connect custom MCP servers](https://help.openai.com/en/articles/12584461-connecting-custom-mcp-servers-in-chatgpt)
- [VS Code and GitHub Copilot: add MCP servers](https://code.visualstudio.com/docs/agent-customization/mcp-servers)
- [Gemini CLI: configure MCP servers](https://geminicli.com/docs/tools/mcp-server/)

## References

- [AiConnectSerial source on GitHub](https://github.com/syraio/Arduino_AiConnectSerial)
- [AiConnectMCP core](https://github.com/syraio/Arduino_AiConnectMCP)
- [AI Connect website](https://syraio.com/ai-connect/) ? [Syra Technology](https://syraio.com/)
