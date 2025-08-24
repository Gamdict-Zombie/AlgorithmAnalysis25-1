/*
    string 특정 문자 제거 : https://wooono.tistory.com/475
    포인터 queue : https://snowfleur.tistory.com/48
    강의 슬라이드 chapter 24, 25
*/

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <climits>
#include <queue>
#include <iomanip>

using namespace std;

#define INF INT_MAX
#define NIL -1

//Matrix를 만들기 위해 vector를 사용
//가로, 세로의 인덱스 번호가 일치, 하나의 맵핑 데이터에 저장
//Dijkstra PQ를 사용, distance에 의해 결정 => PQ에 넣을 노드는 distance정보와 노드 이름

typedef struct Vertex{
    int name;
    int prev;
    int distance;
} Vertex;

typedef struct {
    vector<vector<int> > weights;
    vector<string> indexToName;
} Citys;

struct Compare {
    bool operator()(const Vertex* lhs, const Vertex* rhs) const {
        return lhs->distance > rhs->distance;
    }
};

bool isNum(const string& str);
Citys getMatrix(const string& filename);
void printCitys(Citys citys);
void Relax(Vertex& from, Vertex& to,const int weight, priority_queue<Vertex*, vector<Vertex*>, Compare> &pq);
vector<Vertex> Dijkstra(Citys& adjMatrix, int start);
void printSPath(Citys& citys);
vector<vector<int> > FloydW(Citys& adjMatrix);

int main(){

    Citys adjMatrix = getMatrix("homework6.data");
    //negative
    #ifdef _NEG
    adjMatrix.weights[0][6] = -106;
    adjMatrix.weights[1][6] = -135;
    adjMatrix.weights[3][7] = -237;
    adjMatrix.weights[4][5] = -99;
    //cycle
    #elif _NEGCY
    adjMatrix.weights[0][6] = -106;
    adjMatrix.weights[1][6] = -135;
    adjMatrix.weights[3][7] = -237;
    adjMatrix.weights[4][5] = -99;
    adjMatrix.weights[0][1] = -4;
    adjMatrix.weights[1][2] = -3;
    adjMatrix.weights[2][0] = -5;
    #endif
    
    cout << "[AdjustMatrix]" << endl;
    printCitys(adjMatrix);
    cout << endl;
    cout << "[Dijkstra Algorithm]" << endl;
    printSPath(adjMatrix);
    cout << endl; 
    cout << "[Floyd-Warshall Algorithm]" << endl;
    Citys floydC;
    floydC.indexToName = adjMatrix.indexToName;
    floydC.weights = FloydW(adjMatrix);
    printCitys(floydC);
}

bool isNum(const string& str){
    if(str.empty()) return false;

    for(char c : str){
        if(!isdigit(c)) return false;
    }

    return true;
}

Citys getMatrix(const string& filename){
    ifstream file(filename);
    if(!file.is_open()){
        cout << "[Error] file open failed." << endl;
        exit(1);
    };

    Citys adjMatrix;

    string line;
    while(getline(file, line)){
        #ifdef _DEBUG
        cout << line << endl;
        #endif
        vector<int> row;
        stringstream ss(line);
        string value;
        while(getline(ss, value, '\t')){
            value.erase(remove(value.begin(), value.end(), '\n'), value.end());
            value.erase(remove(value.begin(), value.end(), '\r'), value.end());
            if(isNum(value)){
                row.push_back(stoi(value));
            } else {
                if(value == "INF"){
                    row.push_back(INF);
                } else {
                    #ifdef _DEBUG
                    cout <<"[" << value << "]" << endl;
                    #endif
                    adjMatrix.indexToName.push_back(value);
                }
            }
        }
        adjMatrix.weights.push_back(row);
    }
    file.close();
    return adjMatrix;
}

void printCitys(Citys citys){
    int width = 0;
    int size = citys.indexToName.size();
    for (int i = 0; i < size; i++) {
        int c = citys.indexToName[i].length();
        if(c > width) width = c;
    }
    width += 1;

    cout << setw(width) << "From\\To";
    for (int i = 0; i < size; i++) {
        cout << setw(width) << citys.indexToName[i];
    }
    cout << "\n";

    for (int i = 0; i < size; i++) {
        cout << setw(width) << citys.indexToName[i];
        for (int j = 0; j < size; j++) {
            if (citys.weights[i][j] == INF)
                cout << setw(width) << "INF";
            else
                cout << setw(width) << citys.weights[i][j];
        }
        cout << "\n";
    }
}

void Relax(Vertex& from, Vertex& to, const int weight, priority_queue<Vertex*, vector<Vertex*>, Compare> &pq){
    if(from.distance == INF) return;
    int from_w = from.distance + weight;
    if(to.distance > from_w){
        to.distance = from_w;
        to.prev = from.name;
        pq.push(&to);
    }
}

vector<Vertex> Dijkstra(Citys& adjMatrix, int start){
    //init
    vector<Vertex> vertexes;
    vector<bool> visited;
    priority_queue<Vertex*, vector<Vertex*>, Compare> pq;
    for(int i = 0; i < adjMatrix.indexToName.size(); i++){
        vertexes.push_back({i, NIL, (i == start) ? 0 : INF});
        visited.push_back(false);
    }
    for(int i = 0; i < adjMatrix.indexToName.size(); i++){
        pq.push(&vertexes[i]);
    }
    #ifdef _DEBUG
    cout << "Queue size : " << pq.size() << endl;
    #endif
    Vertex* u = NULL;
    while(!pq.empty()){
        u = pq.top();
        pq.pop();
        if(visited[u->name]) continue;
        visited[u->name] = true;
        #ifdef _DEBUG
            cout << "Vertex : " << u->name << endl;
            cout << "Distance : " << u->distance << endl;
        #endif
        for(int i = 0; i < adjMatrix.weights[u->name].size(); i++){
            int distance = adjMatrix.weights[u->name][i];
            if(distance != INF){
                Relax(vertexes[u->name], vertexes[i], distance, pq);
            }
        }
    }
    #ifdef _DEBUG
        for(int i = 0; i < vertexes.size(); i++){
            cout << vertexes[i].distance << "\t";
        }
        cout << endl;
    #endif
    return vertexes;
}


void printSPath(Citys& citys) {
    int width = 0;
    int size = citys.indexToName.size();
    for (int i = 0; i < size; i++) {
        int c = citys.indexToName[i].length();
        if(c > width) width = c;
    }
    width += 1;

    cout << setw(width) << "From\\To";
    for (int i = 0; i < size; i++) {
        cout << setw(width) << citys.indexToName[i];
    }
    cout << "\n";

    for (int i = 0; i < size; i++) {
        cout << setw(width) << citys.indexToName[i];
        vector<Vertex> stf = Dijkstra(citys, i);
        for (int j = 0; j < size; j++) {
            if (stf[j].distance == INF)
                cout << setw(width) << "INF";
            else
                cout << setw(width) << stf[j].distance;
        }
        cout << "\n";
    }
}

vector<vector<int> > FloydW(Citys& adjMatrix){
    vector<vector<int> > D = adjMatrix.weights;
    int size = adjMatrix.indexToName.size();
    for(int k = 0; k < size; k++){
        for(int i = 0; i < size; i++){
            for(int j = 0; j < size; j++){
                if(D[i][k] != INF && D[k][j] != INF){
                    int distance = D[i][k] + D[k][j];
                    if(D[i][j] > distance){
                        D[i][j] = distance;
                    }
                }
            }
        }
    }
    return D;
}