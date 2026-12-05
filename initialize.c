#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"

void initializeTypes(Type types[]){
    FILE *file = fopen("types.txt" , "r");

    if ( file == NULL ){
        printf("Error opening types.txt\n");
        return;
    }
    int i;
    int j;

    for (i = 0; i < 18; i++){
        fscanf(file, "%49s" , types[i].name);
        for (j = 0; j < 18; j++)
{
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
}
void initializeMoves(Move **moves, int *moveCount, Type types[])
{
    FILE *file = fopen("moves.txt", "r");

    if (file == NULL)
{
    printf("Error opening moves.txt\n");
    return;
}
*moveCount = 0;

char line[200];

while (fgets(line, sizeof(line), file) != NULL)
{
    (*moveCount)++;
}

rewind(file);
*moves = malloc(*moveCount * sizeof(Move));

if (*moves == NULL)
{
    printf("Memory allocation error!\n");
    fclose(file);
    return;
}
}