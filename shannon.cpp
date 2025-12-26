#if 0
g++ -std=c++2a $0 -o a.out && ./a.out && rm a.out
exit
#endif

#include "shannon.hpp"

#include <bitset>
#include <iostream>

int main()
{
  std::string str;
  std::cin >> str;
  auto codes = Shannon::ComputeCodes(str);

  for(char c : str) 
  {
    std::cout << c << ": (" << (int)codes[c].Length << ", " 
              << std::bitset<24>(codes[c].Bits)<< ")\n";
  }

  return 0;
}
