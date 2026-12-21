#ifndef BATTLE_H
#define BATTLE_H

#include "Fighter.h"

void takeTurn(const Fighter &attacker, Fighter &defender);
int getPlayerChoice();
void playerTurn(Fighter &player, Fighter &enemy);

#endif