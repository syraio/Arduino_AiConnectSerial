# AiConnectSerial

AiConnectSerial connects [AiConnectMCP](https://github.com/syraio/Arduino_AiConnectMCP) tools through USB serial or UART. It receives messages from the serial port, passes them to the MCP core, and sends the responses back.

Use it when an Arduino is connected to a computer or another device by serial. The AI Connect app can connect to the board and share its tools with your AI app. For ChatGPT or Claude over the internet, enable Remote Access. A Syra account is only needed for Remote Access.

Find the [source code on GitHub](https://github.com/syraio/Arduino_AiConnectSerial) and learn more on [syraio.com](https://syraio.com/).

## What you need

- Arduino IDE and a compatible board, such as an ESP32. The classic Arduino Uno (AVR) is not currently supported.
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
AiConnectSerial aiConnect(mcp, Serial);

String sayHello(JsonObjectConst) {
    return "Hello from Arduino!";
}

void setup() {
    Serial.begin(115200);
    mcp.addTool("hello", "Say hello", sayHello);
}

void loop() {
    aiConnect.loop();
}
```

`mcp` holds the tools. `aiConnect` connects them to the Arduino `Serial` port. You can add more tools with `mcp.addTool(...)`.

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

The response contains `Hello from Arduino!`. Close the Serial Monitor before connecting the board to AI Connect. Keep other log messages off this serial port.

## More examples

Open **File > Examples > AiConnectSerial > BasicTools** for a tool that adds two numbers.

Updating an older sketch? Follow the [migration guide](MIGRATION.md).

## Connect an AI app

1. Install and open the AI Connect app on the computer connected to the Arduino.
2. Upload the sketch above to the board. Close the Arduino Serial Monitor so AI Connect can use the port.
3. In the AI Connect dashboard, open **AI Tools → Devices → Add device**.
4. Enter a name, select the board's serial port, and use the same baud rate as the sketch (115200 in this example). Select **Connect**.
5. When the device shows **connected**, its tools are available through AI Connect. Refresh or reconnect your AI app to see them.

To use the tools away from home, enable Remote Access in AI Connect and connect your AI app to your remote address. The computer and board must remain running and connected. A Syra account and a device key are needed for Remote Access.

If the device does not connect, check the port and baud rate, reconnect the USB cable, and make sure no other program is using the serial port. The board may reset when the connection opens. AI Connect attempts to reconnect while the device is enabled.

## AI app setup guides

- [Claude: custom remote connectors](https://support.claude.com/en/articles/11175166-get-started-with-custom-connectors-using-remote-mcp)
- [ChatGPT: connect custom MCP servers](https://help.openai.com/en/articles/12584461-connecting-custom-mcp-servers-in-chatgpt)
- [VS Code and GitHub Copilot: add MCP servers](https://code.visualstudio.com/docs/agent-customization/mcp-servers)
- [Gemini CLI: configure MCP servers](https://geminicli.com/docs/tools/mcp-server/)

## References

- [AiConnectSerial source on GitHub](https://github.com/syraio/Arduino_AiConnectSerial)
- [AiConnectMCP core](https://github.com/syraio/Arduino_AiConnectMCP)
- [AI Connect website](https://syraio.com/ai-connect/) ? [Syra Technology](https://syraio.com/)
