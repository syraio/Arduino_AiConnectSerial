#include <AiConnectSerial.h>

AiConnectMCP mcp;
AiConnectSerial serial(mcp, Serial);

String addNumbers(JsonObjectConst arguments) {
    const int first = arguments["a"] | 0;
    const int second = arguments["b"] | 0;
    return String(first + second);
}

void setup() {
    Serial.begin(115200);

    mcp.addTool(
        "add_numbers",
        "Add two whole numbers.",
        addNumbers,
        R"({"type":"object","properties":{"a":{"type":"integer"},"b":{"type":"integer"}},"required":["a","b"]})"
    );

}

void loop() {
    serial.loop();
}
