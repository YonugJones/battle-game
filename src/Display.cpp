#include "Display.h"
#include "Fighter.h"
#include <string>
#include <iostream>
#include <iomanip>

std::string Display::hpBar(const Fighter &fighter)
{
  constexpr int barWidth{20};
  int filled = fighter.getHp() * barWidth / fighter.getMaxHp();

  return "[" + std::string(static_cast<std::size_t>(filled), '#') + std::string(static_cast<std::size_t>(barWidth - filled), '-') + "]";
}

void printFighterLine(const Fighter &fighter)
{
  std::string hpText = std::to_string(fighter.getHp()) + "/" + std::to_string(fighter.getMaxHp()) + " hp";

  std::cout << std::left
            << std::setw(12) << fighter.getName()
            << Display::hpBar(fighter) << "  "
            << std::setw(11) << hpText;
  if (fighter.isBlocking())
  {
    std::cout << "  " << "[BLOCKING]" << '\n';
  }
  else
  {
    std::cout << '\n';
  }
}

void Display::printStatus(int round, const Fighter &player, const Fighter &enemy)
{
  std::cout << "\n=================  Round " << round << "  =================\n";
  printFighterLine(player);
  printFighterLine(enemy);
}

void Display::printMenu(const Fighter &player)
{
  std::cout << '\n';
  std::cout << std::left;
  std::cout << std::setw(12)
            << "1) Attack "
            << player.getMinDamage()
            << '-' << player.getMaxDamage()
            << " dmg | "
            << player.getAccuracy()
            << "% hit | "
            << player.getCritChance()
            << "% crit\n";
  std::cout << std::setw(12)
            << "2) Block "
            << player.getBlockChance()
            << "% chance to block the next hit\n";
  std::cout << std::setw(12)
            << "3) Heal"
            << "+"
            << player.getHealAmount()
            << " hp\n\n";
  std::cout << std::setw(12)
            << "4) View stats\n";
  std::cout << "\n> ";
}

void Display::printStats(const Fighter &player)
{
  std::cout << '\n';
  std::cout << std::left;
  std::cout << std::setw(12)
            << "Attack: "
            << player.getAttack()
            << '\n'
            << std::setw(12)
            << "Defense: "
            << player.getDefense()
            << '\n';
}