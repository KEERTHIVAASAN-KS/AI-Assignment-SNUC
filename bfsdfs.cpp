#include<iostream>
#include<vector>
#include<stack>
#include<queue>

using namespace std;

vector<int> dfs_bfs(int start,int goal,const vector<vector<int>>& adjMatrix){
    int V=adjMatrix.size();
    vector<bool> visited(V,false);
    vector<int> parent(V,-1);
    stack<int> s;
    s.push(start);
    bool found=false;
    int lastVisited=start;

    while(!s.empty()){
        int current=s.top();
        s.pop();
        if(!visited[current]){
            visited[current]=true;
            lastVisited=current;
            if(current==goal){
                found=true;
                break;
            }
            for(int neighbor=V-1;neighbor>=0;neighbor--){
                if(adjMatrix[current][neighbor]==1&&!visited[neighbor]){
                    parent[neighbor]=current;
                    s.push(neighbor);
                }
            }
        }
    }

    if(!found){
        queue<int> q;
        q.push(lastVisited);
        visited[lastVisited]=true;
        while(!q.empty()){
            int current=q.front();
            q.pop();
            if(current==goal){
                found=true;
                break;
            }
            for(int neighbor=0;neighbor<V;neighbor++){
                if(adjMatrix[current][neighbor]==1&&!visited[neighbor]){
                    visited[neighbor]=true;
                    parent[neighbor]=current;
                    q.push(neighbor);
                }
            }
        }
    }

    vector<int> path;
    for(int at=goal;at!=-1;at=parent[at]){
        path.insert(path.begin(),at);
    }
    return path;
}

int main(){
    int V;
    cout<<"enter number of vertices: ";
    cin>>V;
    vector<vector<int>> adjMatrix(V,vector<int>(V));
    cout<<"enter adjacency matrix:\n";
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
    vector<int> path=dfs_bfs(start,goal,adjMatrix);
    cout<<"DFS+BFS path:";
    for(int node:path){
        cout<<node<<" ";
    }
    cout<<endl;
    return 0;
}
