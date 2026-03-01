/**
 * @file base58.hpp
 * @brief Base58 encoding/decoding (Bitcoin alphabet) for user-friendly IDs.
 *
 * Provides deterministic Base58 encode/decode helpers using the
 * Bitcoin alphabet:
 *
 * 123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz
 *
 * Designed for:
 * - User-friendly identifiers
 * - Public IDs
 * - Blockchain-style encodings
 * - Short non-ambiguous strings
 *
 * No checksum (this is pure Base58, not Base58Check).
 *
 * Requirements: C++17+
 * Header-only. Zero external dependencies.
 */

#ifndef BASE58_BASE58_HPP
#define BASE58_BASE58_HPP

#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace base58
{
  inline constexpr const char *alphabet =
      "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";

  namespace detail
  {
    inline int8_t decode_table_value(char c)
    {
      if (c >= '1' && c <= '9')
        return c - '1';
      if (c >= 'A' && c <= 'H')
        return c - 'A' + 9;
      if (c >= 'J' && c <= 'N')
        return c - 'J' + 17;
      if (c >= 'P' && c <= 'Z')
        return c - 'P' + 22;
      if (c >= 'a' && c <= 'k')
        return c - 'a' + 33;
      if (c >= 'm' && c <= 'z')
        return c - 'm' + 44;
      return -1;
    }
  }

  /**
   * @brief Encode binary data into Base58 string.
   *
   * Preserves leading zero bytes as '1'.
   */
  inline std::string encode(const std::vector<std::uint8_t> &input)
  {
    if (input.empty())
      return {};

    std::vector<std::uint8_t> digits((input.size() * 138 / 100) + 1);
    std::size_t digits_len = 1;

    for (std::uint8_t byte : input)
    {
      int carry = byte;
      for (std::size_t i = 0; i < digits_len; ++i)
      {
        carry += digits[i] << 8;
        digits[i] = carry % 58;
        carry /= 58;
      }

      while (carry)
      {
        digits[digits_len++] = carry % 58;
        carry /= 58;
      }
    }

    std::string result;

    // leading zeros
    for (std::uint8_t byte : input)
    {
      if (byte == 0)
        result.push_back('1');
      else
        break;
    }

    for (std::size_t i = 0; i < digits_len; ++i)
      result.push_back(alphabet[digits[digits_len - 1 - i]]);

    return result;
  }

  /**
   * @brief Decode Base58 string into binary data.
   *
   * Throws std::runtime_error on invalid character.
   */
  inline std::vector<std::uint8_t> decode(std::string_view input)
  {
    if (input.empty())
      return {};

    std::vector<std::uint8_t> bytes((input.size() * 733 / 1000) + 1);
    std::size_t bytes_len = 1;

    for (char c : input)
    {
      const int8_t val = detail::decode_table_value(c);
      if (val < 0)
        throw std::runtime_error("base58: invalid character");

      int carry = val;
      for (std::size_t i = 0; i < bytes_len; ++i)
      {
        carry += bytes[i] * 58;
        bytes[i] = carry & 0xFF;
        carry >>= 8;
      }

      while (carry)
      {
        bytes[bytes_len++] = carry & 0xFF;
        carry >>= 8;
      }
    }

    std::vector<std::uint8_t> result;

    // leading '1' → zero bytes
    for (char c : input)
    {
      if (c == '1')
        result.push_back(0);
      else
        break;
    }

    for (std::size_t i = 0; i < bytes_len; ++i)
      result.push_back(bytes[bytes_len - 1 - i]);

    return result;
  }

} // namespace base58

#endif
