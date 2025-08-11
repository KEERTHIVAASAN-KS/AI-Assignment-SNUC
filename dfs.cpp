#include<iostream>
#include<vector>
#include<set>

using namespace std;

bool dfs(int current,int goal,const vector<vector<int>>& adjMatrix,set<int>& visited,vector<int>& path){
    visited.insert(current);
    path.push_back(current);
    
    if(current==goal){
        return true;
    }

    int V=adjMatrix.size();
    for(int neighbor=0;neighbor<V;neighbor++){
        if(adjMatrix[current][neighbor]==1&&visited.find(neighbor)==visited.end()){
            if(dfs(neighbor,goal,adjMatrix,visited,path)){
                return true;
            }
        }
    }
    path.pop_back();
    visited.erase(current);
    return false;
    
}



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
    int start,goal;
    cout<<"enter start node: ";
    cin>>start;
    cout<<"enter goal node: ";
    cin>>goal;
    
    set<int> visited;
    vector<int> path;
    dfs(start,goal,adjMatrix,visited,path);
        cout<<"path:";
        for(int node:path){
            cout<<node<<" ";
        }
        cout<<endl;
    
    
    
    return 0;
}
