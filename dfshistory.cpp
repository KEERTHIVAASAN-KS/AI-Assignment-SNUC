#include<iostream>
#include<vector>
#include<stack>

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
    int start,goal;
    cout<<"enter start node: ";
    cin>>start;
    cout<<"enter goal node: ";
    cin>>goal;

    vector<bool> visited(V,false);
    vector<int> parent(V,-1);
    stack<int> s;
    s.push(start);
    visited[start]=true;

    while(!s.empty()){
        int current=s.top();
        s.pop();
        if(current==goal){
            break;
        }
        for(int neighbor=V-1;neighbor>=0;neighbor--){
            if(adjMatrix[current][neighbor]==1&&!visited[neighbor]){
                visited[neighbor]=true;
                parent[neighbor]=current;
                s.push(neighbor);
            }
        }
    }

    vector<int> path;
    for(int at=goal;at!=-1;at=parent[at]){
        path.insert(path.begin(),at);
    }

    cout<<"dfs with history: ";
    for(int node:path){
        cout<<node<<" ";
    }
    cout<<endl;

    return 0;
}
