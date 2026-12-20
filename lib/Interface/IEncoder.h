#pragma once

class IEncoder
{
public:
    virtual ~IEncoder() = default;
    virtual long getCounts() = 0;
    virtual void reset() = 0;
    virtual void begin() = 0;
};