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

float getTypeMultiplier(Type attackType, Type defenderType){
    int i;

    for (i = 0; i < 19; i++){
        if (strcmp(attackType.effects[i].defName, defenderType.name) == 0){
            return attackType.effects[i].multiplier;
        }
    }

    return 1.0;
}

float calculateDamage(Pokemon attacker, Pokemon defender, Move move){
    float damage;
    float typeMultiplier1;
    float typeMultiplier2;
    int criticalHit;



    if (move.category == PHYSICAL){
        damage = (move.power * attacker.attack) / defender.defense;
    }
    else{
        damage = (move.power * attacker.spAtk) / defender.spDef;
    }

    typeMultiplier1 = getTypeMultiplier(move.type, defender.types[0]);
    typeMultiplier2 = getTypeMultiplier(move.type, defender.types[1]);

    damage = damage * typeMultiplier1 * typeMultiplier2;
    
    if (strcmp(move.type.name, attacker.types[0].name) == 0 || strcmp(move.type.name, attacker.types[1].name) == 0){
        damage = damage * 1.5;
    }
    criticalHit = rand() % 100;
    if (criticalHit < 10){
        damage = damage * 2;
    }
    return damage;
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
    float damage;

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
    damage = calculateDamage(
        player1.Pokemons[0],
        player2.Pokemons[0],
        player1.Pokemons[0].moves[0]
    );
    printf("\nDamage: %.2f\n", damage);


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