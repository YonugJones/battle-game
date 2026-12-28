#include "Battle.h"
#include "Display.h"
#include "Random.h"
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

Action getPlayerChoice(const Fighter &player)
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
      switch (choice)
      {
      case 1:
        return Action::Attack;
      case 2:
        return Action::Block;
      case 3:
        return Action::Heal;
      }

    if (choice == 4)
    {
      Display::printStats(player);
      continue;
    }

    std::cout << "Pick 1, 2, 3, or 4\n";
  }
}

void performAction(Fighter &actor, Fighter &opponent, Action action)
{
  switch (action)
  {

  case Action::Attack:
    takeTurn(actor, opponent);
    actor.resetBlockStreak();
    break;

  case Action::Block:
    if (actor.block())
    {
      std::cout << actor.getName() << " stands guard!\n";
    }
    else
    {
      std::cout << actor.getName() << " tries to block... but stumbles!\n";
    }
    break;

  case Action::Heal:
    if (actor.heal())
    {
      std::cout << actor.getName() << " heals! hp: " << actor.getHp() << '\n';
    }
    else
    {
      std::cout << actor.getName() << " is already at full health!\n";
    }
    actor.resetBlockStreak();
    break;
  }
}

Action chooseEnemyAction(const Fighter &self, const Fighter &opponent)
{
  // Rule 1: Be more aggressive when opponent is low health
  if (opponent.getHp() * 100 < opponent.getMaxHp() * 20)
  {
    return Action::Attack;
  }

  // Rule 2: low on health, heal
  if (self.getHp() * 100 < self.getMaxHp() * 30 && Random::chance(60))
  {
    return Action::Heal;
  }

  // Rule 3: blocking
  if (self.getBlockChance() == 100 && Random::chance(25)) // 1 in 4 on 100% block chance
  {
    return Action::Block;
  }
  else if (self.getBlockChance() >= 50 && Random::chance(10)) // 1 in 10 otherwise
  {
    return Action::Block;
  }

  // Default enemy attacks
  return Action::Attack;
}

void playerTurn(Fighter &player, Fighter &enemy)
{
  player.startTurn();
  Action action = getPlayerChoice(player);
  performAction(player, enemy, action);
}

void enemyTurn(Fighter &enemy, Fighter &player)
{
  enemy.startTurn();
  Action action = chooseEnemyAction(enemy, player);
  performAction(enemy, player, action);
}