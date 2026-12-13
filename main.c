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

void applyDamage(Pokemon *attacker, Pokemon *defender, Move move, RoundLog *log){
    float damage;

    damage = calculateDamage(*attacker, *defender, move);

    defender->currentHP -= (int)damage;

    if (defender->currentHP <= 0){
    defender->currentHP = 0;
    printf("%s fainted!\n", defender->name);
    }

    printf("%s used %s!\n", attacker->name, move.name);
    printf("%s took %.2f damage!\n", defender->name, damage);
    
    char damageLog[200];
    snprintf(damageLog, sizeof(damageLog),
         "%s dealt %.2f damage to %s. ",
         attacker->name, damage, defender->name);

    strncat(log->summary, damageLog,
        sizeof(log->summary) - strlen(log->summary) - 1);

    if (defender->currentHP <= 0){
    char faintLog[100];

    snprintf(faintLog, sizeof(faintLog),
             "%s fainted. ", defender->name);

    strncat(log->summary, faintLog,
        sizeof(log->summary) - strlen(log->summary) - 1);
}

    printf("%s HP: %d/%d\n",
           defender->name,
           defender->currentHP,
           defender->maxHP);
}

int calculateDistance(Position pos1, Position pos2){
    int distance;

    distance = abs(pos1.x - pos2.x) + abs(pos1.y - pos2.y);

    return distance;
}

void printBoard(Player player1, Player player2){
    char board[10][10];
    int i, j;

    for (i = 0; i < 10; i++){
        for (j = 0; j < 10; j++){
            board[i][j] = '.';
        }
    }

    
    board[player1.position.y][player1.position.x] = '1';
    board[player2.position.y][player2.position.x] = '2';

    printf("   ");
        for (i = 0; i < 10; i++){
    printf("%d ", i);
        }
    printf("\n");

    for (i = 0; i < 10; i++){
        printf("%d  ", i);

        for (j = 0; j < 10; j++){
            printf("%c ", board[i][j]);
        }

        printf("\n");
    }
    
    printf("\n%s's Pokemon: %s\n",
           player1.name,
           player1.Pokemons[player1.currentIndex].name);

    printf("HP: %d/%d\n",
           player1.Pokemons[player1.currentIndex].currentHP,
           player1.Pokemons[player1.currentIndex].maxHP);

    printf("Position: (%d, %d)\n",
           player1.position.x,
           player1.position.y);


    printf("\n%s's Pokemon: %s\n",
           player2.name,
           player2.Pokemons[player2.currentIndex].name);

    printf("HP: %d/%d\n",
           player2.Pokemons[player2.currentIndex].currentHP,
           player2.Pokemons[player2.currentIndex].maxHP);

    printf("Position: (%d, %d)\n",
           player2.position.x,
           player2.position.y);

           printf("\nDistance between players: %d\n", calculateDistance(player1.position, player2.position));
}
int initialize(Player *player1, Player *player2,
        Move **moves, int *moveCount,
        Pokemon **pokemons, int *pokemonCount, 
        Type types[]){
           
            if (!initializeTypes(types)){
                return 0;
            }
            if (!initializeMoves(moves, moveCount, types)){
                return 0;
            }
            if (!initializePokemons(pokemons, pokemonCount, types)){
                free(*moves);
                *moves = NULL;
                return 0;
            }
              
            strcpy(player1->name, "Player 1");
            strcpy(player2->name, "Player 2");

                player1->currentIndex = 0;
                player2->currentIndex = 0;

                player1->position.x = 0;
                player1->position.y = 4;

                player2->position.x = 9;
                player2->position.y = 4;

                int i;
                for (i = 0; i < 6; i++){
                    int randomIndex1;
                    int randomIndex2;

                    do{
                            randomIndex1 = rand() % (*pokemonCount);
        }
        while (isPokemonInTeam(*player1, (*pokemons)[randomIndex1], i));

        do{
            randomIndex2 = rand() % (*pokemonCount);
        }
        while (isPokemonInTeam(*player2, (*pokemons)[randomIndex2], i));

        player1->Pokemons[i] = (*pokemons)[randomIndex1];
        player2->Pokemons[i] = (*pokemons)[randomIndex2];
                }
                    for (i = 0; i < 6; i++){
        int j;
        int randomMoveIndex1;
        int randomMoveIndex2;

        for (j = 0; j < 4; j++){
            do{
                randomMoveIndex1 = rand() % (*moveCount);
            }
            while (isMoveInPokemon(player1->Pokemons[i],
                                   (*moves)[randomMoveIndex1], j));

            do{
                randomMoveIndex2 = rand() % (*moveCount);
            }
            while (isMoveInPokemon(player2->Pokemons[i],
                                   (*moves)[randomMoveIndex2], j));

            player1->Pokemons[i].moves[j] = (*moves)[randomMoveIndex1];
            player2->Pokemons[i].moves[j] = (*moves)[randomMoveIndex2];
        }
    }
    return 1;
}

void game(Player *player1, Player *player2){
    RoundLog *history = NULL;
    RoundLog *temp;
    int roundNumber = 1;
    while(hasPokemonAlive(*player1) && hasPokemonAlive(*player2)){
        temp = realloc(history, roundNumber * sizeof(RoundLog));
        if (temp == NULL){
            printf("Memory allocation error!\n");
            free(history);
            return;
        }
        history = temp;
        playRound(player1, player2, &history[roundNumber - 1], roundNumber);

        roundNumber++;
    }

    int i;
for (i = 0; i < roundNumber - 1; i++){
    printf("\nRound %d: %s\n",
           history[i].roundNumber,
           history[i].summary);
}
    if (hasPokemonAlive(*player1)){
        printf("\n%s wins the battle!\n", player1->name);
    }
    else{
        printf("\n%s wins the battle!\n", player2->name);
    }
    free(history);
}

void playRound(Player *player1, Player *player2, RoundLog *log, int roundNumber){
    int action1;
    int action2;
    int moveChoice1 = 0;
    int targetX1;
    int targetY1;
    int targetX2;
    int targetY2;

    Move move1;
    Move move2;

    printf("\n========== ROUND %d ==========\n\n", roundNumber);
    printBoard(*player1, *player2);

    printf("\n%s, choose your action:\n", player1->name);
    printf("1. Attack\n");
    printf("2. Change Pokemon\n");
    printf("3. Move\n");
    scanf("%d", &action1);
   
    while (action1 < 1 || action1 > 3){
    printf("Invalid choice! Choose 1, 2 or 3: ");
    scanf("%d", &action1);
}
if (action1 == 2){
    int i;
    int choice;

    printf("\nChoose a Pokemon:\n");

    for (i = 0; i < 6; i++){
        if (player1->Pokemons[i].currentHP > 0){
            printf("%d. %s (HP: %d/%d)\n",
                   i + 1,
                   player1->Pokemons[i].name,
                   player1->Pokemons[i].currentHP,
                   player1->Pokemons[i].maxHP);
        }
    }

    printf("Choose a Pokemon (1-6): ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 6 ||
           player1->Pokemons[choice - 1].currentHP <= 0){
        printf("Invalid choice! Choose an available Pokemon: ");
        scanf("%d", &choice);
    }

    player1->currentIndex = choice - 1;

    printf("%s sent out %s!\n",
           player1->name,
           player1->Pokemons[player1->currentIndex].name);
}

if (action1 == 1){
    int i;
    printf("\nChoose a move:\n");

    for (i = 0; i < 4; i++){
        printf("%d. %s (Range: %d)\n", i + 1,
        player1->Pokemons[player1->currentIndex].moves[i].name,
        player1->Pokemons[player1->currentIndex].moves[i].range);  
    }
    int moveChoice;
    
    printf("Choose a move (1-4): ");
    scanf("%d", &moveChoice);

    while (moveChoice < 1 || moveChoice > 4){
        printf("Invalid choice! choose a move (1-4): ");
        scanf("%d", &moveChoice);
    }
    moveChoice1 = moveChoice;
    move1 = player1->Pokemons[player1->currentIndex].moves[moveChoice1 - 1];

}
if (action1 == 3){
  do {
    printf("Enter target X (0-9): ");
    scanf("%d", &targetX1);

    printf("Enter target Y (0-9): ");
    scanf("%d", &targetY1);

    if (targetX1 < 0 || targetX1 > 9 ||
        targetY1 < 0 || targetY1 > 9){
        printf("Invalid position! Coordinates must be between 0 and 9.\n");
    }

} while (targetX1 < 0 || targetX1 > 9 ||
         targetY1 < 0 || targetY1 > 9 ||
         calculateDistance(player1->position,
                           (Position){targetX1, targetY1}) < 1 ||
         calculateDistance(player1->position,
                           (Position){targetX1, targetY1}) > 3 ||
         (targetX1 == player2->position.x &&
          targetY1 == player2->position.y));
}

    printf("\n%s, choose your action:\n", player2->name);
    printf("1. Attack\n");
    printf("2. Change Pokemon\n");
    printf("3. Move\n");
    scanf("%d", &action2);

    while (action2 < 1 || action2 > 3){
    printf("Invalid choice! Choose 1, 2 or 3: ");
    scanf("%d", &action2);
}
if (action2 == 3){
    do {
        printf("Enter target X (0-9): ");
        scanf("%d", &targetX2);

        printf("Enter target Y (0-9): ");
        scanf("%d", &targetY2);

        if (targetX2 < 0 || targetX2 > 9 ||
            targetY2 < 0 || targetY2 > 9){
            printf("Invalid position! Coordinates must be between 0 and 9.\n");
        }

    }  while (targetX2 < 0 || targetX2 > 9 ||
         targetY2 < 0 || targetY2 > 9 ||
         calculateDistance(player2->position,
            (Position){targetX2, targetY2}) < 1 ||
         calculateDistance(player2->position,
        (Position){targetX2, targetY2}) > 3 ||
        (targetX2 == player1->position.x &&
        targetY2 == player1->position.y));
}

if (action2 == 2){
    int i;
    int choice;

    printf("\nChoose a Pokemon:\n");

    for (i = 0; i < 6; i++){
        if (player2->Pokemons[i].currentHP > 0){
            printf("%d. %s (HP: %d/%d)\n",
                   i + 1,
                   player2->Pokemons[i].name,
                   player2->Pokemons[i].currentHP,
                   player2->Pokemons[i].maxHP);
        }
    }

    printf("Choose a Pokemon (1-6): ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 6 ||
           player2->Pokemons[choice - 1].currentHP <= 0){
        printf("Invalid choice! Choose an available Pokemon: ");
        scanf("%d", &choice);
    }

    player2->currentIndex = choice - 1;

    printf("%s sent out %s!\n",
           player2->name,
           player2->Pokemons[player2->currentIndex].name);
}
    if (action2 == 1){
        int i;
        int moveChoice2;

        printf("\nChoose a move:\n");

        for (i = 0; i < 4; i++){
            printf("%d. %s (Range: %d)\n", i + 1,
            player2->Pokemons[player2->currentIndex].moves[i].name,
            player2->Pokemons[player2->currentIndex].moves[i].range);
        }

        printf("Choose a move (1-4): ");
        scanf("%d", &moveChoice2);
        
        while (moveChoice2 < 1 || moveChoice2 > 4){
            printf("Invalid choice! Choose a move (1-4): ");
            scanf("%d", &moveChoice2);
        }

        move2 = player2->Pokemons[player2->currentIndex].moves[moveChoice2 - 1];
    }

    log->roundNumber = roundNumber;

   log->summary[0] = '\0';

    int speed1 = player1->Pokemons[player1->currentIndex].speed;
    int speed2 = player2->Pokemons[player2->currentIndex].speed;


  if (speed1 >= speed2){
   if (action1 == 3){
    if (targetX1 != player2->position.x ||
        targetY1 != player2->position.y){
        player1->position.x = targetX1;
        player1->position.y = targetY1;
    }
    else{
        printf("Player 1 cannot move! Target position is occupied.\n");
    }
}

    if (action2 == 3){
        if (targetX2 != player1->position.x ||
        targetY2 != player1->position.y){
        player2->position.x = targetX2;
        player2->position.y = targetY2;
        }
    else{
        printf("Player 2 cannot move! Target position is occupied.\n");
    }
}
    }
    else{
    if (action2 == 3){
        if (targetX2 != player1->position.x ||
        targetY2 != player1->position.y){
        player2->position.x = targetX2;
        player2->position.y = targetY2;
        }
    else{
        printf("Player 2 cannot move! Target position is occupied.\n");
    }
}

    if (action1 == 3){
        if (targetX1 != player2->position.x ||
        targetY1 != player2->position.y){
        player1->position.x = targetX1;
        player1->position.y = targetY1;
        }
        else{
            printf("Player 1 cannot move! Target position is occupied.\n");
        }
    }
    }

  if (speed1 >= speed2){

    if (action1 == 1){
        int distance = calculateDistance(player1->position, player2->position);

        if (distance <= move1.range){
            applyDamage(&player1->Pokemons[player1->currentIndex],
                        &player2->Pokemons[player2->currentIndex],
                        move1, log);
        }
        else{
            printf("Player 1 is out of range!\n");
        }
    }

    if (action2 == 1 &&
        player1->Pokemons[player1->currentIndex].currentHP > 0){

        int distance = calculateDistance(player2->position, player1->position);

        if (distance <= move2.range){
            applyDamage(&player2->Pokemons[player2->currentIndex],
            &player1->Pokemons[player1->currentIndex],
            move2, log);
        }
        else{
            printf("Player 2 is out of range!\n");
        }
    }
}
else{

    if (action2 == 1){
        int distance = calculateDistance(player2->position, player1->position);

        if (distance <= move2.range){
            applyDamage(&player2->Pokemons[player2->currentIndex],
            &player1->Pokemons[player1->currentIndex],
            move2, log);
        }
        else{
            printf("Player 2 is out of range!\n");
        }
    }


    if (action1 == 1 &&
        player1->Pokemons[player1->currentIndex].currentHP > 0){

        int distance = calculateDistance(player1->position, player2->position);

        if (distance <= move1.range){
            applyDamage(&player1->Pokemons[player1->currentIndex],
                        &player2->Pokemons[player2->currentIndex],
                        move1, log);
        }
        else{
            printf("Player 1 is out of range!\n");
        }
    }
}



    if (player1->Pokemons[player1->currentIndex].currentHP <= 0 &&
        hasPokemonAlive(*player1)){

    int i;
    int choice;

    printf("\nYour Pokemon fainted! Choose a new Pokemon:\n");

    for (i = 0; i < 6; i++){
        if (player1->Pokemons[i].currentHP > 0){
            printf("%d. %s (HP: %d/%d)\n",
                   i + 1,
                   player1->Pokemons[i].name,
                   player1->Pokemons[i].currentHP,
                   player1->Pokemons[i].maxHP);
        }
    }

    printf("Choose a Pokemon (1-6): ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 6 ||
           player1->Pokemons[choice - 1].currentHP <= 0){
        printf("Invalid choice! Choose an available Pokemon: ");
        scanf("%d", &choice);
    }

    player1->currentIndex = choice - 1;

    char switchLog[100];

    snprintf(switchLog, sizeof(switchLog),
         "Player 1 sent out %s. ",
         player1->Pokemons[player1->currentIndex].name);

    strncat(log->summary, switchLog,
        sizeof(log->summary) - strlen(log->summary) - 1);

    printf("Player 1 sent out %s!\n",
           player1->Pokemons[player1->currentIndex].name);
    }

    if (player2->Pokemons[player2->currentIndex].currentHP <= 0 &&
    hasPokemonAlive(*player2)){

    int i;
    int choice;

    printf("\nYour Pokemon fainted! Choose a new Pokemon:\n");

    for (i = 0; i < 6; i++){
        if (player2->Pokemons[i].currentHP > 0){
            printf("%d. %s (HP: %d/%d)\n",
                   i + 1,
                   player2->Pokemons[i].name,
                   player2->Pokemons[i].currentHP,
                   player2->Pokemons[i].maxHP);
        }
    }

    printf("Choose a Pokemon (1-6): ");
    scanf("%d", &choice);

    while (choice < 1 || choice > 6 ||
           player2->Pokemons[choice - 1].currentHP <= 0){
        printf("Invalid choice! Choose an available Pokemon: ");
        scanf("%d", &choice);
    }

    player2->currentIndex = choice - 1;

    char switchLog[100];

    snprintf(switchLog, sizeof(switchLog),
        "Player 2 sent out %s. ",
        player2->Pokemons[player2->currentIndex].name);

    strncat(log->summary, switchLog,
        sizeof(log->summary) - strlen(log->summary) - 1);
    printf("Player 2 sent out %s!\n",
           player2->Pokemons[player2->currentIndex].name);
    }
}

int hasPokemonAlive(Player player){
    int i;
    for (i = 0; i < 6; i++){
        if (player.Pokemons[i].currentHP > 0){
            return 1;
        }
    }
    return 0;
}

void freeMemory(Move *moves, Pokemon *pokemons){
    free(moves);
    free(pokemons);
}

int main(){
    Type types[18];

    Move *moves = NULL;
    int moveCount = 0;

    Pokemon *pokemons = NULL;
    int pokemonCount = 0;

    Player player1;
    Player player2;
  
    srand(time(NULL));

    if (!initialize(&player1, &player2,
        &moves, &moveCount,
        &pokemons, &pokemonCount,
        types)){
    freeMemory(moves, pokemons);
    return 1;
}

           int i;
    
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
  printf("\n---- BATTLE START ----\n");

  game(&player1, &player2);

    printf("Total Moves: %d\n", moveCount);
    printf("Total Pokemons: %d\n", pokemonCount);

   
freeMemory(moves, pokemons);
    
    return 0;

}