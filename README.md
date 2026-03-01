# base58

Base58 encoding/decoding (Bitcoin alphabet) for user-friendly IDs.

`base58` provides deterministic Base58 helpers using the Bitcoin alphabet:

- Encode raw bytes into a compact human-friendly string
- Decode Base58 strings back into raw bytes
- Preserve leading zero bytes as `1`
- Reject invalid characters (`0`, `O`, `I`, `l`, etc.)

Header-only. Zero external dependencies.

## Download

https://vixcpp.com/registry/pkg/gaspardkirira/base58

## Why base58?

Base58 encoding is common when you need user-facing identifiers:

- Public IDs and share links
- Wallet-like strings
- Invitation codes
- Short tokens without ambiguous characters
- Systems where copy/paste reliability matters

Using Base64 directly often leads to:

- `+` and `/` characters in URLs
- Padding (`=`) in output
- Confusing look-alike characters
- Need for extra URL escaping

This library provides:

- Bitcoin alphabet (no ambiguous chars)
- Deterministic encode/decode
- Correct leading zero handling
- Simple API with explicit error handling

No checksum.
No hidden normalization.
No external crypto dependency.

Just Base58 primitives.

## Installation

### Using Vix Registry

```bash
vix add gaspardkirira/base58
vix deps
```

### Manual

```bash
git clone https://github.com/GaspardKirira/base58.git
```

Add the `include/` directory to your project.

## Dependency

Requires C++17 or newer.

No external dependencies.

## Quick Examples

### Encode Bytes

```cpp
#include <base58/base58.hpp>
#include <iostream>
#include <vector>

int main()
{
    std::vector<std::uint8_t> data{0x00, 0x01, 0x02, 0xFF, 0x10};

    std::cout << base58::encode(data) << "\n";
}
```

### Decode String

```cpp
#include <base58/base58.hpp>
#include <iostream>

int main()
{
    try
    {
        auto bytes = base58::decode("1LQX");
        std::cout << bytes.size() << "\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << "\n";
    }
}
```

### Generate User-Friendly ID

```cpp
#include <base58/base58.hpp>
#include <iostream>
#include <random>
#include <vector>

int main()
{
    std::vector<std::uint8_t> bytes(16);

    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<int> dist(0, 255);

    for (auto& b : bytes)
        b = static_cast<std::uint8_t>(dist(gen));

    std::cout << base58::encode(bytes) << "\n";
}
```

## API Overview

```cpp
base58::encode(bytes);
base58::decode(std::string_view);
```

## Alphabet

Uses the Bitcoin Base58 alphabet:

```text
123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz
```

Characters excluded to avoid confusion:

- `0` (zero)
- `O` (capital o)
- `I` (capital i)
- `l` (lowercase L)

## Complexity

Let:

- N = number of input bytes
- M = length of Base58 string

| Operation | Time Complexity |
|----------|------------------|
| Encode   | O(N²) (small inputs are fast) |
| Decode   | O(M²) (small strings are fast) |

This implementation is optimized for typical ID sizes (8 to 64 bytes).
For huge payloads, Base58 is not the right tool.

## Semantics

- Leading zero bytes become leading `1` characters.
- Decoding preserves leading `1` as zero bytes.
- Invalid characters throw `std::runtime_error`.
- This is Base58 only, not Base58Check.

## Design Principles

- Explicit over implicit
- Deterministic behavior
- Minimal API surface
- Header-only simplicity
- No cryptographic assumptions

If you need:

- Checksummed identifiers (Base58Check)
- Address formats
- Key serialization formats

Build them on top of this layer.

## Tests

```bash
vix build
vix test
```

Tests verify:

- Encode/decode roundtrip
- Leading zero handling
- Invalid character rejection

## License

MIT License\
Copyright (c) Gaspard Kirira

