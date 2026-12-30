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
    newNode = createNode(iVert);
    if(graph->arr[fVert] == 0) graph->arr[fVert] = newNode;
    else{
        struct Node* temp = graph->arr[fVert];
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

void checkBipartite(struct Graph* graph){
    int bipartite = 1;
    int size = graph->vertexes;
    int arr[size];
    arr[0] = 0;
    for(i = 0; i < size; i++){
        struct Node* temp = graph->arr[i];
        while(temp != NULL){
            if(arr[i] == 0) {
                if(arr[temp->vertex] == 0){
                    bipartite = 0; 
                    break;
                }
                arr[temp->vertex] = 1;
            }
            else if (arr[i] == 1) {
                if(arr[temp->vertex] == 1){
                    bipartite = 0; 
                    break;
                }
                arr[temp->vertex] = 0;
            }
            temp = temp->next;
        }
    }

    if(bipartite) printf("This is a Bipartite Graph\n");
    else printf("This is not a Bipartite Graph\n");
}

int main(){
    struct Graph* graph = createGraph(3);
    edge(graph, 0, 1);
    edge(graph, 0, 2);
    edge(graph, 1, 2);

    printGraph(graph);
    checkBipartite(graph);

    return 0;
}