#include "AiConnectSerial.h"

void AiConnectSerial::loop() {
    while (stream_.available() > 0) {
        char c = static_cast<char>(stream_.read());
        if (c == '\r') continue;
        if (c == '\n') {
            if (discarding_) {
                stream_.println(F("{\"jsonrpc\":\"2.0\",\"id\":null,\"error\":{\"code\":-32700,\"message\":\"Message is too large.\"}}"));
            } else if (message_.length()) {
                JsonDocument response;
                if (mcp_.handleMessage(message_, response) != AiConnectMCP::MessageStatus::NoReply) {
                    serializeJson(response, stream_);
                    stream_.write('\n');
                }
            }
            message_ = "";
            discarding_ = false;
        } else if (!discarding_) {
            if (message_.length() >= 4096) {
                message_ = "";
                discarding_ = true;
            } else {
                message_ += c;
            }
        }
    }
}
