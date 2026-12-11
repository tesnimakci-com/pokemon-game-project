#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "game_structs.h"

void initializeTypes(Type types[]);

void initializeMoves(Move **moves, int *moveCount, Type types[]);

void initializePokemons(Pokemon **pokemons, int *pokemonCount, Type types[]);

float calculateDamage(Pokemon attacker , Pokemon defender , Move move);

#endif