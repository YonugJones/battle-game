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

int Fighter::getMaxHp() const
{
  return m_maxHp;
}

int Fighter::getAttack() const
{
  return m_attack;
}

int Fighter::getDefense() const
{
  return m_defense;
}

int Fighter::getHealAmount() const
{
  return m_healAmount;
}

int Fighter::getAccuracy() const
{
  return m_accuracy;
}

int Fighter::getCritChance() const
{
  return m_critChance;
}

int Fighter::getMinDamage() const
{
  return m_attack * k_minVariance / 100;
}

int Fighter::getMaxDamage() const
{
  return m_attack * k_maxVariance / 100;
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

  if (!Random::chance(m_accuracy))
    return result;

  result.hit = true;

  int variance = Random::get(k_minVariance, k_maxVariance); // 85% to 115%
  int rawDamage = m_attack * variance / 100;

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
    m_hp = std::min(m_hp + getHealAmount(), m_maxHp);
    return true;
  }
  else
  {
    return false;
  }
}

int Fighter::getBlockChance() const
{
  return 100 / (m_blockStreak + 1);
}

bool Fighter::block()
{
  if (Random::chance(getBlockChance()))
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