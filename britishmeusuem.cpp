#include <iostream>
#include <vector>
#include <set>

using namespace std;

void britishMuseumDFS(int current,int goal,const vector<vector<int>>& adjMatrix,set<int>& visited,vector<int>& path) {
    visited.insert(current);
    path.push_back(current);
    
    if (current==goal){
        for(int node : path){ cout<<node<<" ";
        }
        cout<<endl;
        
    }
    
    int V=adjMatrix.size();
    
    for(int neighbor=0;neighbor<V;neighbor++){
        if(adjMatrix[current][neighbor]==1 && visited.find(neighbor)==visited.end()) {
            britishMuseumDFS(neighbor,goal,adjMatrix,visited,path);
            
        }
    }
    
    path.pop_back();
    visited.erase(current);
    
}



int main(){
    int V;
    cout<<"enter number of vertices: ";
    cin>>V;

    vector<vector<int>> adjmatrix(V,vector<int>(V));
    cout<<"enter the adjacency matrix:";
    for(int i=0;i<V;i++){
        for (int j=0;j<V;j++){
            cin>>adjmatrix[i][j];
        }
    }

    int start,goal;
    cout<<"enter start node: ";
    cin>>start;
    cout<<"enter goal node: ";
    cin>>goal;

    set<int> visited;
    vector<int> path;
 
    cout<<"path:";
    britishMuseumDFS(start,goal,adjmatrix,visited,path);
       

    return 0;
}
