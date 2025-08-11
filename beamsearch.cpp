#include<iostream>
#include<vector>
#include<queue>
#include<algorithm>

using namespace std;

struct Node{
    int id;
    vector<int> path;
    int heuristic;
    bool operator<(const Node& other)const{
        return heuristic>other.heuristic;
    }
};

void beamSearch(int start,int goal,const vector<vector<int>>&adjMatrix,const vector<int>&heuristic,int beamWidth){
    int V=adjMatrix.size();
    vector<bool> visited(V,false);
    
    priority_queue<Node> frontier;
    
    frontier.push({start,{start},heuristic[start]});
    
    while(!frontier.empty()){
        vector<Node> nextcandidates;
        int frontierSize=min(beamWidth,(int)frontier.size());
        for(int i=0;i<frontierSize;i++){
            Node current=frontier.top();
            frontier.pop();
            if(current.id==goal){
                cout<<"path found:";
                for(int node:current.path)cout<<node<<" ";
                cout<<endl;
                return;
            }
            visited[current.id]=true;
            for(int neighbor=0;neighbor<V;neighbor++){
                if(adjMatrix[current.id][neighbor]>0&&!visited[neighbor]){
                    vector<int> newPath=current.path;
                    newPath.push_back(neighbor);
                    nextcandidates.push_back({neighbor,newPath,heuristic[neighbor]});
                }
            }
        }
        sort(nextcandidates.begin(),nextcandidates.end());
        frontier=priority_queue<Node>();
        for(int i=0;i<min(beamWidth,(int)nextcandidates.size());i++){
            frontier.push(nextcandidates[i]);
        }
    }
    cout<<"no path found.\n";
}
int main(){
    int V;
    cout<<"enter number of vertices:";
    cin>>V;
    vector<vector<int>> adjMatrix(V,vector<int>(V));
    cout<<"enter adjacency matrix:";
    for(int i=0;i<V;i++){
        for(int j=0;j<V;j++){
            cin>>adjMatrix[i][j];

        }
    }
    vector<int> heuristic(V);
    cout<<"enter heuristic values for each node:";
    for(int i=0;i<V;i++){
        cin>>heuristic[i];

    }
    int start,goal;
    int beamWidth=2;
    cout<<"enter start node:";
    cin>>start;
    cout<<"enter goal node:";
    cin>>goal;

    beamSearch(start,goal,adjMatrix,heuristic,beamWidth);
    return 0;
}
