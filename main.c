#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "functions.h"

int main(){
    Type types[18];

    Move *moves = NULL;
    int moveCount = 0;

    Pokemon *pokemons = NULL;
    int pokemonCount = 0;

    srand(time(NULL));

    initializeTypes(types);
    initializeMoves(&moves, &moveCount, types);
    initializePokemons(&pokemons, &pokemonCount, types);

    printf("Total Moves: %d\n", moveCount);
    printf("Total Pokemons: %d\n", pokemonCount);
     
    int randomIndex = rand() % pokemonCount;
    printf(" Random Pokemon: %s\n", pokemons[randomIndex].name);

    return 0;

}