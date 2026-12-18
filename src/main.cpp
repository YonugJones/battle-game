/*
cmake -S . -B build                     # first time only (or after editing CMakeLists.txt)
cmake --build build                     # compile; run this every time you change code
./build/battle                          # run
cmake --build build && ./build/battle   # chain them so it only runs if the compile worked:
*/

#include <iostream>
#include <string>
#include <algorithm>
#include <cmath>
#include <limits>
#include <random>

namespace Random
{
  // One engine for the whole program, seeded once from the system's randomness
  std::mt19937 engine{std::random_device{}()};

  // Random int from min to max, inclusive
  int get(int min, int max)
  {
    std::uniform_int_distribution dist{min, max};
    return dist(engine);
  }

  // returns true `percent`% of the time, e.g. chance(25) is true 1 in 4 calls
  bool chance(int percent)
  {
    return get(1, 100) <= percent;
  }
}

struct AttackResult
{
  bool hit{};
  bool blocked{};
  bool crit{};
  int damage{};
};

class Fighter
{
  // declarations
public:
  Fighter(std::string name, int maxHp, int attack, int defense);
  void startTurn();
  bool isAlive() const;               // const = "this doesn't change the fighter"
  const std::string &getName() const; // hands back a read only reference instead of copying the string every call
  int getHp() const;
  bool isBlocking() const;
  int takeDamage(int rawDamage);
  AttackResult attack(Fighter &target) const;
  bool heal();
  bool block();
  void resetBlockStreak();

private:
  std::string m_name;
  int m_hp;
  int m_maxHp;
  int m_attack;
  int m_defense;
  bool m_isBlocking{false};
  int m_accuracy{90};
  int m_critChance{10};
  int m_blockStreak{0};
};

// Fighter definitions
Fighter::Fighter(std::string name, int maxHp, int attack, int defense)
    : m_name{name}, m_hp{maxHp}, m_maxHp{maxHp}, m_attack{attack}, m_defense{defense} {}

void Fighter::startTurn()
{
  m_isBlocking = false;
}

bool Fighter::isAlive() const
{
  return m_hp > 0;
}

const std::string &Fighter::getName() const
{
  return m_name;
}

int Fighter::getHp() const
{
  return m_hp;
}

bool Fighter::isBlocking() const
{
  return m_isBlocking;
}

int Fighter::takeDamage(int rawDamage)
{
  if (m_isBlocking)
  {
    m_isBlocking = false;
    return 0;
  }

  double reduced = rawDamage * 100.0 / (100.0 + m_defense); // 60 def takes 62.5% of hit

  int damage = static_cast<int>(std::round(reduced)); // damage is a whole number
  damage = std::max(1, damage);                       // make sure damage is at least 1 point
  m_hp = std::max(0, m_hp - damage);                  // finally, calculate health with damage taken

  return damage;
}

AttackResult Fighter::attack(Fighter &target) const
{
  AttackResult result{};

  result.blocked = target.isBlocking();

  // Roll to hit; on a miss, return early
  if (!Random::chance(m_accuracy))
    return result;

  // declare a hit
  result.hit = true;

  // get damage value
  int variance = Random::get(85, 115); // 85% to 115%
  int rawDamage = m_attack * variance / 100;

  // Roll for a crit
  if (Random::chance(m_critChance))
  {
    result.crit = true;
    rawDamage = static_cast<int>(std::round(rawDamage * 1.5)); // crit damage added to rawdamage
  }

  result.damage = target.takeDamage(rawDamage); // update damage and target takes damage

  return result;
}

bool Fighter::heal()
{
  if (m_hp < m_maxHp)
  {
    m_hp = std::min(m_hp + 10, m_maxHp);
    return true;
  }
  else
  {
    return false;
  }
}

bool Fighter::block()
{
  if (Random::chance(100 / (m_blockStreak + 1)))
  {
    m_isBlocking = true;
    m_blockStreak += 1;
    return true;
  }

  m_blockStreak = 0;
  return false;
}

void Fighter::resetBlockStreak()
{
  m_blockStreak = 0;
}

void takeTurn(const Fighter &attacker, Fighter &defender)
{
  AttackResult result = attacker.attack(defender);
  if (!result.hit)
  {
    std::cout << attacker.getName() << " attacks... and misses!\n";
  }
  else if (result.blocked)
  {
    std::cout << defender.getName() << " blocks " << attacker.getName() << "'s attack!\n";
  }
  else if (result.crit)
  {
    std::cout << "CRITICAL HIT! " << attacker.getName() << " hits " << defender.getName() << " for " << result.damage << " damage!\n";
  }
  else
  {
    std::cout << attacker.getName() << " hits " << defender.getName() << " for " << result.damage << " damage\n";
  }
}

int getPlayerChoice()
{
  while (true)
  {
    std::cout << "Your move:\n 1) Attack\n 2) Block\n 3) Heal\n> ";
    int choice{};
    std::cin >> choice;

    if (std::cin.fail()) // user inputs non number
    {
      std::cin.clear();                                                   // reset the error state
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // throw away the bad input
      std::cout << "Please enter a number.\n";
      continue; // ask again
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // clear leftover input after number, no limit on how many characters to skip.
    if (choice >= 1 && choice <= 3)
      return choice;

    std::cout << "Pick 1, 2, or 3.\n";
  }
}

void playerTurn(Fighter &player, Fighter &enemy)
{
  player.startTurn();
  int choice = getPlayerChoice();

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