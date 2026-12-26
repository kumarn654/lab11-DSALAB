#include<iostream>
using namespace std;

const int V=5;
int adj[V][V]={0};

void addEdge(int u,int v){
    adj[u][v]=1;
    adj[v][u]=1;
}

void displayMatrix(){
    cout<<"Adjacency Matrix:"<<endl;

    for(int i=0;i<V;i++){
        for(int j=0;j<V;j++){
            cout<<adj[i][j]<<" ";
        }
        cout<<endl;
    }
}

void checkConnection(int u,int v){
    if(adj[u][v]==1){
        cout<<"Classrooms are directly connected"<<endl;
    }
    else{
        cout<<"Classrooms are not directly connected"<<endl;
    }
}

void displayConnections(){
    int maxCount=-1;
    int classroom=0;

    cout<<"Direct Connections:"<<endl;

    for(int i=0;i<V;i++){
        int count=0;

        for(int j=0;j<V;j++){
            if(adj[i][j]==1){
                count++;
            }
        }

        cout<<"Classroom "<<i<<": "<<count<<endl;

        if(count>maxCount){
            maxCount=count;
            classroom=i;
        }
    }

    cout<<"Highest Connections Classroom: "<<classroom<<endl;
    cout<<"Number of Connections: "<<maxCount<<endl;
}

int main(){
    addEdge(0,1);
    addEdge(0,2);
    addEdge(1,3);
    addEdge(2,4);

    displayMatrix();
    displayConnections();

    int u,v;

    cout<<"Enter two classrooms to check: ";
    cin>>u>>v;

    if(u>=0&&u<V&&v>=0&&v<V){
        checkConnection(u,v);
    }
    else{
        cout<<"Invalid classroom numbers"<<endl;
    }

    return 0;
}