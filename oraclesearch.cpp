#include<iostream>
#include<vector>

using namespace std;

void oracleSearch(const vector<vector<int>>& adjMatrix,int start,int goal){
    int V=adjMatrix.size();
    vector<bool> visited(V,false);
    vector<int> parent(V,-1);
    vector<int> stack;
    stack.push_back(start);
    visited[start]=true;


    while(!stack.empty()){
        int node=stack.back();
        stack.pop_back();
        if(node==goal){ 
            break;
        }
        for(int neighbor=0;neighbor<V;neighbor++){
            if(adjMatrix[node][neighbor]>0&&!visited[neighbor]){
                visited[neighbor]=true;
                parent[neighbor]=node;
                stack.push_back(neighbor);
            }
        }
    }

   
    vector<int> path;
    for(int at=goal;at!=-1;at=parent[at]){
        path.insert(path.begin(),at);
    }

    vector<int> oracle(V,-1);
    for(int i=0;i<(int)path.size()-1;i++){
        oracle[path[i]]=path[i+1];
    }

   
    cout<<"oracle search path: ";
    int current=start;
    cout<<current<<" ";
    while(current!=goal){
        current=oracle[current];
        cout<<current<<" ";
    }
    cout<<endl;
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
    oracleSearch(adjMatrix,start,goal);
    return 0;
}
