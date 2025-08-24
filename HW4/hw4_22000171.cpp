/*
chapter 6 : 14p 참조
랜덤 변수 범위 지정 : https://bf-quail.tistory.com/4
sort()사용방법 : https://developer-cat.tistory.com/14
PQ사용방법 : https://kbj96.tistory.com/15
C++ 동적할당 : https://jeckl.tistory.com/entry/C-23강-메모리-동적할당-new-delete
Branch & Bound 참고 : https://velog.io/@mazorika/알고리즘Branch-and-Bound
*/
#include <iostream>
#include <string>
#include <chrono>
#include <queue>
#include <functional>
#include <iomanip>
using namespace std;
using namespace std::chrono;

template<typename T>
struct dataset {
    std::chrono::microseconds* pct;
    T* mbv;

    dataset(int n) {
        pct = new std::chrono::microseconds[n];
        mbv = new T[n];
        for (int i = 0; i < n; i++) {
            pct[i] = std::chrono::microseconds(0);
            mbv[i] = T(0);
        }
    }

    ~dataset() {
        delete[] pct;
        delete[] mbv;
    }
};
template <typename T>
using DS = dataset<T>;

typedef struct itemInfo{
    int benefit;
    int weight;
} iIf;

typedef struct Node{
    int level;
    int value;
    int weight;
    double bound;
    bool operator<(const Node& node) const {
        return this->bound < node.bound;
    }
} Node;

iIf* get_randitems(int num_items);
bool compare(const iIf& a, const iIf& b);

int BF(iIf* items, int items_index, int capacity);
double greed(iIf* items, int num_items, int capacity);
int DP(iIf* items, int num_items,int capacity);
int BaB(iIf* items, int num_items, int capacity);
double bound(iIf* items, int itm_index, int num_items, int remain, int knapsack_value);


void display_BF(int a, int b, int c, const DS<int>& bf);
void display_RT(const DS<double>& gd, const DS<int>& dp, const DS<int>& bAb);

int main(){
    srand(100);//seed 100   
    int num_items = 1; 
    int capacity = 0;
    DS<int> BF_result(3);
    DS<double> greed_result(4);
    DS<int> DP_result(4);
    DS<int> BaB_result(4);
    iIf* items = get_randitems(10000);
    for(int i = 0; i < 3; i++){
        num_items += 10;
        capacity = 25 * num_items;
        iIf* copyed = new iIf[num_items];

        cout << "DF is running... : "<< num_items << endl;
        copy(items, items+num_items, copyed);
        auto start = high_resolution_clock::now();
        BF_result.mbv[i] = BF(copyed, num_items, capacity);
        auto end = high_resolution_clock::now();
        BF_result.pct[i] = duration_cast<microseconds>(end - start); 
        delete[] copyed;
    }
    num_items = 1;
    for(int i = 0; i < 4; i++){
        num_items *= 10;
        capacity = 25 * num_items;
        iIf* copyed = new iIf[num_items];

        cout << "Greed is running... : "<< num_items << endl;
        copy(items, items+num_items, copyed);
        auto start = high_resolution_clock::now();
        greed_result.mbv[i] = greed(copyed, num_items, capacity);
        auto end = high_resolution_clock::now();
        greed_result.pct[i] = duration_cast<microseconds>(end - start);

        cout << "DP is running... : "<< num_items << endl;
        copy(items, items+num_items, copyed);
        start = high_resolution_clock::now();
        DP_result.mbv[i] = DP(copyed, num_items, capacity);
        end = high_resolution_clock::now();
        DP_result.pct[i] = duration_cast<microseconds>(end - start);
        start = high_resolution_clock::now();

        cout << "BaB is running... : "<< num_items << endl;
        copy(items, items+num_items, copyed);
        start = high_resolution_clock::now();
        BaB_result.mbv[i] = BaB(copyed, num_items, capacity);
        end = high_resolution_clock::now();
        BaB_result.pct[i] = duration_cast<microseconds>(end - start);

        delete[] copyed;
    }
    display_BF(11,21,31, BF_result);
    display_RT(greed_result, DP_result, BaB_result);
    free(items);
    return 0;
}
int BF(iIf* items, int items_index, int capacity) {
    if (items_index < 0) return 0;

    // 아이템 미포함
    int right = BF(items, items_index - 1, capacity);

    // 현재 아이템 포함
    int left = 0;
    if (items[items_index].weight <= capacity) {
        left = items[items_index].benefit +
               BF(items, items_index - 1, capacity - items[items_index].weight);
    }

    return (left > right) ? left : right;
}

iIf* get_randitems(int num_items){
    iIf* items = (iIf*)malloc(sizeof(iIf) * num_items);
    if(items == nullptr){
        cout << "[Error] malloc failed : items pointer array" << endl;
        exit(1);
    }
    for(int i = 0; i < num_items; i++){
        items[i].benefit = rand() % 500 + 1; //range 0 ~ 500
        items[i].weight = rand() % 100 + 1; //range 0 ~ 100
    }
    return items;
}
bool compare(const iIf& a, const iIf& b) {
    return (double)a.benefit / a.weight > (double)b.benefit / b.weight;
}

double greed(iIf* items, int num_items, int capacity){
    if(items == nullptr){
        cout << "[Error] Greed failed: items is nullptr" << endl;
        exit(1);
    }
    bool (*fp)(const iIf&, const iIf&) = compare;
    sort(items, items + num_items, fp);
    int knapsack_weight = capacity;
    double value = 0;
    for(int i = 0; i < num_items; i++){
        //item의 크기가 knapsack안에 들어갈 때
        if(items[i].weight <= knapsack_weight){
            value += items[i].benefit;
            knapsack_weight -= items[i].weight;
        } else { //item이 knapsack안에 안들어갈 때
            value += ((double)items[i].benefit / (double)items[i].weight) * (double)knapsack_weight;
            knapsack_weight = 0;
            break;
        }
    }
    return value;
}

int DP(iIf* items, int num_items,int capacity){
    if(items == nullptr){
        cout << "[Error] DP failed: items is nullptr" << endl;
        exit(1);
    }
    int** B = (int**)malloc(sizeof(int*) * (num_items+1));
    if(B == nullptr){
        cout << "[Error] malloc failed: B pointer array" << endl;
        exit(1);
    }
    for(int i = 0; i < num_items + 1; i++){
        B[i] = (int*)malloc(sizeof(int) * (capacity+1));
        if(B[i] == nullptr){
            cerr << "[Error] malloc failed: B[" << i << "] row" << endl;
            exit(1);
        }
    }
    for(int i = 0; i <= capacity; i++){
        B[0][i] = 0;
    }
    for(int i = 1; i <= num_items; i++){
        B[i][0] = 0;
        for(int w = 1; w <= capacity; w++){
            int item_w = items[i-1].weight;
            int item_b = items[i-1].benefit;
            if(item_w <= w){
                if(item_b + B[i-1][w - item_w] > B[i-1][w]){
                    B[i][w] = item_b + B[i-1][w - item_w];
                }else{
                    B[i][w] = B[i-1][w];
                }
            }else{
                B[i][w] = B[i-1][w];
            }
        }
    }
    int result = B[num_items][capacity];
    for(int i = 0; i < num_items+1; i++){
        free(B[i]);
    }
    free(B);
    return result;
}

int BaB(iIf* items, int num_items, int capacity){
    if(items == nullptr){
        cout << "[Error] BaB failed: items is nullptr" << endl;
        exit(1);
    }
    bool (*fp)(const iIf&, const iIf&) = compare;
    sort(items, items + num_items, fp);
    //바운드가 높은 순으로 branch -> priority queue
    int maxvalue = 0;
    Node root;
    root.level = 0;
    root.value = 0;
    root.weight = 0;
    root.bound = bound(items, 0, num_items, capacity, root.value);
    priority_queue<Node> pq;
    pq.push(root);
    //현재 들어있는 가치와 나머지 노드의 바운드를 비교했을 때 현재 가치가 더 크면 종료
    while(!pq.empty()){
        //바운드가 가장 높은 것 가져옴
        Node now = pq.top();
        pq.pop();
        //cout << "\r현재노드 : "<<now.level << flush; //debug용
        if(now.bound <= maxvalue) continue;

        if(now.value > maxvalue){
            maxvalue = now.value;
        }

        if(now.level >= num_items) continue;

        //왼쪽 : 물건을 포함했을 때
        Node left;
        left.level = now.level + 1;
        left.value = items[now.level].benefit + now.value;
        left.weight = items[now.level].weight + now.weight;
        if(left.weight <= capacity){
            int remain = capacity-left.weight;
            left.bound = now.bound;
            if(left.bound > maxvalue)
                pq.push(left);
        }
        //오른쩍 : 미포함
        Node right;
        right.level = now.level + 1;
        right.value = now.value;
        right.weight = now.weight;
        int remain = capacity-now.weight;
        right.bound = bound(items, right.level, num_items, remain, right.value);
        if(right.bound > maxvalue){
            pq.push(right);
        };
    }
    cout << "\n";
    return maxvalue;
}

double bound(iIf* items, int itm_index, int num_items, int remain, int knapsack_value){
    //바운드 계산은 노드가 만들어질 때
    //용량보다 물건의 무게가 클때 앞으로 더 넣을 공간 없음
    if (remain <= 0 || itm_index >= num_items)
        return (double)knapsack_value;
    //용량보다 작을때
    double value = (double)knapsack_value;
    int weight = remain;
    for(int i = itm_index; i < num_items; i++){
        //item의 크기가 knapsack안에 들어갈 때
        if(items[i].weight <= weight){
            value += items[i].benefit;
            weight -= items[i].weight;
        } else { //item이 knapsack안에 안들어갈 때
            value += ((double)items[i].benefit / (double)items[i].weight) * (double)weight;
            weight = 0;
            break;
        }
    }
    return value;
}

void display_BF(int a, int b, int c, const DS<int>& bf){
    cout << "1.Brute force" << endl;
    cout << "+-----------------+-----------------------------------------------------------------------------+" << endl;
    cout << "| Number of Items |           Processing time in milliseconds / Maximum benefit value           |" << endl;
    cout << "+-----------------+-----------------------------------------------------------------------------+" << endl;
    cout << "|       "<<a<<"\t  |                          "<<setw(10)<<bf.pct[0].count()<<" / "<<setw(10)<<bf.mbv[0]<<"\t\t                |" << endl;
    cout << "|       "<<b<<"\t  |                          "<<setw(10)<<bf.pct[1].count()<<" / "<<setw(10)<<bf.mbv[1]<<"\t\t                |" << endl;
    cout << "|       "<<c<<"\t  |                          "<<setw(10)<<bf.pct[2].count()<<" / "<<setw(10)<<bf.mbv[2]<<"\t\t                |" << endl;
    cout << "+-----------------+-----------------------------------------------------------------------------+\n" << endl;
    return;
}

void display_RT(const DS<double>& gd,const DS<int>& dp,const DS<int>& bAb){
    cout << "2.Greedy / D.P. / B.& B." << endl;
    cout << "+-----------------+-----------------------------------------------------------------------------+" << endl;
    cout << "| Number of Items |            Processing time in milliseconds / Maximum benefit value          |" << endl;
    cout << "+-----------------+-------------------------+-------------------------+-------------------------+" << endl;
    cout << "|                 |         Greedy          |          D.P.           |          B.& B.         |" << endl;
    cout << "+-----------------+-------------------------+-------------------------+-------------------------+" << endl;
    cout << fixed << setprecision(2);
    cout << "|        10       | "<<setw(10)<<gd.pct[0].count()<<" / "<<setw(10)<<gd.mbv[0]<<" | "<<setw(10)<<dp.pct[0].count()<<" / "<<setw(10)<<dp.mbv[0]<<" | "<<setw(10)<<bAb.pct[0].count()<<" / "<<setw(10)<<bAb.mbv[0]<<" |" << endl;
    cout << "|       100       | "<<setw(10)<<gd.pct[1].count()<<" / "<<setw(10)<<gd.mbv[1]<<" | "<<setw(10)<<dp.pct[1].count()<<" / "<<setw(10)<<dp.mbv[1]<<" | "<<setw(10)<<bAb.pct[1].count()<<" / "<<setw(10)<<bAb.mbv[1]<<" |" << endl;
    cout << "|      1000       | "<<setw(10)<<gd.pct[2].count()<<" / "<<setw(10)<<gd.mbv[2]<<" | "<<setw(10)<<dp.pct[2].count()<<" / "<<setw(10)<<dp.mbv[2]<<" | "<<setw(10)<<bAb.pct[2].count()<<" / "<<setw(10)<<bAb.mbv[2]<<" |" << endl;
    cout << "|     10000       | "<<setw(10)<<gd.pct[3].count()<<" / "<<setw(10)<<gd.mbv[3]<<" | "<<setw(10)<<dp.pct[3].count()<<" / "<<setw(10)<<dp.mbv[3]<<" | "<<setw(10)<<bAb.pct[3].count()<<" / "<<setw(10)<<bAb.mbv[3]<<" |" << endl;
    cout << "+-----------------+-------------------------+-------------------------+-------------------------+" << endl;
    return;
}