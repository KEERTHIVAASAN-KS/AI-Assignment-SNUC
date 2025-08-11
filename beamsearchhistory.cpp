#include<iostream>
#include<vector>
#include<algorithm>


using namespace std;

vector<int> beamSearch(const vector<vector<int>>& adjMatrix,const vector<int>& heuristic,int start,int goal,int beamWidth){
    int V=adjMatrix.size();
    vector<bool> visited(V,false);
    vector<int> parent(V,-1);
    vector<int> currentLevel;
    currentLevel.push_back(start);
    visited[start]=true;
    bool found=false;
    while(!currentLevel.empty()&&!found){
        vector<pair<int,int>> candidates;
        for(int node:currentLevel){
            if(node==goal){
                found=true;
                break;
            }
            for(int neighbor=0;neighbor<V;++neighbor){
                if(adjMatrix[node][neighbor]>0&&!visited[neighbor]){
                    candidates.push_back({heuristic[neighbor],neighbor});
                    parent[neighbor]=node;
                }
            }
        }
        sort(candidates.begin(),candidates.end());
        currentLevel.clear();
        for(int i=0;i<beamWidth&&i<(int)candidates.size();++i){
            int nextNode=candidates[i].second;
            visited[nextNode]=true;
            currentLevel.push_back(nextNode);
            if(nextNode==goal){
                found=true;
                break;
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
    int beamWidth=2;
    vector<int> path=beamSearch(adjMatrix,heuristic,start,goal,beamWidth);
    cout<<"beamsearch with history: ";
    for(int node:path){
        cout<<node<<" ";
    }
    cout<<endl;
    return 0;
}
