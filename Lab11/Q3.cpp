#include<iostream>
using namespace std;

const int V=8;

int adj[V][V]={0};
bool visited[V]={false};
int dist[V];
int parent[V];

void addEdge(int u,int v){
    adj[u][v]=1;
    adj[v][u]=1;
}

void BFS(int start){
    int q[V];
    int front=0,rear=0;

    for(int i=0;i<V;i++){
        visited[i]=false;
        dist[i]=-1;
        parent[i]=-1;
    }

    visited[start]=true;
    dist[start]=0;
    q[rear++]=start;

    cout<<"BFS Traversal: ";

    while(front<rear){
        int u=q[front++];
        cout<<u<<" ";

        for(int v=0;v<V;v++){
            if(adj[u][v]==1&&!visited[v]){
                visited[v]=true;
                dist[v]=dist[u]+1;
                parent[v]=u;
                q[rear++]=v;
            }
        }
    }

    cout<<endl;
}

void displayDistances(){
    cout<<"location minimum roads"<<endl;

    for(int i=0;i<V;i++){
        cout<<i<<" "<<dist[i]<<endl;
    }
}

void displayRoute(int destination){
    if(dist[destination]==-1){
        cout<<"Location can be reached"<<endl;
        return;
    }

    int path[V];
    int count=0;
    int current=destination;

    while(current!=-1){
        path[count++]=current;
        current=parent[current];
    }

    cout<<"Route: ";

    for(int i=count-1;i>=0;i--){
        cout<<path[i];
        if(i>0){
            cout<<" -> ";
        }
    }

    cout<<endl;
}

int main(){
    addEdge(0,1);
    addEdge(0,2);
    addEdge(1,3);
    addEdge(1,4);
    addEdge(2,5);
    addEdge(3,6);
    addEdge(4,6);
    addEdge(5,7);
    addEdge(6,7);

    BFS(0);
    displayDistances();

    int destination;
    cout<<"Enter destination location: ";
    cin>>destination;

    if(destination>=0&&destination<V){
        displayRoute(destination);
    }
    else{
        cout<<"Invalid destination"<<endl;
    }

    return 0;
}