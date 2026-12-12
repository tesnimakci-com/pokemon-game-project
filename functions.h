#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "game_structs.h"

void initializeTypes(Type types[]);

void initializeMoves(Move **moves, int *moveCount, Type types[]);

void initializePokemons(Pokemon **pokemons, int *pokemonCount, Type types[]);

float calculateDamage(Pokemon attacker , Pokemon defender , Move move);

void applyDamage(Pokemon *attacker, Pokemon *defender, Move move, RoundLog *log);

void initialize(Player *player1, Player *player2,
    Move **moves, int *moveCount,
    Pokemon **pokemons, int *pokemonCount,
    Type types[]);


void game(Player *player1, Player *player2);

void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber);

int hasPokemonAlive(Player player);

void freeMemory(Move *moves, Pokemon *pokemons);

#endif