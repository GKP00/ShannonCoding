#include <array>
#include <bit>
#include <cstdint>
#include <algorithm>
#include <string>
#include <string_view>
#include <numeric>

namespace Shannon
{

struct Code { uint8_t Length: 8; uint32_t Bits: 24; };

//Returns a prefix code lookup table for symbols in the given input.
//Only table entries at actual occuring input symbol offsets are valid.
std::array<Code, 256> ComputeCodes(std::string_view input)
{
  std::array<Code, 256> syms; //Code is used but fields are temporarily used differently
  std::generate(syms.begin(), syms.end(), []()
  {
    static uint8_t c = 0;
    return Code{c++, 0}; //Length stores symbol and Bits stores frequency / probability
  });

  //count symbol frequencies
  for(char c : input) ++syms[c].Bits;

  //sort symbols by frequency
  std::sort(syms.begin(), syms.end(), [](auto a, auto b){ return a.Bits > b.Bits; });

  //convert frequencies to probabilities
  for(auto i = 0; syms[i].Bits; ++i) syms[i].Bits = (syms[i].Bits << 24) / input.length();

  for(auto i = 0; syms[i].Bits; ++i)
  {
    static uint32_t cum_p = 0;
    uint32_t sym_p = syms[i].Bits;
    uint8_t symbol = syms[i].Length;

    //compute code length as l = -ceil( log_2(sym_p) ) /AKA n leading 0s + 1
    syms[i].Length = std::countl_zero(sym_p) - 8 + 1; //-8 because its 24bit but passed as 32bit

    //set Bits to the current cumulative probability
    syms[i].Bits = cum_p;

    //swap this entry back to its symbol offset in the array
    if( (symbol < i) || !syms[symbol].Bits ) std::swap(syms[i], syms[symbol]);
    
    //increment the cumulative probability
    cum_p += sym_p;
  }

  return syms;
}

}
