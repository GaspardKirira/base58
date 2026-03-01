#include <base58/base58.hpp>

#include <iostream>
#include <random>
#include <vector>

int main()
{
  // Generate 16 random bytes
  std::vector<std::uint8_t> bytes(16);

  std::random_device rd;
  std::mt19937_64 gen(rd());
  std::uniform_int_distribution<int> dist(0, 255);

  for (auto &b : bytes)
    b = static_cast<std::uint8_t>(dist(gen));

  const std::string id = base58::encode(bytes);

  std::cout << "generated id: " << id << "\n";

  return 0;
}
