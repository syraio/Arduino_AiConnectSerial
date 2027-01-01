# Add two numbers over USB

This example creates an AI tool named `add_numbers`. Give it two whole numbers, and the Arduino returns their sum. It is a simple way to see how a function on your board can become an AI tool.

## What you need

- Arduino IDE and a compatible board, such as an ESP32. The classic Arduino Uno (AVR) is not currently supported.
- The **ArduinoJson 7**, **AiConnectMCP**, and **AiConnectSerial** libraries. See the [library installation guide](../../README.md).
- A USB cable that can transfer data.

## Upload the sketch

1. Connect your board to your computer.
2. In Arduino IDE, open **File > Examples > AiConnectSerial > BasicTools**.
3. Select your board and port under **Tools**, then upload the sketch.

The sketch uses a serial speed of **115200 baud**. It does not need Wi-Fi or a sensor.

## Try it in Serial Monitor

1. Open **Tools > Serial Monitor**.
2. Set the speed to **115200 baud** and the line ending to **Newline**.
3. Send this message to list the tools:

   ```json
   {"jsonrpc":"2.0","id":1,"method":"tools/list"}
   ```

   The response includes `add_numbers`.

4. Send this message to add 2 and 3:

   ```json
   {"jsonrpc":"2.0","id":2,"method":"tools/call","params":{"name":"add_numbers","arguments":{"a":2,"b":3}}}
   ```

   The response contains the text `5`. Try different whole numbers by changing `a` and `b`.

## Use it with an AI app

1. Close Serial Monitor; only one program can use the port at a time.
2. Open AI Connect on the computer connected to the board.
3. Open **AI Tools > Devices > Add device**. Enter a name, select the board's port, set the speed to **115200**, and select **Connect**.
4. Connect your AI app to AI Connect. Refresh or reconnect the AI app if the new tool does not appear.
5. Ask your AI assistant to add two numbers using the Arduino tool.

To use it remotely, set up Remote Access in AI Connect. Keep the computer and board running and connected. See the [Arduino serial guide](https://syraio.com/ai-connect/developers/arduino/serial/).

## How it works

`mcp.addTool()` registers `add_numbers` and describes the two inputs. When a request arrives, `addNumbers()` reads `a` and `b`, adds them, and returns the result. `aiConnect.loop()` checks the serial port and handles incoming messages.

If the board does not respond, check the selected port and baud rate, close any other program using the port, and make sure the sketch was uploaded. Do not send debug messages on the same serial port while using the tool.
