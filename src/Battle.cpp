#include "Battle.h"
#include "Display.h"
#include <iostream>
#include <limits>
#include <cstdlib>

void takeTurn(const Fighter &attacker, Fighter &defender)
{
  AttackResult result = attacker.attack(defender);
  if (!result.hit) // if miss
  {
    std::cout << '\n'
              << attacker.getName() << " attacks... and misses!\n";
  }
  else if (result.blocked) // if block
  {
    std::cout << '\n'
              << defender.getName() << " blocks " << attacker.getName() << "'s attack!\n";
  }
  else if (result.crit) // if crit
  {
    std::cout << '\n'
              << "CRITICAL HIT! " << attacker.getName() << " hits " << defender.getName() << " for " << result.damage << " damage!\n";
  }
  else // regular hit
  {
    std::cout << '\n'
              << attacker.getName() << " hits " << defender.getName() << " for " << result.damage << " damage\n";
  }
}

int getPlayerChoice(const Fighter &player)
{
  while (true)
  {
    Display::printMenu(player);
    int choice{};
    std::cin >> choice;

    if (std::cin.fail()) // user inputs non number
    {
      if (std::cin.eof()) // input stream closed (Ctrl+D), so nothing more will ever come
      {
        std::cout << "\nInput closed. Exiting.\n";
        std::exit(0);
      }

      std::cin.clear();                                                   // reset the error state
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // throw away the bad input
      std::cout << "Please enter a number.\n";
      continue; // ask again
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear leftover input after number, no limit on how many characters to skip.
    if (choice >= 1 && choice <= 3)
      return choice;

    if (choice == 4)
    {
      Display::printStats(player);
      continue;
    }

    std::cout << "Pick 1, 2, 3, or 4\n";
  }
}

void playerTurn(Fighter &player, Fighter &enemy)
{
  player.startTurn();
  int choice = getPlayerChoice(player);

  switch (choice)
  {
  case 1:
    takeTurn(player, enemy);
    player.resetBlockStreak();
    break;

  case 2:
    if (player.block())
    {
      std::cout << player.getName() << " stands guard!\n";
    }
    else
    {
      std::cout << player.getName() << " tries to block... but stumbles!\n";
    }
    break;

  case 3:
    if (player.heal())
    {
      std::cout << player.getName() << " heals! hp: " << player.getHp() << '\n';
    }
    else
    {
      std::cout << player.getName() << " is already at full health!\n";
    }
    player.resetBlockStreak();
    break;

  default:
    break;
  }
}