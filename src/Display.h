#ifndef DISPLAY_H
#define DISPLAY_H

#include "Fighter.h"
#include <string>

namespace Display
{
  std::string hpBar(const Fighter &fighter);
  void printStatus(int round, const Fighter &player, const Fighter &enemy);
  void printMenu(const Fighter &player);
  void printStats(const Fighter &player);
}

#endif