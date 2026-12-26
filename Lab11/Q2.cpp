#include<iostream>
using namespace std;

const int V=6;

struct Node{
    int user;
    Node* next;
};

Node* head[V]={NULL};

void addFriend(int u,int v){
    Node* n=new Node;
    n->user=v;
    n->next=head[u];
    head[u]=n;

    Node* m = new Node;
    m->user=u;
    m->next=head[v];
    head[v]=m;
}

void remove(int u,int v){
    Node* temp=head[u];
    Node* prev=NULL;

    while(temp!=NULL){
        if(temp->user==v){
            if(prev==NULL){
                head[u]=temp->next;
            }
            else{
                prev->next=temp->next;
            }
            delete temp;
            return;
        }
        prev=temp;
        temp=temp->next;
    }
}

void removeFriend(int u,int v){
    remove(u,v);
    remove(v,u);
}

void displayFriends(int u){
    cout<<"Friends of user "<<u<<": ";

    Node* temp=head[u];

    while(temp!=NULL){
        cout<<temp->user<<" ";
        temp=temp->next;
    }

    cout<<endl;
}

void displayAll(){
    for(int i=0;i<V;i++){
        displayFriends(i);
    }
}

void largestNetwork(){
    int maxCount=-1;
    int user=0;

    for(int i=0;i<V;i++){
        int count=0;
        Node* temp=head[i];

        while(temp!=NULL){
            count++;
            temp=temp->next;
        }

        if(count>maxCount){
            maxCount=count;
            user=i;
        }
    }

    cout<<"User with largest friend network: "<<user<<endl;
    cout<<"Number of friends: "<<maxCount<<endl;
}

int main(){
    int choice,u,v;

    addFriend(0,1);
    addFriend(0,2);
    addFriend(1,3);
    addFriend(2,3);
    addFriend(2,4);
    addFriend(4,5);
    cout<<endl;
    do{
        
        cout<<"1. Add Friendship"<<endl;
        cout<<"2. Remove Friendship"<<endl;
        cout<<"3. Display Friends of a User"<<endl;
        cout<<"4. Largest Friend Network"<<endl;
        cout<<"5. Display All Users"<<endl;
        cout<<"0. Exit"<<endl;
        cout<<"Enter choice: ";
        cin>>choice;

        if(choice==1){
            cout<<"Enter two users: ";
            cin>>u>>v;

            if(u>=0&&u<V&&v>=0&&v<V&&u!=v){
                addFriend(u,v);
                cout<<"Friendship added"<<endl;
            }
            else{
                cout<<"Invalid users"<<endl;
            }
        }
        else if(choice==2){
            cout<<"Enter two users: ";
            cin>>u>>v;

            if(u>=0&&u<V&&v>=0&&v<V&&u!=v){
                removeFriend(u,v);
                cout<<"Friendship removed if it existed"<<endl;
            }
            else{
                cout<<"Invalid users"<<endl;
            }
        }
        else if(choice==3){
            cout<<"Enter user: ";
            cin>>u;

            if(u>=0&&u<V){
                displayFriends(u);
            }
            else{
                cout<<"Invalid user"<<endl;
            }
        }
        else if(choice==4){
            largestNetwork();
        }
        else if(choice==5){
            displayAll();
        }

    }while(choice!=0);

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