#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "functions.h"

    int isPokemonInTeam(Player player , Pokemon pokemon , int count){
        int i;
        for (i = 0; i < count; i++){
            if (strcmp(player.Pokemons[i].name, pokemon.name) == 0){
                return 1;
            }
        }
        return 0;
    }
    int isMoveInPokemon(Pokemon pokemon, Move move, int count){
    
    int i;

    for (i = 0; i < count; i++){
        if (strcmp(pokemon.moves[i].name, move.name) == 0)
        {
            return 1;
        }
    }

    return 0;
}

int main()
{
    Type types[18];

    Move *moves = NULL;
    int moveCount = 0;

    Pokemon *pokemons = NULL;
    int pokemonCount = 0;

    Player player1;
    Player player2;

    srand(time(NULL));

    initializeTypes(types);
    initializeMoves(&moves, &moveCount, types);
    initializePokemons(&pokemons, &pokemonCount, types);

    strcpy(player1.name, "Player 1");
    strcpy(player2.name, "Player 2");

    player1.currentIndex = 0;
    player2.currentIndex = 0;

    int i;

    for (i = 0; i < 6; i++){
        int randomIndex1;
        int randomIndex2;

    do{
            randomIndex1 = rand() % pokemonCount;
    } 
    while (isPokemonInTeam(player1, pokemons[randomIndex1], i));

    do{
            randomIndex2 = rand() % pokemonCount;
    } 
    while (isPokemonInTeam(player2, pokemons[randomIndex2], i));

        player1.Pokemons[i] = pokemons[randomIndex1];
        player2.Pokemons[i] = pokemons[randomIndex2];
    }

   for (i = 0; i < 6; i++){
    int j;
    int randomMoveIndex1;
    int randomMoveIndex2;

    for (j = 0; j < 4; j++){
        do{
            randomMoveIndex1 = rand() % moveCount;
        }
        while (isMoveInPokemon(player1.Pokemons[i], moves[randomMoveIndex1], j));

        do{
            randomMoveIndex2 = rand() % moveCount;
        }
        while (isMoveInPokemon(player2.Pokemons[i], moves[randomMoveIndex2], j));

        player1.Pokemons[i].moves[j] = moves[randomMoveIndex1];
        player2.Pokemons[i].moves[j] = moves[randomMoveIndex2];
    }
}

    printf("Total Moves: %d\n", moveCount);
    printf("Total Pokemons: %d\n", pokemonCount);

    printf("\n%s's Team:\n", player1.name);
    for (i = 0; i < 6; i++){
        printf("%d. %s\n", i + 1 , player1.Pokemons[i].name);
        int j;
        for (j = 0; j < 4; j++){
            printf("  - %s\n", player1.Pokemons[i].moves[j].name);
        }
    }
    printf("\n%s's Team:\n", player2.name);
    for (i = 0; i < 6; i++){
        printf("%d. %s\n", i + 1, player2.Pokemons[i].name);
        int j;
        for (j = 0; j < 4; j++){
            printf("  - %s\n", player2.Pokemons[i].moves[j].name);
        }
    }
   
    free(moves);
    free(pokemons);
    
    return 0;

}