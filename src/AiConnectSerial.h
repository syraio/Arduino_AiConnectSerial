#pragma once
#include <AiConnectMCP.h>

class AiConnectSerial {
public:
    AiConnectSerial(AiConnectMCP& mcp, Stream& stream) : mcp_(mcp), stream_(stream) {}
    void loop();
private:
    AiConnectMCP& mcp_;
    Stream& stream_;
    String message_;
    bool discarding_ = false;
};
