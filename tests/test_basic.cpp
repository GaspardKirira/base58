#include <base58/base58.hpp>

#include <cassert>
#include <string>
#include <vector>

static void test_roundtrip()
{
  std::vector<std::uint8_t> data{0x00, 0x01, 0x02, 0xFF, 0x10};

  const std::string encoded = base58::encode(data);
  const auto decoded = base58::decode(encoded);

  assert(decoded == data);
}

static void test_leading_zero()
{
  std::vector<std::uint8_t> data{0x00, 0x00, 0x01};

  const std::string encoded = base58::encode(data);
  assert(encoded.rfind("11", 0) == 0);

  const auto decoded = base58::decode(encoded);
  assert(decoded == data);
}

static void test_invalid_character()
{
  bool threw = false;

  try
  {
    (void)base58::decode("0OIl"); // invalid in Bitcoin alphabet
  }
  catch (const std::runtime_error &)
  {
    threw = true;
  }

  assert(threw);
}

int main()
{
  test_roundtrip();
  test_leading_zero();
  test_invalid_character();
  return 0;
}
