#ifndef GAME_STRUCTS_H
#define GAME_STRUCTS_H

/*-------TypeEffect-------*/

typedef struct{
    char atkName[50];
    char defName[50];
    float multiplier;
} TypeEffect;

/*-------Type-------*/

typedef struct{
    char name[50];
    TypeEffect effects[19];
} Type;

/*-----MoveCategory-----*/

typedef enum{
    PHYSICAL,
    SPECIAL
} MoveCategory;

/*-----Move-----*/
typedef struct{
    char name[50];
    Type type;
    MoveCategory category;
    float power;
    int range;
} Move;

