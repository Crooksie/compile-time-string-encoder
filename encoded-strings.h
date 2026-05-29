#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <iterator>
#include <string>
#include <utility>

namespace EncodedStrings
{
/**
 * @brief       Encodes a character in a way undetectable by the "strings"
 *              utility.
 *
 * @see         https://linux.die.net/man/1/strings
 *
 * @param[in]   c   The character to encode.
 *
 * @return      The encoded character.
 */
constexpr auto encodeCharacter(const char c)
{
	return static_cast<std::uint64_t>(c) ^ 0xf0f0f0f00f0f0f0f;
}

/**
 * @brief       Decodes a character, reversing the operation of
 *              EncodedStrings::encodeCharacter function.
 *
 * @param[in]   c       The character to decode.
 *
 * @return      The decoded character.
 */
constexpr auto decodeCharacter(const char c)
{
	return static_cast<char>(c) ^ 0xf0f0f0f00f0f0f0f;
}

/**
 * @brief       Helper function to handle encoded of strings for the
 *              EncodedString function.
 *
 * @tparam      N                   The length of the string.
 *
 * @tparam      Nums                An index sequence for the string in form
 *                                  0...N.
 *
 * @param[in]   str                 The unencoded string.
 *
 * @param[in]   integerSequence     An unused parameter used to pass in Nums
 *                                  template parameter.
 *
 * @return      The encoded string data.
 */
template<unsigned N, std::size_t... Nums>
constexpr const auto encodeCStringHelper(
	const char (&str)[N],
	[[maybe_unused]] std::integer_sequence<std::size_t , Nums...> integerSequence)
{
	return std::array<std::uint64_t, N>{{encodeCharacter(str[Nums])...}};
}

/**
 * @brief       Encodes a C String at compile time.
 *
 * @tparam      N       The length of the C String.
 *
 * @param[in]   str     The C String to encode.
 *
 * @return      The encoded string data.
 */
template<unsigned N>
constexpr const std::array<std::uint64_t, N> encode_cstring(const char (&str)[N])
{
	return  encodeCStringHelper(
		str,
		std::make_integer_sequence<std::size_t, N>());
}

/**
 * @brief       A class representing a compile time encoded string that can
 *              be decoded at runtime.  Used to obscure string data from reverse
 *              engineering tools such as the gnu 'strings' executable.
 *
 *              The following code demonstrates how to use this class:
 * @code{cpp}
 *      // It is vital that you store the encoded string in a constexpr variable
 *      constexpr auto es = EncodedStrings::EncodedString{"Hello World"};
 *      std::cout << es.decode() << std::endl;
 * @endcode
 *
 * @remark      It is vital that you store this class within a constexpr
 *              variable.
 *
 * @see         https://linux.die.net/man/1/strings
 *
 *
 * @tparam      N   The length of the decoded string.
 */
template<std::size_t N>
class EncodedString
{
public:
	/**
	 * @brief       Constructs a new instance of the EncodedString from a C
	 *              string literal (a double quoted string).
	 *
	 * @param[in]   str     The string to encode.
	 */
	constexpr explicit EncodedString(const char (&str)[N]) :
		m_encodedString(encode_cstring(str))
	{}

	/**
	 * @brief       Decodes the encoded string at runtime.
	 *
	 * @return      The decoded string.
	 */
	std::string decode() const
	{
		std::string returnValue;
		std::transform(
			m_encodedString.cbegin(),
			std::prev(m_encodedString.cend()),
			std::back_inserter(returnValue),
			decodeCharacter);
		return returnValue;
	}

private:
	/** The encoded string data. */
	const std::array<std::uint64_t, N> m_encodedString;
};

} // namespace EncodedStrings
