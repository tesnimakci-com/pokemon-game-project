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

/*-----position-----*/

typedef struct{
    char name[50];
    Type types[2];
} Position;

/*-----pokemon-----*/

typedef struct{
    char name[50];
    Type types[2];

    int maxHP;
    int currentHP;
    int attack;
    int defense;
    int spAtk;
    int spDef;
    int speed;

    Move moves[4];
} Pokemon;

/*-----Player-----*/

typedef struct{
    char name[50];
    Pokemon Pokemons[6];
    int currentIndex;
    Position position;
} Player;

/*-----RoundLog-----*/

typedef struct{
    int roundNumber;
    char summary[200];
} RoundLog;

#endif
