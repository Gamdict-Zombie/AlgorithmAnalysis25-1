#include <iostream>
#include <string>
#include <chrono>
using namespace std;
using namespace std::chrono;

int min(int a, int b){
    return (a < b ? a : b);
}

int max(int a, int b){
    return (a > b ? a : b);
}
//k는 공의 갯수
//n는 높이
int recursive(int k, int n) {
    if(k == 1) return n;
    if(n <= 1) return n;
    int min_attempts = n;
    for (int x = 1; x <= n; x++) {
        // case1: 깨졌을 때
        int case1 = recursive(k-1, x-1);
        // case2: 안 깨졌을 때
        int case2 = recursive(k, n-x);
        // worst_case = 1 + max(case1, case2)
        int worst_case = 1 + max(case1, case2);
        // min_attempts = min(min_attempts, worst_case)
        min_attempts = min(min_attempts, worst_case);
    }
    return min_attempts;
}

int DP(int k, int n) {
    // dp[i][j]: i개의 유리공, j미터에서의 최소 시도 수
    int dp[k+1][n+1];
    // 기저 조건 채우기
    for(int hight = 1; hight <= n; hight++){
        dp[1][hight] = hight;
    }
    for(int ball = 1; ball <= k; ball++){
        dp[ball][0] = 0;
        dp[ball][1] = 1;
    }
    for (int i = 2; i <= k; i++) {
        for (int j = 2; j <= n; j++) {
            dp[i][j] = n;
            for (int x = 1; x <= j; x++) {
                // case1: 깨졌을 때 b = dp[...][...]
                int b = dp[i-1][x-1];
                // case2: 안 깨졌을 때 s = dp[...][...]
                int s = dp[i][j-x];
                int worst = 1 + max(b, s);
                dp[i][j] = min(dp[i][j], worst);
            }
        }
    }
    return dp[k][n];
}

bool isNum(const string &input){
    try{
        size_t pos;
        stoi(input, &pos);
        return pos == input.length();
    }
    catch(exception &e){
        return false;
    }
}

int getNumber(const string &prompt){
    string input = "";
    do{
        cout << prompt << endl;
        cout << "> ";
        cin >> input;
        if(isNum(input)){
            int num = stoi(input);
            if(num > 0) return num;
        }
        cout << "Invalid input. Please enter a positive whole number" << endl;
    }while(1);
}

int main(){
    int ball = getNumber("Please enter the number of balls: ");
    int height = getNumber("Please enter the building Height: ");

    auto start_recursive = high_resolution_clock::now();
    int res_recursive = recursive(ball, height);
    auto end_recursive = high_resolution_clock::now();
    auto duration_recursive = duration_cast<microseconds>(end_recursive - start_recursive);

    auto start_dp = high_resolution_clock::now();
    int res_dp = DP(ball, height);
    auto end_dp = high_resolution_clock::now();
    auto duration_dp = duration_cast<microseconds>(end_dp - start_dp);

    cout << "\n===== Recursion Approch =====" << endl;
    cout << "Minimum Drops Required\t: " << res_recursive << endl;
    cout << "Execution Time \t: " << duration_recursive.count() << "μs" << endl;

    cout << "\n===== Dynamic Programming Approch =====" << endl;
    cout << "Minimum Drops Required\t: " << res_dp << endl;
    cout << "Execution Time \t: " << duration_dp.count() << "μs" << endl;

    return 0;
}