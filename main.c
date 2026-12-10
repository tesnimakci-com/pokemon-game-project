#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "functions.h"

int main(){
    Type types[18];

    Move *moves = NULL;
    int moveCount = 0;

    Pokemon *pokemons = NULL;
    int pokemonCount = 0;
    Player player1;
    Player player2;

    strcpy(player1.name, "Player 1");
    strcpy(player2.name, "Player 2");

    player1.currentIndex = 0;
    player2.currentIndex = 0;


    int i;

    for (i = 0; i < 6; i++){

        int randomIndex1 = rand() % pokemonCount;
        int randomIndex2 = rand() % pokemonCount;

        player1.Pokemons[i] = pokemons[randomIndex1];
        player2.Pokemons[İ] = pokemons[randomIndex2];
    
    }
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