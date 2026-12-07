#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <functional>
#include <vector>

class AiConnect {
public:
    using ToolCallback = std::function<String(JsonObjectConst arguments)>;

    // Register a tool. inputSchema is a JSON Schema object; omit it for no inputs.
    bool add(
        const char* name,
        const char* description,
        ToolCallback callback,
        const char* inputSchema = nullptr
    );

    // Attach a newline-delimited JSON-RPC stream, such as an ESP32 UART.
    void begin(Stream& stream, const char* name = "ai-connect-device", const char* version = "0.1.0");

    // Call regularly from loop() to read requests and write responses.
    void loop();

    enum class MessageStatus { Reply, NoReply, Invalid };

    // Dispatch one JSON-RPC message for any transport.
    MessageStatus handleMessage(const String& message, JsonDocument& response);
    static bool supportsProtocolVersion(const char* version);

    size_t toolCount() const;

private:
    struct Tool {
        String name;
        String description;
        String inputSchema;
        ToolCallback callback;
    };

    static constexpr size_t MaxMessageBytes = 4096;

    Stream* _stream = nullptr;
    String _serverName = "ai-connect-device";
    String _serverVersion = "0.1.0";
    String _message;
    bool _discardingOversizedMessage = false;
    std::vector<Tool> _tools;

    static void writeError(JsonDocument& response, JsonVariantConst id, int code, const char* message);
    void sendDocument(JsonDocument& document);
    const Tool* findTool(const char* name) const;
};
