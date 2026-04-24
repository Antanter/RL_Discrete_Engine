#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <string>

/// @brief General class for exceptions.
class Exception {
    protected:
    std::string m_msg;

    public:
    Exception(std::string msg);

    /// @brief Return the exception message.
    virtual const char* message() const = 0;
    virtual ~Exception() = default;
};

class ParsingException final : public Exception {
    public:
    ParsingException(std::string msg);
    const char* message() const noexcept override;
};

class CallbackException final : public Exception {
    public:
    CallbackException(std::string msg);
    const char* message() const noexcept override;
};

class EnvException final : public Exception {
    public:
    EnvException(std::string msg);
    const char* message() const noexcept override;
};

class AgentException final : public Exception {
    public:
    AgentException(std::string msg);
    const char* message() const noexcept override;
};

#endif