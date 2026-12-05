#include <stdio.h>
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
