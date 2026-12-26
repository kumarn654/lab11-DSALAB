#include<iostream>
using namespace std;

const int V=6;

struct Node{
    int vertex;
    Node* next;
};

Node* head[V]={NULL};
bool visited[V]={false};

void insert(int u,int v){
    Node* n=new Node;
    n->vertex=v;
    n->next=head[u];
    head[u]=n;
}

void addEdge(int u,int v){
    insert(u,v);
    insert(v,u);
}

void displayList(){
    cout<<"Adjacency List:"<<endl;

    for(int i=0;i<V;i++){
        cout<<i<<" -> ";

        Node* temp=head[i];

        while(temp!=NULL){
            cout<<temp->vertex<<" ";
            temp=temp->next;
        }

        cout<<endl;
    }
}

void BFS(int start){
    int q[V];
    int front=0,rear=0;
    int count=0;

    for(int i=0;i<V;i++){
        visited[i]=false;
    }

    visited[start]=true;
    q[rear++]=start;

    cout<<"BFS Traversal: ";

    while(front<rear){
        int u=q[front++];
        cout<<u<<" ";
        count++;

        Node* temp=head[u];

        while(temp!=NULL){
            int v=temp->vertex;

            if(!visited[v]){
                visited[v]=true;
                q[rear++]=v;
            }

            temp=temp->next;
        }
    }

    cout<<endl;
    cout<<"Total Sections Visited: "<<count<<endl;
}

int main(){
    addEdge(0,1);
    addEdge(0,2);
    addEdge(1,3);
    addEdge(1,4);
    addEdge(2,5);

    displayList();
    BFS(0);

    for(int i=0;i<V;i++){
        Node* temp=head[i];

        while(temp!=NULL){
            Node* del=temp;
            temp=temp->next;
            delete del;
        }
    }

    return 0;
}