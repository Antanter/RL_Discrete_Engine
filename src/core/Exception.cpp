#include "core/Exception.h"

Exception::Exception(std::string msg) : m_msg(std::move(msg)) {}

ParsingException::ParsingException(std::string msg) : Exception(std::move(msg)) {}
const char* ParsingException::message() const noexcept { return m_msg.c_str(); }

CallbackException::CallbackException(std::string msg) : Exception(std::move(msg))  {}
const char* CallbackException::message() const noexcept { return m_msg.c_str(); }

EnvException::EnvException(std::string msg) : Exception(std::move(msg)) {}
const char* EnvException::message() const noexcept { return m_msg.c_str(); }

AgentException::AgentException(std::string msg) : Exception(std::move(msg)) {}
const char* AgentException::message() const noexcept { return m_msg.c_str(); }
