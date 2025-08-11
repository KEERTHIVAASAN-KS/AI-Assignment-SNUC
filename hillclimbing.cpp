#include<iostream>
#include<vector>
#include<limits>

using namespace std;

bool hillClimbing(int current,int goal,const vector<vector<int>>&adjMatrix,const vector<int>&heuristic,vector<int>&path,vector<bool>&visited){
    path.push_back(current);
    visited[current]=true;
    
    if(current==goal){
        return true;
    }
    int nextNode=-1;
    int minHeuristic=numeric_limits<int>::max();
    
    for(int i=0;i<adjMatrix.size();i++){
        if(adjMatrix[current][i]>0&&!visited[i]){
            if(heuristic[i]<minHeuristic){
                minHeuristic=heuristic[i];
                nextNode=i;
            }
        }
    }
    
    if(nextNode==-1){
        return false;
    }
        return hillClimbing(nextNode,goal,adjMatrix,heuristic,path,visited);
}
int main(){
    int V;
    cout<<"enter number of vertices:";
    cin>>V;
    vector<vector<int>>adjMatrix(V,vector<int>(V));
    cout<<"enter adjacency matrix:";
    for(int i=0;i<V;i++){
        for(int j=0;j<V;j++){
            cin>>adjMatrix[i][j];

        }
    }
    vector<int>heuristic(V);
    cout<<"enter heuristic values for each node:";
    
    for(int i=0;i<V;i++){
        cin>>heuristic[i];
    }
    
        int start,goal;
    
    cout<<"enter start node:";
    cin>>start;
    cout<<"enter goal node:";
    cin>>goal;
    
    vector<int>path;
    vector<bool>visited(V,false);
    
    hillClimbing(start,goal,adjMatrix,heuristic,path,visited);
    
    cout<<"path:";
    for(int node:path){
        cout<<node<<" ";
    }
    
    cout<<endl;

    return 0;
}
