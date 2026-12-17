#pragma once

#include <cstdint>
#include <expected>
#include <istream>
#include <ostream>

namespace bytes {

enum class Error {
    kUnexpectedEnd,
    kWriteFailed,
};

std::expected<std::uint8_t, Error> Read1B(std::istream& input);
std::expected<std::uint16_t, Error> Read2B(std::istream& input);
std::expected<std::uint32_t, Error> Read4B(std::istream& input);
std::expected<std::uint64_t, Error> Read8B(std::istream& input);

std::expected<void, Error> Write1B(std::ostream& output, std::uint8_t value);
std::expected<void, Error> Write2B(std::ostream& output, std::uint16_t value);
std::expected<void, Error> Write4B(std::ostream& output, std::uint32_t value);
std::expected<void, Error> Write8B(std::ostream& output, std::uint64_t value);

}  // namespace bytes
