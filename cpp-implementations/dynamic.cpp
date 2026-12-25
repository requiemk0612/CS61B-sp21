#include <bits/stdc++.h>
using namespace std;

//maybe sth wrong
int naive_recur(vector<int> price, size_t n_max) {

    if (n_max < 2) {
        cout << " " << "\n";
        return price[n_max];
    }

    else {
        vector<int> partition;
        for(int i = 0; i < n_max; ++i) {
            partition.push_back(price[i] + naive_recur(price, n_max - i));
        }
        cout << " " << "\n";
        return *max_element(partition.begin(), partition.end());
    }
}

int top_down(vector<int> price, size_t n_max, vector<int>& memo) {
    if (n_max < 2 && !memo[n_max]) {
        cout << " " << "\n";
        memo[n_max] = price[n_max];
    } else if (!memo[n_max]) {
        vector<int> partition;
        for(int i = 0; i < n_max; ++i) {
            partition.push_back(price[i] + top_down(price, n_max - i, memo));
        }
        cout << " " << "\n";
        memo[n_max] = *max_element(partition.begin(), partition.end());
    }

    return memo[n_max];
}

// no recursive cost
int bottom_up(vector<int> price, size_t n_max) {
    vector<int> memo(price.size(), 0);
    vector<int> idx(price.size(), 0);
    memo[0] = 0;
    for (int i = 1; i < n_max; ++i) {
        vector<int> same_n;
        for (int j = 0; j < i; ++j) {
            same_n.push_back(price[j] + memo.at(i-j));
        }
        const auto max_iter = max_element(same_n.begin(), same_n.end());
        memo[i] = *max_iter;
        idx[i] = max_iter - same_n.begin();
    }
}

int main() {
    
    vector<int> price {0, 1, 5, 8, 9, 10, 17, 17, 20, 24, 30};
    vector<int> memo(price.size(), 0);
    cout << top_down(price, 3, memo) << "\n";

    cout << naive_recur(price, 3) << "\n";

}