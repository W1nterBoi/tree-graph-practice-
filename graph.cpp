#include <iostream>
#include <vector>
using namespace std;

struct Node{
    int vertex;
    struct Node* next;
};

class Graph{
    int vertexes;
    Node** arr;

    public:

    Graph(int vertexes) : vertexes(vertexes){
        arr = new Node*[vertexes]{};
    }
    
    void edge(int iVert, int fVert){
        struct Node* newNode = new Node{fVert, nullptr};
        if(arr[iVert] == nullptr) arr[iVert] = newNode;
        else{
            struct Node* temp = arr[iVert];
            while(arr[iVert]->next != nullptr){
                temp = temp->next;
            }temp->next = newNode;
        }
        newNode = new Node{iVert, nullptr};
        if(arr[fVert] == nullptr) arr[fVert] = newNode;
        else{
            struct Node* temp = arr[fVert];
            while(arr[fVert]->next != nullptr){
                temp = temp->next;
            }temp->next = newNode;
        }
    }
    
    void printGraph(){
        for(int i = 0; i < vertexes; i++){
            cout << i << ": ";
            struct Node* temp = arr[i];
            while(temp != nullptr){
                cout << temp->vertex << " ";
                temp = temp->next;
            }
            cout << "\n";
        }
    }
    
};

int main(){
    int n = 3;
    Graph graph(n);
    graph.edge(0, 1);
    graph.edge(0, 2);
    graph.edge(1, 2);
    graph.printGraph();
}
