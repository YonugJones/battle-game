#ifndef BATTLE_H
#define BATTLE_H

#include "Fighter.h"

enum class Action
{
  Attack,
  Block,
  Heal,
};

void playerTurn(Fighter &player, Fighter &enemy);
void enemyTurn(Fighter &enemy, Fighter &player);

#endif