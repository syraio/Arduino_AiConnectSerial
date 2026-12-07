#include "AiConnect.h"

#include <utility>

bool AiConnect::add(
    const char* name,
    const char* description,
    ToolCallback callback,
    const char* inputSchema
) {
    if (name == nullptr || name[0] == '\0' || description == nullptr || !callback || findTool(name) != nullptr) {
        return false;
    }

    JsonDocument schemaDocument;
    if (inputSchema != nullptr && deserializeJson(schemaDocument, inputSchema)) {
        return false;
    }

    if (inputSchema != nullptr && !schemaDocument.is<JsonObject>()) {
        return false;
    }

    Tool tool;
    tool.name = name;
    tool.description = description;
    tool.inputSchema = inputSchema != nullptr
        ? inputSchema
        : R"({"type":"object","properties":{}})";
    tool.callback = std::move(callback);
    _tools.push_back(std::move(tool));

    return true;
}

void AiConnect::begin(Stream& stream, const char* name, const char* version) {
    _stream = &stream;
    _serverName = name != nullptr ? name : "ai-connect-device";
    _serverVersion = version != nullptr ? version : "0.1.0";
    _message.reserve(MaxMessageBytes);
}

void AiConnect::loop() {
    if (_stream == nullptr) {
        return;
    }

    while (_stream->available() > 0) {
        const char character = static_cast<char>(_stream->read());

        if (character == '\n') {
            if (!_discardingOversizedMessage && _message.length() > 0) {
                JsonDocument response;
                if (handleMessage(_message, response) != MessageStatus::NoReply) {
                    sendDocument(response);
                }
            }
            _message = "";
            _discardingOversizedMessage = false;
            continue;
        }

        if (character == '\r') {
            continue;
        }

        if (_discardingOversizedMessage) {
            continue;
        }

        if (_message.length() >= MaxMessageBytes) {
            _message = "";
            JsonDocument response;
            writeError(response, JsonVariantConst(), -32700, "Message is too large.");
            sendDocument(response);
            _discardingOversizedMessage = true;
            continue;
        }

        _message += character;
    }
}

size_t AiConnect::toolCount() const {
    return _tools.size();
}

bool AiConnect::supportsProtocolVersion(const char* version) {
    return strcmp(version, "2025-03-26") == 0 || strcmp(version, "2025-06-18") == 0;
}

AiConnect::MessageStatus AiConnect::handleMessage(const String& message, JsonDocument& response) {
    response.clear();
    if (message.length() > MaxMessageBytes) {
        writeError(response, JsonVariantConst(), -32700, "Message is too large.");
        return MessageStatus::Invalid;
    }

    JsonDocument request;
    if (deserializeJson(request, message)) {
        writeError(response, JsonVariantConst(), -32700, "Invalid JSON.");
        return MessageStatus::Invalid;
    }

    JsonObjectConst requestObject = request.as<JsonObjectConst>();
    JsonVariantConst id = requestObject["id"];
    const char* method = requestObject["method"] | "";
    if (method[0] == '\0' || requestObject["jsonrpc"] != "2.0") {
        writeError(response, id, -32600, "Invalid JSON-RPC request.");
        return MessageStatus::Invalid;
    }

    if (id.isNull()) {
        if (requestObject["id"].isUnbound() && strncmp(method, "notifications/", 14) == 0) {
            return MessageStatus::NoReply;
        }

        writeError(response, id, -32600, "A JSON-RPC request must include an id.");
        return MessageStatus::Invalid;
    }

    if (!id.is<const char*>() && !id.is<int64_t>()) {
        writeError(response, JsonVariantConst(), -32600, "Invalid JSON-RPC id.");
        return MessageStatus::Invalid;
    }

    response["jsonrpc"] = "2.0";
    response["id"] = id;
    JsonObject result = response["result"].to<JsonObject>();

    if (strcmp(method, "initialize") == 0) {
        const char* requestedVersion = request["params"]["protocolVersion"] | "2025-03-26";
        result["protocolVersion"] = supportsProtocolVersion(requestedVersion)
            ? requestedVersion
            : "2025-06-18";
        result["capabilities"]["tools"]["listChanged"] = false;
        result["serverInfo"]["name"] = _serverName;
        result["serverInfo"]["version"] = _serverVersion;
    } else if (strcmp(method, "ping") == 0) {
        return MessageStatus::Reply;
    } else if (strcmp(method, "tools/list") == 0) {
        JsonArray tools = result["tools"].to<JsonArray>();
        for (const Tool& tool : _tools) {
            JsonObject item = tools.add<JsonObject>();
            item["name"] = tool.name;
            item["description"] = tool.description;
            JsonDocument schema;
            if (!deserializeJson(schema, tool.inputSchema)) {
                item["inputSchema"] = schema.as<JsonVariant>();
            }
        }
    } else if (strcmp(method, "tools/call") == 0) {
        const char* name = request["params"]["name"] | "";
        const Tool* tool = findTool(name);
        if (tool == nullptr) {
            writeError(response, id, -32602, "Unknown tool.");
            return MessageStatus::Reply;
        }

        JsonVariantConst argumentsValue = request["params"]["arguments"];
        if (!argumentsValue.isNull() && !argumentsValue.is<JsonObjectConst>()) {
            writeError(response, id, -32602, "Tool arguments must be a JSON object.");
            return MessageStatus::Reply;
        }

        String output = tool->callback(argumentsValue.as<JsonObjectConst>());

        JsonArray content = result["content"].to<JsonArray>();
        JsonObject textContent = content.add<JsonObject>();
        textContent["type"] = "text";
        textContent["text"] = output;
    } else {
        writeError(response, id, -32601, "Method not found.");
    }

    return MessageStatus::Reply;
}

void AiConnect::writeError(JsonDocument& response, JsonVariantConst id, int code, const char* message) {
    response.clear();
    response["jsonrpc"] = "2.0";
    if (!id.isNull()) {
        response["id"] = id;
    } else {
        response["id"] = nullptr;
    }
    response["error"]["code"] = code;
    response["error"]["message"] = message;
}

void AiConnect::sendDocument(JsonDocument& document) {
    if (_stream == nullptr) {
        return;
    }

    serializeJson(document, *_stream);
    _stream->write('\n');
}

const AiConnect::Tool* AiConnect::findTool(const char* name) const {
    for (const Tool& tool : _tools) {
        if (tool.name == name) {
            return &tool;
        }
    }

    return nullptr;
}
