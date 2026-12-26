#include<iostream>
using namespace std;

const int V=8;
const int INF=9999;

int graph[V][V]={0};

void addEdge(int u,int v,int w){
    graph[u][v]=w;
    graph[v][u]=w;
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

        for(int v=0;v<V;v++){
            if(!inMST[v]&&(u==-1||key[v]<key[u])){
                u=v;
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

    cout<<"Selected Connections"<<endl;

    for(int i=1;i<V;i++){
        cout<<parent[i]<<" - "<<i<<"  Cost: "<<graph[i][parent[i]]<<endl;
        total+=graph[i][parent[i]];
    }

    cout<<"Total Cost: "<<total<<endl;
}

int main(){
    addEdge(0,1,4);
    addEdge(0,2,3);
    addEdge(1,2,1);
    addEdge(1,3,5);
    addEdge(2,3,6);
    addEdge(2,4,7);
    addEdge(3,4,2);
    addEdge(3,5,8);
    addEdge(4,5,4);
    addEdge(4,6,5);
    addEdge(5,6,3);
    addEdge(5,7,6);
    addEdge(6,7,2);

    cout<<"Original Minimum Cost Network:"<<endl;
    primMST();

    int u,v,w;
    cout<<"\nEnter connection to modify: ";
    cin>>u>>v;

    if(u>=0&&u<V&&v>=0&&v<V&&u!=v&&graph[u][v]!=0){
        cout<<"Enter new cost: ";
        cin>>w;

        if(w>0){
            graph[u][v]=w;
            graph[v][u]=w;

            cout<<"\nUpdated Minimum Cost Network:"<<endl;
            primMST();
        }
        else{
            cout<<"Invalid cost"<<endl;
        }
    }
    else{
        cout<<"Invalid connection"<<endl;
    }

    return 0;
}