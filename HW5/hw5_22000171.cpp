/*
참고자료
lecture slide chapter 22
[Blog] c++ vector로 graph 구현 : https://breakcoding.tistory.com/129
*/
#include <iostream>
#include <vector>
#include <queue>
#include <map>
using namespace std;


enum Color{
    WHITE,
    GRAY,
    BLACK
};

typedef struct Graph{
    vector<char> vertexList;             //vertex의 종류를 한번에 볼 수 있는 리스트
    unordered_map<char, int> nameToIndex;   //이름과 리스트의 맵핑 정보
    vector<vector<int> > edges;          //edge정보 리스트
}Graph;

//DFS를 위한 정보 구조체, 그래프의 unordered_map index와 같이 사용
typedef struct DFSinfo{
    vector<int> colors;
    vector<int> start_time;
    vector<int> finish_times;
    map<int, char, greater<int> > dag;
    
    DFSinfo(int size) : 
        colors(size, WHITE),
        start_time(size, 0),
        finish_times(size, 0) {}
}DFSinfo;

void addVertex(Graph &graph, char name);
void addEdge(Graph &graph, char from, char to);
bool compare(const char a, const char b);
void DFS_sort(Graph &graph);
void DFS_visit(Graph &graph ,DFSinfo &dfs, int index);
DFSinfo DFS(Graph &graph);
void print_graph(const Graph &graph);
void DFS_display(DFSinfo &dfsinfo, Graph &graph);

int global_time = 0;

int main(){
    Graph graph;
    
    addVertex(graph, 'A');
    addVertex(graph, 'C');
    addVertex(graph, 'B');
    addVertex(graph, 'E');
    addVertex(graph, 'F');
    addVertex(graph, 'D');
    addVertex(graph, 'G');
    addEdge(graph, 'A', 'D');
    addEdge(graph, 'A', 'C');
    addEdge(graph, 'A', 'B');
    addEdge(graph, 'F', 'A');
    addEdge(graph, 'F', 'C');
    addEdge(graph, 'D', 'B');
    addEdge(graph, 'D', 'C');
    addEdge(graph, 'G', 'D');
    addEdge(graph, 'G', 'E');
    addEdge(graph, 'E', 'C');
    
    // addVertex(graph, 'A');
    // addVertex(graph, 'C');
    // addVertex(graph, 'B');
    // addVertex(graph, 'E');
    // addVertex(graph, 'F');
    // addVertex(graph, 'D');
    // addVertex(graph, 'G');
    // addVertex(graph, 'H');
    // addVertex(graph, 'I');
    // addVertex(graph, 'J');
    // addEdge(graph, 'A', 'H');
    // addEdge(graph, 'B', 'A');
    // addEdge(graph, 'B', 'D');
    // addEdge(graph, 'B', 'F');
    // addEdge(graph, 'C', 'D');
    // addEdge(graph, 'C', 'F');
    // addEdge(graph, 'D', 'A');
    // addEdge(graph, 'D', 'G');
    // addEdge(graph, 'D', 'H');
    // addEdge(graph, 'D', 'I');
    // addEdge(graph, 'E', 'I');

    print_graph(graph);
    DFSinfo dfs = DFS(graph);
    DFS_display(dfs, graph);
    return 0;
}

void addVertex(Graph &graph, char name){
    name = toupper(name);
    if(!isalpha(name)){
        cout << "Invalid vertex name" << endl;
        return;
    }
    if(graph.nameToIndex.count(name)){
        cout << "The vertex already exists." << endl;
        return;
    }
    int index = graph.vertexList.size();
    if(index >= 10){
        cout << "The graph is full." << endl;
        return;
    }
    graph.vertexList.push_back(name);
    graph.nameToIndex[name] = index;
    graph.edges.push_back(vector<int>());
    cout << "Vertex '" << name << "' added at " << index << endl;
}

void addEdge(Graph &graph, char from, char to){
    from = toupper(from);
    to = toupper(to);
    if(!graph.nameToIndex.count(from)){
        cout << "Error: Vertex '" << from << "' does not exist." << endl;
        return;
    }
    if(!graph.nameToIndex.count(to)){
        cout << "Error: Vertex '" << to << "' does not exist." << endl;
        return;
    }
    int from_index = graph.nameToIndex[from];
    int to_index = graph.nameToIndex[to];
    for (int v : graph.edges[from_index]) {
        if (v == to_index) return;
    }
    graph.edges[from_index].push_back(to_index);
    cout << "Edge from '" << from << "' to '" << to << "' has been added." << endl;
}

bool compare(const char a, const char b) {
    return a < b;
}


void DFS_sort(Graph &graph){
    vector<char>old_name = graph.vertexList;
    unordered_map<char, int> old_copy = graph.nameToIndex;
    sort(graph.vertexList.begin(), graph.vertexList.end(), compare);

    vector<vector<int> >newEdges;
    graph.nameToIndex.clear();
    int size = graph.vertexList.size();
    for(int i = 0; i < size; i++){
        char n = graph.vertexList[i];
        graph.nameToIndex[n] = i;
    }

    for(int i = 0; i < size; i++){
        char n = graph.vertexList[i];
        int old_i = old_copy[n];
        for(int j = 0; j < graph.edges[old_i].size(); j++){
            int oldt_index = graph.edges[old_i][j];
            char target = old_name[oldt_index];
            graph.edges[old_i][j] = graph.nameToIndex[target];
        }
        sort(graph.edges[old_i].begin(), graph.edges[old_i].end());
        newEdges.push_back(graph.edges[old_i]);
    }
    graph.edges = newEdges;
}

void DFS_visit(Graph &graph ,DFSinfo &dfs, int index){
    dfs.colors[index] = GRAY;
    global_time++;
    dfs.start_time[index] = global_time;
    for(int i = 0; i < graph.edges[index].size(); i++){
        int j = graph.edges[index][i];
        if(dfs.colors[j] == WHITE){
            DFS_visit(graph, dfs, j);
        }
    }
    dfs.colors[index] = BLACK;
    global_time++;
    dfs.finish_times[index] = global_time;
    dfs.dag[dfs.finish_times[index]] = graph.vertexList[index];
}

DFSinfo DFS(Graph &graph){
    DFS_sort(graph);
    int size = graph.vertexList.size();
    DFSinfo dfs(size);
    for(int i = 0; i < size; i++){
        if(dfs.colors[i] == WHITE){
            DFS_visit(graph, dfs, i);
        }
    }
    return dfs;
}

void print_graph(const Graph &graph){
    int size = graph.vertexList.size();
    cout << "Graph - Adj list" << endl;
    for(int i = 0; i < size; i++){
        cout << graph.vertexList[i] << " -> ";
        int edge_size = graph.edges[i].size();
        for(int j = 0; j < edge_size; j++){
            if(j != 0){
                cout << ", ";
            }
            cout << graph.vertexList[graph.edges[i][j]];
        }
        cout << "\n";
    }
}

void DFS_display(DFSinfo &dfsinfo, Graph &graph){
    int size = graph.vertexList.size();
    for(int i = 0; i < size; i++){
        cout << "Vertex : " << graph.vertexList[i] << "\t| start : " << dfsinfo.start_time[i] 
        << "\t| finish : " << dfsinfo.finish_times[i] << endl;

    }
    int index = 0;
    for(auto v : dfsinfo.dag){
        if(index != 0){
            cout << " -> ";
        }
        cout << v.second;
        index++;
    }
    cout << "\n";
}