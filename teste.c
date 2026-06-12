#include <time.h>
#include <stdlib.h>
#include <stdio.h>

const int ALIEN_RADIUS = 30;
int main(){
    srand(time(NULL));
    printf("%d\n", 10 + (rand() % ALIEN_RADIUS));
}