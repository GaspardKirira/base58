#include <base58/base58.hpp>

#include <iostream>
#include <vector>

int main()
{
  std::vector<std::uint8_t> data{
      0x00, 0x01, 0x02, 0xFF, 0x10};

  const std::string encoded = base58::encode(data);

  std::cout << "encoded: " << encoded << "\n";

  return 0;
}
