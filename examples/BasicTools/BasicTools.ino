#include <AiConnectSerial.h>

AiConnectSerial ai_tools;

String addNumbers(JsonObjectConst arguments) {
    const int first = arguments["a"] | 0;
    const int second = arguments["b"] | 0;
    return String(first + second);
}

void setup() {
    Serial.begin(115200);

    ai_tools.add(
        "add_numbers",
        "Add two whole numbers.",
        addNumbers,
        R"({"type":"object","properties":{"a":{"type":"integer"},"b":{"type":"integer"}},"required":["a","b"]})"
    );

    ai_tools.begin(Serial, "arduino-math", "0.1.0");
}

void loop() {
    ai_tools.loop();
}
