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
  int getMaxHp() const;
  int getAttack() const;
  int getDefense() const;
  int getHealAmount() const;
  int getAccuracy() const;
  int getCritChance() const;
  int getMinDamage() const;
  int getMaxDamage() const;
  bool isBlocking() const;
  int takeDamage(int rawDamage);
  AttackResult attack(Fighter &target) const;
  bool heal();
  int getBlockChance() const;
  bool block();
  void resetBlockStreak();

private:
  std::string m_name;
  int m_hp;
  int m_maxHp;
  int m_attack;
  int m_defense;
  int m_healAmount{10};
  bool m_isBlocking{false};
  int m_accuracy{90};
  int m_critChance{10};
  int m_blockStreak{0};
  static constexpr int k_minVariance{85};
  static constexpr int k_maxVariance{115};
};

#endif // FIGHTER_H