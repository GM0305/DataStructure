#include<iostream>
#include<algorithm>
#include<vector>
using namespace std;

struct Item{
    int id,value,weight;
    double ratio;
};

bool campare(Item a,Item b){
    return a.ratio>b.ratio;
}

int main(){
    int n;
    cout<<"Enter no of items:";
    cin>>n;

    int capacity;
    cout<<"\nEnter capacity:";
    cin>>capacity;

    vector <Item> items(n);
    cout<<"\nEnter values:";
    for(int i=0;i<n;i++){
        items[i].id = i+1;
        cin>>items[i].value;
    }

    cout<<"\nEnter weight:";
    for(int i=0;i<n;i++){
        cin>>items[i].weight;
    }

    for(int i=0;i<n;i++){
        items[i].ratio=(double)items[i].value/items[i].weight;
    }

    sort(items.begin(),items.end(),campare);

    double maxProfit=0.0;
    int remaining =capacity;

    cout<<"\nItem contributing profit:";
    for(int i=0;i<n;i++){

        if(remaining ==0)break;

        if(items[i].weight<=remaining){

            remaining-=items[i].weight;
            maxProfit+=items[i].value;
            cout<<"Item"<<items[i].id<<" taken: "<<items[i].value<<endl;

        }else{
            double fraction = (double)remaining/items[i].weight;
            double profit = items[i].value*fraction;
            maxProfit+=profit;
            cout<<"Item"<<items[i].id<<" taken partially("<<fraction*100<<"%)value "<<profit<<"."<<endl;
            remaining=0;
        }

    }
    
    cout<<"\nMaxProfit :"<<maxProfit<<endl;

    return 0;
}



