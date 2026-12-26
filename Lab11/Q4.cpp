#include<iostream>
using namespace std;

const int V=10;

int adj[V][V]={0};
bool visited[V]={false};
int groupSize[V];
int groupCount=0;
int largestSize=0;
int largestGroup=0;

void addEdge(int u,int v){
    adj[u][v]=1;
    adj[v][u]=1;
}

void DFS(int u,int group){
    visited[u]=true;
    cout<<u<<" ";
    groupSize[group]++;

    for(int v=0;v<V;v++){
        if(adj[u][v]==1&&!visited[v]){
            DFS(v,group);
        }
    }
}

void connectedComponents(){
    for(int i=0;i<V;i++){
        visited[i]=false;
        groupSize[i]=0;
    }

    for(int i=0;i<V;i++){
        if(!visited[i]){
            cout<<"Network "<<groupCount+1<<": ";
            DFS(i,groupCount);
            cout<<endl;

            if(groupSize[groupCount]>largestSize){
                largestSize=groupSize[groupCount];
                largestGroup=groupCount+1;
            }

            groupCount++;
        }
    }

    cout<<"Total separate networks: "<<groupCount<<endl;
    cout<<"Largest network: "<<largestGroup<<endl;
    cout<<"Routers in largest network: "<<largestSize<<endl;
}

int main(){
    addEdge(0,1);
    addEdge(1,2);
    addEdge(2,3);
    addEdge(4,5);
    addEdge(5,6);
    addEdge(7,8);

    connectedComponents();

    return 0;
}