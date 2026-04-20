#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_set>
#include <vector>
#include <memory>
using namespace std;
class blockchain{

private:
typedef struct node{
    const string name;
    const string role;
    string  ID;
    node* next;
    node* same ;
    const node* prev;

    node(string n,string r,string i,const node* p):name(n), role(r),ID(i),next(nullptr),prev(p),same(nullptr) {}
} block;

typedef struct root{
    const string name = "root";
    const node* next ;
    const string owner = "system";
    root(block* n) :next(n) {}
}head;
    
head* origin = nullptr;
unordered_set<string> owners = {"mehta","yadav"};

void functionality(string id){
    int task;
    cout<<"what you intend to do 1. mine , 2.ownership, <enter numbers only>"<<endl;
    cin>>task;

    switch(task){
        case 1:
            mine(id);
            break;
        case 2:
            ownership(id);
            break;
        default:
        cout<<"no purpose identified"<<endl;
            break;
    }

}

// we will stop here today with a note ki isme ham ek specific of pointer add krke ek spine chain rkhenge usme 
// owners ke specific chain alag se sprout out hogi like root ek data structure hoga jo as head kaam krega 
// aisa smjh lo ki saare blocks series me connect h but similar blocks ko rope se bandh diya h fast lookup me help hoga 


void mine (string id){
    string name_node;
    string user_role;
    cout<<"enter name of block you want"<<endl;
    cin>>name_node;
    cout<<"enter your role"<<endl;
    cin>>user_role;
    
    
    if(origin == nullptr){
    
    block* bloc = new block(name_node,user_role,id,nullptr);//for head hygiene 
    origin = new head(bloc);
    }

    else{
        const block* temp = origin->next;
        while(temp->next != nullptr) {
            temp = temp->next;
        }

        block* bloc =  new block(name_node,user_role,id,temp);
        const_cast<block*>(temp)->next = bloc;

        if(temp->ID == id){
            const_cast<block*>(temp)->same = bloc;;
            }
        else{
            while(temp->ID != id){
                if (temp->prev == nullptr) {
                    cout<<"novel block"<<endl;
                    break;
                }
                temp = temp->prev;
            }
            const_cast<block*>(temp)->same = bloc;
        }
        }
    }

void ownership(string id){
    const block* temp = origin->next;
    while(temp->ID != id ){
        if(temp->next == nullptr){
            cout<<"no blocks mined by you yet"<<endl;
            return;
        }
        temp = temp->next;
    }
    int i = 0;
    while(temp != nullptr){
        cout<<temp->name<<endl;
        cout<<temp->role<<endl;
        cout<<temp->ID<<endl;
        cout<<i++<<endl;
        cout<<"-----------------"<<endl;
        temp = temp->same;
    }

}



public :
void checker(int pass,string id){
    if(pass == 1234){
    try{
        if(owners.count(id)>0){
            cout << "access granted" << endl;
            functionality(id);
        }
        else{
            throw 1;  
        }
    }
    catch(...){
        cout<<"unwanted access denied"<<endl;
    }
    }
    else{cout<<"unwanted access denied"<<endl;}
}
};

int main(){
    blockchain chain;
    int password;
    string user_id;
    cout<<"enter your id"<<endl;
    cin>>user_id;
    cout<<"enter your password"<<endl;
    cin>>password;
    chain.checker(password,user_id);
    return 0;
}