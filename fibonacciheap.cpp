#include <iostream>
using namespace std;
#define Max 1000
#define INF 32767
struct FibonacciNode{
    int key;                 //distance from the source vertex
    int vertex;              //vertex number
    FibonacciNode* left;     //for left sibling
    FibonacciNode* right;    //for right sibling
};

//creating and initializing a new Fibonacci Heap node
FibonacciNode* createnode(int key,int vertex){
    FibonacciNode* node=new FibonacciNode();
    node->key=key;
    node->vertex=vertex;
    node->left=node;         //circular doubly linked list
    node->right=node;        //circular doubly linked list
    return node;
}

struct FibonacciHeap{
    FibonacciNode* min;      //pointer to the node with minimum key
    int n;                   //number of nodes in the heap
};

//initializing the Fibonacci Heap
void initialize(FibonacciHeap& heap){
    heap.n=0;
    heap.min=nullptr;
}

//inserting a node into the Fibonacci Heap
void insert(FibonacciHeap& heap,FibonacciNode* a){
    if(heap.min==nullptr){
        heap.min=a;
    }else{
        //inserting node into the root list
        a->right=heap.min->right;
        a->left=heap.min;
        heap.min->right->left=a;
        heap.min->right=a;
        //update minimum pointer if necessary
        if(a->key < heap.min->key){
            heap.min=a;
        }
    }
    heap.n++;
}

//removing and returning the node with the minimum key
FibonacciNode* extractmin(FibonacciHeap& heap){
    FibonacciNode* temp=heap.min;
    if(temp==nullptr){
        return nullptr;
    }
    //if only one node exists
    if(temp->right==temp){
        heap.min=nullptr;
    }else{
        //remove min node form the circular linked list
        temp->left->right=temp->right;
        temp->right->left=temp->left;
        //finding the new minimum node
        heap.min=temp->right;
        FibonacciNode* current=heap.min->right;
        while(current != heap.min){
            if(current->key < heap.min->key){
                heap.min=current;
            }
            current=current->right;
        }
    }
    heap.n--;
    return temp;
}

//decreasing the key value of a given node
void decreasekey(FibonacciHeap& heap,FibonacciNode* a,int newkey){
    if(newkey > a->key){
        return;
    }
    a->key=newkey;
    //update minimum if necessary
    if(a->key < heap.min->key){
        heap.min=a;
    }
}

//graph representation
int adj[Max][Max];           //adjacency list
int weight[Max][Max];        // weights
int deg[Max];                //degree of each vertex

//adding a directed edge to the graph
void addedge(int from,int to,int cost){
    int index=deg[from];
    adj[from][index]=to;
    weight[from][index]=cost;
    deg[from]++;
}

//Dijkstra's algorithm
void dijkstra(int V,int src){
    int dist[Max];
    FibonacciNode* nodes[Max];
    FibonacciHeap heap;
    initialize(heap);
    //initializing distances and insert all vertices into the heap
    for(int i=0;i<V;i++){
        dist[i]=INF;
        if(i==src) {
            dist[i]=0;
        }
        nodes[i]=createnode(dist[i],i);
        insert(heap,nodes[i]);
    }
    //main Dijkstra loop
    while(heap.n>0){
        FibonacciNode* min=extractmin(heap);
        int u=min->vertex;
        //updating edges of the current vertex
        for(int i=0;i<deg[u];i++){
            int v=adj[u][i];
            int w=weight[u][i];
            if(dist[u] != INF && dist[u]+w <dist[v]){
                dist[v]=dist[u]+w;
                decreasekey(heap,nodes[v],dist[v]);
            }
        }
    }
    cout << "Shortest distances:\n";
    for(int i=0;i<V;i++){
       cout<<"Vertex "<<i<<" -> "<<dist[i]<<endl;
    }
}

int main(){
    int V=7;
    for(int i=0;i<V;i++){
        deg[i]=0;
    }
    addedge(0,1,3);
    addedge(0,2,6);
    addedge(1,2,2);
    addedge(1,3,5);
    addedge(2,3,1);
    addedge(2,4,4);
    addedge(3,4,2);
    addedge(3,5,7);
    addedge(4,5,3);
    addedge(5,6,1);
    addedge(4,6,5);
    dijkstra(V,0);
    return 0;
}