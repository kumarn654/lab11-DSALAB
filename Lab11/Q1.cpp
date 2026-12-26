#include<iostream>
using namespace std;

const int V=6;
int adj[V][V]={0};

void addEdge(int u,int v){
    adj[u][v]=1;
    adj[v][u]=1;
}

void removeEdge(int u,int v){
    adj[u][v]=0;
    adj[v][u]=0;
}

void display(){
    cout<<"Adjacency Matrix:"<<endl;
    for(int i=0;i<V;i++){
        for(int j=0;j<V;j++){
            cout<<adj[i][j]<<" ";
        }
        cout<<endl;
    }
}

void highestConnections(){
    int maxCount=-1;
    int department=0;

    for(int i=0;i<V;i++){
        int count=0;
        for(int j=0;j<V;j++){
            if(adj[i][j]==1){
                count++;
            }
        }
        if(count>maxCount){
            maxCount=count;
            department=i;
        }
    }

    cout<<"Department with highest connections: "<<department<<endl;
    cout<<"Number of connections: "<<maxCount<<endl;
}

void totalConnections(){
    int count=0;

    for(int i=0;i<V;i++){
        for(int j=i+1;j<V;j++){
            if(adj[i][j]==1){
                count++;
            }
        }
    }

    cout<<"Total connections: "<<count<<endl;
}

int main(){
    int choice,u,v;

    addEdge(0,1);
    addEdge(0,2);
    addEdge(1,3);
    addEdge(2,4);
    addEdge(3,5);

    do{
        cout<<endl;
        cout<<"1. Add Connection"<<endl;
        cout<<"2. Remove Connection"<<endl;
        cout<<"3. Display Network"<<endl;
        cout<<"4. Highest Connections"<<endl;
        cout<<"5. Total Connections"<<endl;
        cout<<"0. Exit"<<endl;
        cout<<"Enter choice: ";
        cin>>choice;

        if(choice==1){
            cout<<"Enter two departments: ";
            cin>>u>>v;
            if(u>=0&&u<V&&v>=0&&v<V&&u!=v){
                addEdge(u,v);
                cout<<"Connection added"<<endl;
            }
            else{
                cout<<"Invalid departments"<<endl;
            }
        }
        else if(choice==2){
            cout<<"Enter two departments: ";
            cin>>u>>v;
            if(u>=0&&u<V&&v>=0&&v<V&&u!=v){
                removeEdge(u,v);
                cout<<"Connection removed"<<endl;
            }
            else{
                cout<<"Invalid departments"<<endl;
            }
        }
        else if(choice==3){
            display();
        }
        else if(choice==4){
            highestConnections();
        }
        else if(choice==5){
            totalConnections();
        }

    }while(choice!=0);

    return 0;
}