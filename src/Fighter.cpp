#include "Fighter.h"
#include "Random.h"
#include <algorithm>
#include <cmath>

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