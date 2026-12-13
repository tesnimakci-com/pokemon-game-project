#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

int initializeTypes(Type types[]){
    FILE *file = fopen("types.txt", "r");

    if (file == NULL){
        printf("Error opening types.txt\n");
        return 0;
    }

    int i;
    int j;

    for (i = 0; i < 18; i++){
        fscanf(file, "%49s", types[i].name);

        for (j = 0; j < 18; j++){
            fscanf(file, "%49s %f",
                   types[i].effects[j].defName,
                   &types[i].effects[j].multiplier);

            strcpy(types[i].effects[j].atkName, types[i].name);
        }

        types[i].effects[18].multiplier = 1;
        strcpy(types[i].effects[18].atkName, types[i].name);
        strcpy(types[i].effects[18].defName, "None");
    }

    fclose(file);
    return 1;
}

int initializeMoves(Move **moves, int *moveCount, Type types[]){
    FILE *file = fopen("moves.txt", "r");

    if (file == NULL){
        printf("Error opening moves.txt\n");
        return 0;
    }

    *moveCount = 0;

    char line[200];

    while (fgets(line, sizeof(line), file) != NULL){
        (*moveCount)++;
    }

    rewind(file);

    *moves = malloc(*moveCount * sizeof(Move));

    if (*moves == NULL){
        printf("Memory allocation error!\n");
        fclose(file);
        return 0;
    }

    int i;
    int j;
    char typeName[50];
    char categoryName[50];

    for (i = 0; i < *moveCount; i++){
        fscanf(file, "%49s %49s %49s %f",
               (*moves)[i].name,
               typeName,
               categoryName,
               &(*moves)[i].power);

        for (j = 0; j < 18; j++){
            if (strcmp(typeName, types[j].name) == 0){
                (*moves)[i].type = types[j];
                break;
            }
        }

        if (strcmp(categoryName, "Physical") == 0){
            (*moves)[i].category = PHYSICAL;
            (*moves)[i].range = 2;
        }
        else if (strcmp(categoryName, "Special") == 0){
            (*moves)[i].category = SPECIAL;
            (*moves)[i].range = 4;
        }
    }

    fclose(file);
    return 1;
}

int initializePokemons(Pokemon **pokemons, int *pokemonCount, Type types[]){
    FILE *file = fopen("pokemon.txt", "r");

    if (file == NULL){
        printf("Error opening pokemon.txt\n");
        return 0;
    }
    *pokemonCount = 0;

    char line[200];

    while (fgets(line, sizeof(line), file) != NULL){
        (*pokemonCount)++;
    }

    rewind(file);

    *pokemons = malloc(*pokemonCount * sizeof(Pokemon));

    if (*pokemons == NULL){
        printf("Memory allocation error!\n");
        fclose(file);
        return 0;
    }
        int i;
        int j;

    char type1Name[50];
    char type2Name[50];

        for (i = 0; i < *pokemonCount; i++){
        fscanf(file, "%49s %49s %49s %d %d %d %d %d %d",
            (*pokemons)[i].name,
            type1Name,
            type2Name,
            &(*pokemons)[i].maxHP,
            &(*pokemons)[i].attack,
            &(*pokemons)[i].defense,
            &(*pokemons)[i].spAtk,
            &(*pokemons)[i].spDef,
            &(*pokemons)[i].speed);

            if (strcmp(type2Name, "-") == 0){
                strcpy(type2Name, "None");
            }

                    for (j = 0; j < 18; j++){
            if (strcmp(type1Name, types[j].name) == 0){
                (*pokemons)[i].types[0] = types[j];
            }

            if (strcmp(type2Name, types[j].name) == 0){
                (*pokemons)[i].types[1] = types[j];
            }
        }

        if (strcmp(type2Name, "None") == 0){
            strcpy((*pokemons)[i].types[1].name, "None");
    }

        (*pokemons)[i].currentHP = (*pokemons)[i].maxHP;
    }
        fclose(file);
        return 1;
}