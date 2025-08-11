#include<iostream>
#include<vector>
#include<queue>
#include<climits>

using namespace std;

struct Node{
    int vertex;
    int cost;
    int estimate;
    vector<int> path;
    bool operator>(const Node& other)const{
        return(cost+estimate)>(other.cost+other.estimate);
    }
};


void branchboundheuristic(const vector<vector<int>>& adjMatrix,const vector<int>& heuristic,int start,int goal){
    int V=adjMatrix.size();
    priority_queue<Node,vector<Node>,greater<Node>> pq;

    pq.push({start,0,heuristic[start],{start}});

    while(!pq.empty()){
        Node current=pq.top();
        pq.pop();

        if(current.vertex==goal){
            cout<<"Path: ";
            for(int i=0;i<current.path.size();i++){
                cout<<current.path[i]<<" ";
            }
                cout<<"\nTotal Cost: "<<current.cost<<endl;
            return;
        }

        for(int neighbor=0;neighbor<V;neighbor++){
            if(adjMatrix[current.vertex][neighbor]>0){
                int newCost=current.cost+adjMatrix[current.vertex][neighbor];
                vector<int> newPath=current.path;
                newPath.push_back(neighbor);
                pq.push({neighbor,newCost,heuristic[neighbor],newPath});
            }
        }
    }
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

    branchboundheuristic(adjMatrix,heuristic,start,goal);
    
    return 0;

}
