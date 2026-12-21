/*
cmake -S . -B build                     # first time only (or after editing CMakeLists.txt)
cmake --build build                     # compile; run this every time you change code
./build/battle                          # run
cmake --build build && ./build/battle   # chain them so it only runs if the compile worked:
*/

#include <iostream>
#include "Fighter.h"
#include "Battle.h"

int main()
{
  std::cout << "\nBattle begins!\n\n";

  Fighter zhaoYun{"Zhao Yun", 100, 50, 50};
  Fighter xiahouDun{"Xiahou Dun", 100, 40, 60};

  int currentRound{1};

  // Battle loop
  while (zhaoYun.isAlive() && xiahouDun.isAlive())
  {

    std::cout << "Round " << currentRound << "!\n";
    std::cout << zhaoYun.getName() << ": " << zhaoYun.getHp() << " hp | " << xiahouDun.getName() << ": " << xiahouDun.getHp() << " hp\n";
    playerTurn(zhaoYun, xiahouDun);
    if (xiahouDun.isAlive())
    {
      takeTurn(xiahouDun, zhaoYun);
    }

    currentRound++;
  }

  const Fighter &winner = zhaoYun.isAlive() ? zhaoYun : xiahouDun;

  std::cout << "Battle over! Winner is: " << winner.getName() << "!\n\n";

  return 0;
}