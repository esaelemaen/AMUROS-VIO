#pragma once

class ITestCase {
public:
virtual ~ITestCase() = default;
virtual const char* getName() const = 0;
virtual void execute() = 0;
};  