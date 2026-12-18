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

/** @brief Читает 1 байт из потока. @return Число или ошибку конца потока. */
std::expected<std::uint8_t, Error> Read1B(std::istream& input);
/** @brief Читает 2 байта в little-endian. @return Число или ошибку чтения. */
std::expected<std::uint16_t, Error> Read2B(std::istream& input);
/** @brief Читает 4 байта в little-endian. @return Число или ошибку чтения. */
std::expected<std::uint32_t, Error> Read4B(std::istream& input);
/** @brief Читает 8 байт в little-endian. @return Число или ошибку чтения. */
std::expected<std::uint64_t, Error> Read8B(std::istream& input);

/** @brief Записывает 1 байт. @param output Выходной поток. @param value Число. @return Ошибку записи или успех. */
std::expected<void, Error> Write1B(std::ostream& output, std::uint8_t value);
/** @brief Записывает 2 байта в little-endian. @param output Поток. @param value Число. @return Ошибку записи или успех. */
std::expected<void, Error> Write2B(std::ostream& output, std::uint16_t value);
/** @brief Записывает 4 байта в little-endian. @param output Поток. @param value Число. @return Ошибку записи или успех. */
std::expected<void, Error> Write4B(std::ostream& output, std::uint32_t value);
/** @brief Записывает 8 байт в little-endian. @param output Поток. @param value Число. @return Ошибку записи или успех. */
std::expected<void, Error> Write8B(std::ostream& output, std::uint64_t value);

}  // namespace bytes
