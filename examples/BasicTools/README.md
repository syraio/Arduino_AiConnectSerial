# Add two numbers over serial

Install AiConnectMCP, AiConnectSerial and ArduinoJson 7. Upload the sketch to a board with C++ standard-library support. It registers `add_numbers` and exchanges newline-delimited JSON-RPC at 115200 baud. Connect a compatible serial-to-MCP host bridge to use it with an MCP client. Avoid sending unrelated log messages on the same serial port.
