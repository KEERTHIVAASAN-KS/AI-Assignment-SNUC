#include<iostream>
#include<vector>
#include<queue>
#include<climits>

using namespace std;

void branchBoundOracle(const vector<vector<int>>& adjMatrix,int start,int goal){
    int V=adjMatrix.size();
    vector<int> cost(V,INT_MAX);
    vector<int> parent(V,-1);
    vector<bool> visited(V,false);
    queue<int> q;

    cost[start]=0;
    q.push(start);
    visited[start]=true;

    while(!q.empty()){
        int node=q.front();
        q.pop();

        for(int neighbor=0;neighbor<V;neighbor++){
            if(adjMatrix[node][neighbor]>0){
                int newCost=cost[node]+adjMatrix[node][neighbor];
                if(newCost<cost[neighbor]){
                    cost[neighbor]=newCost;
                    parent[neighbor]=node;
                    q.push(neighbor);
                }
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

    cout<<"Branch & Bound path: ";
    for(int i=0;i<path.size();i++){
        cout<<path[i]<<" ";
    }
    cout<<"\ntotal cost: "<<cost[goal]<<endl;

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

    branchBoundOracle(adjMatrix,start,goal);

    return 0;
}
