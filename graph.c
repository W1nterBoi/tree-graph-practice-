#include <stdio.h>
#include <stdlib.h>

int i, j;

void printGraph(char vertexes[6], int adjMat[6][6]){
    for(i = 0; i < 6; i++){
        printf("\n%c: ", vertexes[i]);
        for(j = 0; j < 6; j++){
            if(adjMat[i][j]) printf("%c ", vertexes[j]);
        }
    }
}

int main(){
    char vertexes[6] = {'A', 'B', 'C', 'D', 'E', 'F'};
    int adjMat[6][6] = {{0, 0, 0, 1, 1, 0},
                        {0, 0, 0, 1, 0, 1},
                        {0, 0, 0, 0, 1, 1},
                        {1, 1, 0, 0, 0, 0},
                        {1, 0, 1, 0, 0, 0},
                        {0, 1, 1, 0, 0, 0}
                        };
    printGraph(vertexes, adjMat);
}