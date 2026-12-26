#include<iostream>
using namespace std;

const int V=7;
const int INF=9999;

int graph[V][V]={0};

void addEdge(int u,int v,int w){
    graph[u][v]=w;
    graph[v][u]=w;
}

int minDistance(int dist[],bool done[]){
    int min=INF;
    int index=-1;

    for(int i=0;i<V;i++){
        if(!done[i]&&dist[i]<min){
            min=dist[i];
            index=i;
        }
    }

    return index;
}

void dijkstra(int src){
    int dist[V];
    bool done[V];
    int parent[V];

    for(int i=0;i<V;i++){
        dist[i]=INF;
        done[i]=false;
        parent[i]=-1;
    }

    dist[src]=0;

    for(int count=0;count<V;count++){
        int u=minDistance(dist,done);

        if(u==-1){
            break;
        }

        done[u]=true;

        for(int v=0;v<V;v++){
            if(!done[v]&&graph[u][v]!=0&&dist[u]+graph[u][v]<dist[v]){
                dist[v]=dist[u]+graph[u][v];
                parent[v]=u;
            }
        }
    }

    cout<<"City  Distance"<<endl;

    int maxDist=-1;
    int farthest=-1;

    for(int i=0;i<V;i++){
        cout<<i<<"     ";

        if(dist[i]==INF){
            cout<<"Not reachable"<<endl;
        }
        else{
            cout<<dist[i]<<endl;

            if(dist[i]>maxDist){
                maxDist=dist[i];
                farthest=i;
            }
        }
    }

    cout<<endl;

    for(int i=0;i<V;i++){
        if(i==src){
            continue;
        }

        if(dist[i]==INF){
            cout<<"No route to city "<<i<<endl;
            continue;
        }

        int path[V];
        int size=0;
        int current=i;

        while(current!=-1){
            path[size++]=current;
            current=parent[current];
        }

        cout<<"Route to city "<<i<<": ";

        for(int j=size-1;j>=0;j--){
            cout<<path[j];

            if(j>0){
                cout<<" -> ";
            }
        }

        cout<<endl;
    }

    cout<<"Farthest destination: "<<farthest<<endl;
    cout<<"Maximum travelling distance: "<<maxDist<<endl;
}

int main(){
    addEdge(0,1,4);
    addEdge(0,2,2);
    addEdge(1,2,1);
    addEdge(1,3,5);
    addEdge(2,3,8);
    addEdge(2,4,10);
    addEdge(3,4,2);
    addEdge(3,5,6);
    addEdge(4,5,3);

    int src;
    cout<<"Enter starting city: ";
    cin>>src;

    if(src>=0&&src<V){
        dijkstra(src);
    }
    else{
        cout<<"Invalid source city"<<endl;
    }

    return 0;
}