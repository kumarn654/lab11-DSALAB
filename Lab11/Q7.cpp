#include<iostream>
using namespace std;

const int V=8;
const int E=12;
const int INF=9999;

int graph[V][V]={0};
bool visited[V];

struct Edge{
    int u,v,w;
};

Edge edges[E]={
    {0,1,4},{0,2,3},{1,2,1},{1,3,5},
    {2,3,6},{2,4,7},{3,4,2},{3,5,8},
    {4,5,4},{4,6,5},{5,6,3},{6,7,2}
};

void addEdge(int u,int v,int w){
    graph[u][v]=w;
    graph[v][u]=w;
}

void displayGraph(){
    cout<<"Road Network:"<<endl;

    for(int i=0;i<V;i++){
        cout<<i<<": ";

        for(int j=0;j<V;j++){
            if(graph[i][j]!=0){
                cout<<j<<"("<<graph[i][j]<<") ";
            }
        }

        cout<<endl;
    }
}

void BFS(int start){
    int q[V];
    int front=0,rear=0;

    for(int i=0;i<V;i++){
        visited[i]=false;
    }

    visited[start]=true;
    q[rear++]=start;

    cout<<"BFS: ";

    while(front<rear){
        int u=q[front++];
        cout<<u<<" ";

        for(int v=0;v<V;v++){
            if(graph[u][v]!=0&&!visited[v]){
                visited[v]=true;
                q[rear++]=v;
            }
        }
    }

    cout<<endl;
}

void DFS(int u){
    visited[u]=true;
    cout<<u<<" ";

    for(int v=0;v<V;v++){
        if(graph[u][v]!=0&&!visited[v]){
            DFS(v);
        }
    }
}

bool hasCycle(int u,int parent){
    visited[u]=true;

    for(int v=0;v<V;v++){
        if(graph[u][v]!=0){
            if(!visited[v]){
                if(hasCycle(v,u)){
                    return true;
                }
            }
            else if(v!=parent){
                return true;
            }
        }
    }

    return false;
}

void cycleCheck(){
    for(int i=0;i<V;i++){
        visited[i]=false;
    }

    bool cycle=false;

    for(int i=0;i<V;i++){
        if(!visited[i]){
            if(hasCycle(i,-1)){
                cycle=true;
                break;
            }
        }
    }

    if(cycle){
        cout<<"Road network contains a cycle"<<endl;
    }
    else{
        cout<<"Road network does not contain a cycle"<<endl;
    }
}

void dijkstra(int src,int dest){
    int dist[V];
    int parent[V];
    bool done[V];

    for(int i=0;i<V;i++){
        dist[i]=INF;
        parent[i]=-1;
        done[i]=false;
    }

    dist[src]=0;

    for(int count=0;count<V;count++){
        int u=-1;

        for(int i=0;i<V;i++){
            if(!done[i]&&(u==-1||dist[i]<dist[u])){
                u=i;
            }
        }

        if(u==-1||dist[u]==INF){
            break;
        }

        done[u]=true;

        for(int v=0;v<V;v++){
            if(graph[u][v]!=0&&!done[v]&&dist[u]+graph[u][v]<dist[v]){
                dist[v]=dist[u]+graph[u][v];
                parent[v]=u;
            }
        }
    }

    cout<<"Shortest distances from "<<src<<":"<<endl;

    for(int i=0;i<V;i++){
        cout<<i<<" : ";

        if(dist[i]==INF){
            cout<<"Not reachable"<<endl;
        }
        else{
            cout<<dist[i]<<endl;
        }
    }

    if(dist[dest]==INF){
        cout<<"Destination not reachable"<<endl;
        return;
    }

    int path[V];
    int size=0;
    int current=dest;

    while(current!=-1){
        path[size++]=current;
        current=parent[current];
    }

    cout<<"Shortest Route: ";

    for(int i=size-1;i>=0;i--){
        cout<<path[i];

        if(i>0){
            cout<<" -> ";
        }
    }

    cout<<endl;
    cout<<"Distance: "<<dist[dest]<<endl;
}

void primMST(){
    int key[V];
    int parent[V];
    bool inMST[V];

    for(int i=0;i<V;i++){
        key[i]=INF;
        parent[i]=-1;
        inMST[i]=false;
    }

    key[0]=0;

    for(int count=0;count<V;count++){
        int u=-1;

        for(int i=0;i<V;i++){
            if(!inMST[i]&&(u==-1||key[i]<key[u])){
                u=i;
            }
        }

        if(u==-1||key[u]==INF){
            cout<<"Network is not connected"<<endl;
            return;
        }

        inMST[u]=true;

        for(int v=0;v<V;v++){
            if(graph[u][v]!=0&&!inMST[v]&&graph[u][v]<key[v]){
                key[v]=graph[u][v];
                parent[v]=u;
            }
        }
    }

    int total=0;

    cout<<"Prim Selected Connections:"<<endl;

    for(int i=1;i<V;i++){
        cout<<parent[i]<<" - "<<i<<" : "<<graph[i][parent[i]]<<endl;
        total+=graph[i][parent[i]];
    }

    cout<<"Prim Total Cost: "<<total<<endl;
}

int findSet(int parent[],int x){
    while(parent[x]!=x){
        x=parent[x];
    }

    return x;
}

void sortEdges(){
    for(int i=0;i<E-1;i++){
        for(int j=0;j<E-1-i;j++){
            if(edges[j].w>edges[j+1].w){
                Edge temp=edges[j];
                edges[j]=edges[j+1];
                edges[j+1]=temp;
            }
        }
    }
}

int kruskalMST(){
    sortEdges();

    int parent[V];

    for(int i=0;i<V;i++){
        parent[i]=i;
    }

    int total=0;
    int count=0;

    cout<<"Kruskal Selected Connections:"<<endl;

    for(int i=0;i<E&&count<V-1;i++){
        int a=findSet(parent,edges[i].u);
        int b=findSet(parent,edges[i].v);

        if(a!=b){
            cout<<edges[i].u<<" - "<<edges[i].v<<" : "<<edges[i].w<<endl;
            total+=edges[i].w;
            parent[a]=b;
            count++;
        }
    }

    cout<<"Kruskal Total Cost: "<<total<<endl;

    return total;
}

int main(){
    for(int i=0;i<E;i++){
        addEdge(edges[i].u,edges[i].v,edges[i].w);
    }

    int choice,src,dest;
    cout<<endl;
    do{
        cout<<"1. Display Road Network"<<endl;
        cout<<"2. BFS Traversal"<<endl;
        cout<<"3. DFS Traversal"<<endl;
        cout<<"4. Detect Cycle"<<endl;
        cout<<"5. Shortest Distances"<<endl;
        cout<<"6. Shortest Route"<<endl;
        cout<<"7. Prim MST"<<endl;
        cout<<"8. Kruskal MST"<<endl;
        cout<<"9. Compare MST Costs"<<endl;
        cout<<"10. Display Selected Connections"<<endl;
        cout<<"0. Exit"<<endl;
        cout<<"Enter choice: ";
        cin>>choice;

        if(choice==1){
            displayGraph();
        }
        else if(choice==2){
            BFS(0);
        }
        else if(choice==3){
            for(int i=0;i<V;i++){
                visited[i]=false;
            }

            cout<<"DFS: ";
            DFS(0);
            cout<<endl;
        }
        else if(choice==4){
            cycleCheck();
        }
        else if(choice==5){
            cout<<"Enter source: ";
            cin>>src;

            if(src>=0&&src<V){
                dijkstra(src,src);
            }
            else{
                cout<<"Invalid source"<<endl;
            }
        }
        else if(choice==6){
            cout<<"Enter source and destination: ";
            cin>>src>>dest;

            if(src>=0&&src<V&&dest>=0&&dest<V){
                dijkstra(src,dest);
            }
            else{
                cout<<"Invalid locations"<<endl;
            }
        }
        else if(choice==7){
            primMST();
        }
        else if(choice==8){
            kruskalMST();
        }
        else if(choice==9){
            cout<<"Comparing MST Costs:"<<endl;
            primMST();
            int total=kruskalMST();
            cout<<"Kruskal Cost: "<<total<<endl;
        }
        else if(choice==10){
            primMST();
        }

    }while(choice!=0);

    return 0;
}