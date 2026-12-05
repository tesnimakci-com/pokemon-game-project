#include <stdio.h>
#include "funcions.h"

void initializeTypes(Type types[]){
    FILE *file = fopen("types.txt" , "r");

    if ( file == NULL ){
        printf("Error opening types.txt\n");
        return;
    }
    int i;
    int j;

    for (i = 0; i < 18; i++){
        
    }
}
