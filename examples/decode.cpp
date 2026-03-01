#include <base58/base58.hpp>

#include <iostream>
#include <vector>

static void print_hex(const std::vector<std::uint8_t> &data)
{
  for (std::uint8_t b : data)
    std::cout << std::hex << static_cast<int>(b) << " ";
  std::cout << "\n";
}

int main()
{
  const std::string input = "1LQX"; // example

  try
  {
    const auto decoded = base58::decode(input);

    std::cout << "decoded bytes: ";
    print_hex(decoded);
  }
  catch (const std::exception &e)
  {
    std::cerr << "error: " << e.what() << "\n";
  }

  return 0;
}
