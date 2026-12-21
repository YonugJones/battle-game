#ifndef FIGHTER_H
#define FIGHTER_H

#include <string>

struct AttackResult
{
  bool hit{};
  bool blocked{};
  bool crit{};
  int damage{};
};

class Fighter
{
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

#endif