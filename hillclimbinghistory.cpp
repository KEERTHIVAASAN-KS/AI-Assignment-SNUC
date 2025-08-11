#include<iostream>
#include<vector>
#include<limits>

using namespace std;

int main(){
    int V;
    cout<<"enter number of vertices: ";
    cin>>V;
    vector<vector<int>> adjMatrix(V,vector<int>(V));
    cout<<"enter adjacency matrix:";
    for(int i=0;i<V;i++){
        for(int j=0;j<V;j++){
            cin>>adjMatrix[i][j];
        }
    }
    vector<int> heuristic(V);
    cout<<"enter heuristic values for each vertex:";
    for(int i=0;i<V;i++){
        cin>>heuristic[i];
    }
    int start,goal;
    cout<<"enter start node: ";
    cin>>start;
    cout<<"enter goal node: ";
    cin>>goal;

    vector<bool> visited(V,false);
    vector<int> path;
    int current=start;
    visited[current]=true;
    path.push_back(current);

    while(current!=goal){
        int nextNode=-1;
        int minH=numeric_limits<int>::max();
        for(int neighbor=0;neighbor<V;neighbor++){
            if(adjMatrix[current][neighbor]>0&&!visited[neighbor]){
                if(heuristic[neighbor]<minH){
                    minH=heuristic[neighbor];
                    nextNode=neighbor;
                }
            }
        }
        if(nextNode==-1){
            break;
        }
        visited[nextNode]=true;
        current=nextNode;
        path.push_back(current);
    }

    cout<<"hill climbing with history: ";
    for(int node:path){
        cout<<node<<" ";
    }
    cout<<endl;

    return 0;
}
