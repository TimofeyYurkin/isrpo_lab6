#include "bytes/bytes.h"

namespace bytes {

namespace {

constexpr int kBitsPerByte = 8;

std::expected<std::uint64_t, Error> ReadLittleEndian(std::istream& input, int size) {
    std::uint64_t value = 0;

    for (int index = 0; index < size; ++index) {
        const int symbol = input.get();

        if (symbol == std::istream::traits_type::eof()) {
            return std::unexpected(Error::kUnexpectedEnd);
        }

        value |= static_cast<std::uint64_t>(symbol) << (index * kBitsPerByte);
    }

    return value;
}

std::expected<void, Error> WriteLittleEndian(std::ostream& output, std::uint64_t value, int size) {
    for (int index = 0; index < size; ++index) {
        output.put(static_cast<char>((value >> (index * kBitsPerByte)) & 0xFFU));
    }

    if (!output) {
        return std::unexpected(Error::kWriteFailed);
    }

    return {};
}

}  // namespace

std::expected<std::uint8_t, Error> Read1B(std::istream& input) {
    const auto value = ReadLittleEndian(input, 1);

    if (!value) {
        return std::unexpected(value.error());
    }

    return static_cast<std::uint8_t>(*value);
}

std::expected<std::uint16_t, Error> Read2B(std::istream& input) {
    const auto value = ReadLittleEndian(input, 2);

    if (!value) {
        return std::unexpected(value.error());
    }

    return static_cast<std::uint16_t>(*value);
}

std::expected<std::uint32_t, Error> Read4B(std::istream& input) {
    const auto value = ReadLittleEndian(input, 4);

    if (!value) {
        return std::unexpected(value.error());
    }
    
    return static_cast<std::uint32_t>(*value);
}

std::expected<std::uint64_t, Error> Read8B(std::istream& input) {
    return ReadLittleEndian(input, 8);
}

std::expected<void, Error> Write1B(std::ostream& output, std::uint8_t value) {
    return WriteLittleEndian(output, value, 1);
}

std::expected<void, Error> Write2B(std::ostream& output, std::uint16_t value) {
    return WriteLittleEndian(output, value, 2);
}

std::expected<void, Error> Write4B(std::ostream& output, std::uint32_t value) {
    return WriteLittleEndian(output, value, 4);
}

std::expected<void, Error> Write8B(std::ostream& output, std::uint64_t value) {
    return WriteLittleEndian(output, value, 8);
}

}  // namespace bytes
