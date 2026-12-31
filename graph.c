#include <stdio.h>
#include <stdlib.h>

int i, j;

struct Node{
    int vertex;
    struct Node* next;
};

struct Graph{
    int vertexes;
    struct Node** arr;
    
};

struct Node* createNode(int vertex){
    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->vertex = vertex;
    newNode->next = NULL;
    return newNode;
}

struct Graph* createGraph(int vertexes){
    struct Graph* newGraph = malloc(sizeof(struct Graph));
    newGraph->vertexes = vertexes;
    newGraph->arr = calloc(vertexes, sizeof(struct Node*));
    return newGraph;
}

void edge(struct Graph* graph, int iVert, int fVert){
    struct Node* newNode = createNode(fVert);
    if(graph->arr[iVert] == 0) graph->arr[iVert] = newNode;
    else{
        struct Node* temp = graph->arr[iVert];
        while(temp->next!=NULL) temp = temp->next;
        temp->next = newNode;
    }
    
}

void printGraph(struct Graph* graph){
    for(i = 0; i < graph->vertexes; i++){
        printf("%d: ", i);
        struct Node* temp = graph->arr[i];
        while(temp != NULL){
            printf("%d  ", temp->vertex);
            temp = temp->next;
        }
        printf("\n");
    }
}

int *checkBipartite(struct Graph* graph){
    int bipartite = 1;
    int size = graph->vertexes;
    int* array = malloc(size * sizeof(int));
    array[0] = 0;
    for(j = 0; j < 2; j++){
        for(i = 0; i < size; i++){
            struct Node* temp = graph->arr[i];
            while(temp != NULL){

                    if(array[i] == 0) {
                    if(array[temp->vertex] == 0){
                        bipartite = 0; 
                        break;
                    }array[temp->vertex] = 1;
                }
                else if (array[i] == 1) {
                    if(array[temp->vertex] == 1){
                        bipartite = 0; 
                        break;
                    }array[temp->vertex] = 0;
                }else if(array[temp->vertex] == 1){
                    if(array[i] == 1){
                        bipartite = 0;
                        break;
                    }array[i] = 0;
                }else if (array[temp->vertex] == 0){
                    if(array[i] == 0){
                        bipartite = 0;
                        break;
                    }array[i] = 1;
                }
                
                temp = temp->next;
            }
        }
    }
    for(i = 0; i < size; i++) printf("%d ", array[i]);
    if(bipartite == 0) printf("BOOO");
    return array;
}

void bipartiteSplitter(struct Graph* graph){
    int *array = checkBipartite(graph);
    int *grpU = malloc(graph->vertexes * sizeof(*grpU));
    int *grpV = malloc(graph->vertexes * sizeof(*grpV));
    int uCount = 0, vCount = 0;
    printf("\n");
    for(i = 0; i < graph->vertexes; i++){
        if(array[i] == 0) grpU[uCount++] = i;
        else if(array[i] == 1) grpV[vCount++] = i;
    }

    for(i = 0; i < graph->vertexes; i++) {
        if(i < uCount && i < vCount){
            printf("%d  %d\n", grpU[i], grpV[i]);
        }else if(i < uCount){
            printf("%d  \n", grpU[i]);
        }else if (i < vCount){
            printf("  %d\n", grpV[i]);
        }
        
    }
}

int main(){
    struct Graph* graph = createGraph(9);
    edge(graph, 0, 1);
    edge(graph, 0, 3);
    edge(graph, 0, 7);
    edge(graph, 2, 5);
    edge(graph, 4, 1);
    edge(graph, 4, 5);
    edge(graph, 6, 3);
    edge(graph, 6, 7);
    edge(graph, 8, 7);

    printGraph(graph);
    //checkBipartite(graph);
    bipartiteSplitter(graph);

    return 0;
}