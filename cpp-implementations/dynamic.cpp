#include <bits/stdc++.h>
using namespace std;

struct matrix {
    int row;
    int column;
    vector<int> value;

    matrix(int x, int y) : row(x), column(y), value(x * y) {}

    int& get(int x, int y) {
        return value.at((x-1)*column + y-1);
    }
};

// matrix_multiply
matrix matrix_multiply(matrix& A, matrix& B) {
    if (A.column != B.row) {
        cerr << " " << "\n";
        exit(2);
    } else {
        matrix C(A.row, B.column);
        for (int i = 1; i <= A.row; ++i) {
            for (int j = 1; j <= B.column; ++j) {
                int n = 0;
                for (int k = 1; k <= A.column; ++k) {
                    n += A.get(i, k) * B.get(k, j);
                }
                C.get(i, j) = n;
            }
        }
        return C;
    }
}

//maybe sth wrong
int naive_recur(const vector<int>& price, int n_max) {
    if (n_max < 2) {
        // cout << "--" << "\n";
        return price[n_max];
    }

    else {
        vector<int> partition;
        for(int i = 1; i <= n_max; ++i) {
            partition.push_back(price[i] + naive_recur(price, n_max - i));
        }
        // cout << "|" << "\n";
        return *max_element(partition.begin(), partition.end());
    }
}

int top_down(const vector<int>& price, int n_max, vector<int>& memo) {
    if (n_max < 2 && memo[n_max] == -1) {
        // cout << "--" << "\n";
        memo[n_max] = price[n_max];
    } else if (memo[n_max] == -1) {
        vector<int> partition;
        for(int i = 1; i <= n_max; ++i) {
            partition.push_back(price[i] + top_down(price, n_max - i, memo));
        }
        // cout << "|" << "\n";
        memo[n_max] = *max_element(partition.begin(), partition.end());
    }

    return memo[n_max];
}

// no recursive cost
int bottom_up(const vector<int>& price, int n_max) {
    vector<int> memo(price.size(), 0);
    vector<int> idx(price.size(), 0);
    memo[0] = 0;
    for (int i = 1; i <= n_max; ++i) {
        vector<int> same_n;
        for (int j = 1; j <= i; ++j) {
            same_n.push_back(price[j] + memo.at(i-j));
        }
        const auto max_iter = max_element(same_n.begin(), same_n.end());
        memo[i] = *max_iter;
        idx[i] = max_iter - same_n.begin() + 1;
    }

    for (int rem = n_max; rem > 0; rem -= idx[rem]) {
        cout << idx[rem] << " ";
    }

    return memo[n_max];

    
}


int fib(int n) {
    return n < 2 ? n : fib(n-1)+fib(n-2);
}

int fib_iter(int n) {
    int result = 1;
    int prev = 0;
    int pprev = 0;
    for (;n >= 2; --n) {
        pprev = result;
        result += prev;
        prev = pprev;
    }
    return result;
}

int _ftd(int n, vector<int>& memo) {
    if (memo[n] == -1) {
        memo[n] = _ftd(n-1, memo)+_ftd(n-2, memo);
    }
    return memo[n];
}

int fib_top_down(int n) {
    vector<int> memo(n + 1, -1);
    memo[0] = 0; 
    memo[1] = 1;
    return _ftd(n, memo);
}

int fib_bottum_up(int n) {
    if (n == 1) return 1;

    vector<int> memo(n + 1, -1);
    memo[0] = 0; 
    memo[1] = 1;
    for (int i = 2; i <= n; ++i) {
        memo[i] = memo[i-1] + memo[i-2];
    }
    return memo[n];
}

vector<char> lcs_mn() {

}

vector<char> lcs_m_n() {

}



int main(int argc, char **argv) {



}

/* result:

*/


    /*
    for (int i = 1; i < argc; ++i) {
        int n = stoi(argv[i]);
        using FibFunc = int(*)(int);
        FibFunc funcs[] = {fib, fib_iter, fib_top_down, fib_bottum_up};

        cout << n << "th of Fib is:\n";
        for (auto fn : funcs) {
            auto start = chrono::steady_clock::now();
            int res = fn(n);
            auto end = chrono::steady_clock::now();
            auto ns = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
            cout << res << " (" << ns << " ns)\n";
        }
        cout << "\n";
    }
    */