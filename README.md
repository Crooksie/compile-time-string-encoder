# Encoded Strings

A C++ library for compile-time string encoding to obscure ASCII strings in compiled binaries.

## Overview

This project provides a mechanism to encode string literals at compile-time, making them harder to find using simple static analysis tools like the GNU `strings` utility. The strings are stored in an encoded format in the binary and are only decoded at runtime when needed.

**Note:** This is an example implementation using a simple XOR-based encoding. It is intended to demonstrate the concept and can be extended with stronger encoding or encryption algorithms if desired.

## How it Works

The library uses C++ `constexpr` capabilities to perform encoding during compilation. 

1. **Compile-time Encoding:** When you wrap a string literal in `EncodedStrings::EncodedString`, the characters are transformed (XORed with a 64-bit mask) and stored as an array of integers.
2. **Runtime Decoding:** The `decode()` method reverses the transformation at runtime to return the original string.

## Usage

To use the library, include `encoded-strings.h` and wrap your sensitive strings in `EncodedStrings::EncodedString`. 

**Important:** You must declare the `EncodedString` object as `constexpr` to ensure the encoding happens at compile-time.

```cpp
#include <iostream>
#include "encoded-strings.h"

int main()
{
    // The string "Hello World" is encoded at compile-time
    constexpr auto secret = EncodedStrings::EncodedString{"Hello World"};
    
    // A regular string literal will be visible in the binary
    const char* not_secret = "not a secret";

    // Decode and use the string at runtime
    std::cout << secret.decode() << std::endl;

    return 0;
}
```

## Security Considerations

- **Example Implementation:** The current XOR mask is static. For production use, consider using a more robust algorithm or a per-string random seed.
- **Obfuscation, not Encryption:** This tool provides obfuscation to hinder casual inspection. A determined reverse engineer can still locate the decoding logic and extract the strings.
- **Memory:** Once `decode()` is called, the decoded string exists in memory in plaintext.

## Requirements

- C++17 or later (for `constexpr` and `std::integer_sequence` support).
