//김영섭 교수님 DS강의 자료 및 pset10
#include <iostream>
#include "ctype.h"
using namespace std;

//학생 데이터를 저장할 구조체
typedef struct{
    int score;
    string name;
    string className;
}S_data;

struct Heap{
    S_data *sd;
    int capacity;                               //Heap의 크기 저장
    int N;                                      //현재 저장된 요소
    bool(*comp)(Heap *, int, int);              //Max or Min을 선택할 수 있는 함수 포인터
    Heap(int capa = 2){
        capacity = capa;
        sd = new S_data[capa+1];                //PQ는 1부터 시작
        N = 0;
        comp = nullptr;
    };
    ~Heap() {};
};
using heap = Heap *;

int maxCap = 30;

//Heap에 필요한 기본 코드

bool maxHeap(heap p, int i, int j){
    return p->sd[i].score > p->sd[j].score;
}

bool minHeap(heap p, int i, int j){
    return p->sd[i].score < p->sd[j].score;
}

void setType(heap p, bool maxType){
    p->comp = maxType ? minHeap : maxHeap;
}

bool empty(heap p){
    return p == NULL || p->N == 0 ? true : false;
}

bool full(heap p){
    return (p->N == p->capacity-1) ? true : false;
}

void swap(heap p, int i, int j){
    swap(p->sd[i], p->sd[j]);
}
//부모노드와 자식 노드를 비교하며 Max heap, Min heap에 맞게 교체, root까지 진행
//요소를 추가할 때 사용
void swim(heap p, int k){
    while (k > 1 && p->comp(p, k/2, k)){
        swap(p, k/2, k);
        k = k/2;
    }
}
//요소를 삭제할 때 사용
//자식요소 두개를 비교후 Max haep, Min heap에 맞게 교체
void sink(heap p, int k){
    while (2*k <= p->N)
    {
        int j = k * 2;
        if(j < p->N && !p->comp(p, j, j+1))
            j++;
        if(!p->comp(p, k, j))
            break;
        swap(p, k, j);
        k = j;
    }
    
}

int size(heap p){
    return empty(p) ? 0 : p->N;
}

int capacity(heap p){
    return p->capacity;
}

//마지막에 요소 추가후 swim을 통해 PQ에 맞게 정렬
int INSERT(heap p, S_data k){
    if(full(p)) return -1; 
    p->sd[++p->N] = k;                  //1부터 시작해야 하기 때문에 N을 먼저 올린 후 저장
    swim(p, p->N);
    return 0;
}

//root와 마지막을 교체 후 크기(N)을 줄여 연결을 끊고 sink
void EXTRACT_MAX(heap p){
    if(empty(p)) return;
    swap(p, 1, p->N--);
    sink(p, 1);
    return;
}

S_data MAXIMUM(heap p){
    return p->sd[1];
}

int INCREASE_KEY(heap p, int i, int new_score){
    if(new_score <= p->sd[i].score){
        return -1;
    }
    p->sd[i].score = new_score;
    swim(p, p->N);
    return 0;
}

void display_menu(){
    cout << "********** MENU **********" << endl;
    cout << "I : Insert a new element into the queue." << endl;
    cout << "D : Delete the element with the largest key from the queue." << endl;
    cout << "R : Retrieve the element with the largest key." << endl;
    cout << "N : Increase the key of an element in the queue." << endl;
    cout << "P : Print all elements in the queue." << endl;
    cout << "Q : Quit.\n" << endl;
}

bool isNumber(string string_number){
    try{
        stoi(string_number);
        return true;
    } catch (invalid_argument& e){
        return false;
    } catch (out_of_range& e){
        return false;
    }
}

string getStudentName(){
    string name;
    do{
        cout << "Enter the name of the student: ";
        getline(cin, name);
        if(name.length() != 0){
            break;
        }
        cout << "Please enter the name." << endl;
    }while(true);
    return name;
}

int getScore(string enterStr){
    string input_score;
    int score;
    do{
        cout << enterStr;
        getline(cin, input_score);
        if(isNumber(input_score)){
            score = stoi(input_score);
            if(score >= 0 && score <= 100) break;
        }
        cout << "Invalid score. Please enter a valid integer between 0 and 100." << endl;
    }while(true);
    return score;
}

string getClassName(){
    string className;
    do{
        cout << "Enter the class name: ";
        getline(cin, className);
        if(className.length() != 0){
            break;
        }
        cout << "Please enter the class name." << endl;
    }while(true);
    return className;
}

void printS_data(S_data st){
    cout << "[" << st.name << ", " << st.score << ", " << st.className << "]";
}

int main(){
    char inputMenu = '\0';
    heap heap_st = new Heap(maxCap);
    setType(heap_st, true);
    do{
        display_menu();
        cout << "Choose menu: ";
        cin >> inputMenu;
        cin.ignore();
        inputMenu = toupper(inputMenu);
        switch (inputMenu)
        {
        case 'I': 
            {
                S_data new_student;
                new_student.name = getStudentName();
                new_student.score = getScore("Enter the score of the element: ");
                new_student.className = getClassName();
                if(INSERT(heap_st, new_student) == 0){
                    cout << "New element ";
                    printS_data(new_student);
                    cout << " has been inserted." << endl;
                }
                else
                    cout << "PQ is full" << endl;
                cout << "\n" << endl;
            break;
            }
        case 'D':
            {
                if(empty(heap_st)){
                    cout << "Cannot delete from an empty queue.\n\n" << endl;
                }
                else{
                    S_data delete_student = MAXIMUM(heap_st);
                    EXTRACT_MAX(heap_st);
                    cout << "Deleted element: ";
                    printS_data(delete_student);
                    cout << "\n\n" << endl;
                }
                break;
            }
        case 'R':
        {
            if(empty(heap_st)){
                cout << "Queue is empty.\n\n" << endl;
            }
            else{
                cout << "Element with the largest key: ";
                printS_data(MAXIMUM(heap_st));
                cout << "\n\n" << endl;
            }
            break;
        }
        case 'N':
        {
            int index;
            do{
                cout << "Enter the index of element: ";
                string input_index;
                getline(cin, input_index);
                if(isNumber(input_index)){
                    index = stoi(input_index);
                    if(index >= 1 && index <= heap_st->N){
                        break;
                    }
                }
                cout << "Invalid index. Please enter a valid integer between 1 and " << heap_st->N << endl;
            }while(true);
            int new_score;
            do{
                new_score = getScore("Enter the new score: ");
                if(INCREASE_KEY(heap_st, index, new_score) == 0){
                    cout << "Key updated.";
                    printS_data(heap_st->sd[index]);
                    cout << " has been repositioned in the queue.\n\n" << endl;
                    break;
                }
                cout << "New score should be larger than current score. Please enter again." << endl;
            }while(true);
            break;
        }
        case 'P':
        {
            cout << "Current queue elements:" << endl;
            for(int i = 1; i <= heap_st->N; i++){
                cout << i << ".\t";
                printS_data(heap_st->sd[i]);
                cout << "\n\n" << endl;
            }
            break;
        }
        case 'Q':
            cout << "Program terminated." << endl;
            exit(0);
            break;
        
        default:
            cout << "Please input the valid menu" << endl;
            break;
        }
    }while(inputMenu != 'q');
}