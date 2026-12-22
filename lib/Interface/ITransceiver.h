#pragma once

class ITransceiver
{
public:
    virtual ~ITransceiver() = default;
    virtual void begin() = 0;
};