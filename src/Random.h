#ifndef RANDOM_H
#define RANDOM_H

#include <random>

namespace Random
{
  // One engine for the whole program, seeded once from the system's randomness
  inline std::mt19937 engine{std::random_device{}()};

  // Random int from min to max, inclusive
  inline int get(int min, int max)
  {
    std::uniform_int_distribution dist{min, max};
    return dist(engine);
  }

  // returns true `percent`% of the time, e.g. chance(25) is true 1 in 4 calls
  inline bool chance(int percent)
  {
    return get(1, 100) <= percent;
  }
}

#endif

// use inline. This header has definitions, not just declaration
// Since both Fighter.cpp and Battle.cpp will use this header file, without inline,
// each cpp file would get a copy of engine and get, and the linker would fail
// with a "duplicate symbol" error.