#include <iostream>
#include <vector>
#include <map>
#include <utility>
#include <string>
#include <initializer_list>
using namespace std;


// 无路径压缩

template <typename T>
class disjoint_set {
private:
    map<T, size_t> type2int;
    vector<int> weight, parent;

    size_t root(size_t index) {
        return parent[index] == -1 ? index : root(parent[index]);
    }

public:
    disjoint_set(std::initializer_list<T> init)  {
        for (auto& arg : init) {
            add(arg);
        }
    }

    disjoint_set& operator=(std::initializer_list<T> init) {
        for (auto& arg : init) {
            add(arg);
        }
        return *this;
    }

    int size() { return parent.size(); }
    void add(const T& item) {
        if (type2int.count(item)) return;

        const size_t index = size();
        type2int.insert(make_pair(item, index));
        weight.push_back(1);
        parent.push_back(-1);
        if (!(weight[index] == 1 && parent[index] == -1)) {
            cout << "Error: sth wrong but i don't see, hhh" << endl;
            return;
        };
    }
    void connect(const T& x, const T& y) {
        if (!(type2int.count(x) && type2int.count(y))) {
            cout << "Not Exist" << endl;
            return;
        }
        if (isConnected(x, y)) {
            return;
        }
        size_t r_x = root(type2int[x]);
        size_t r_y = root(type2int[y]);
        if (r_x == r_y) return;

        if (weight[r_x] < weight[r_y]) {
            parent[r_x] = static_cast<int>(r_y);
            weight[r_y] += weight[r_x];
        } else {
            parent[r_y] = static_cast<int>(r_x);
            weight[r_x] += weight[r_y];
        }

        return;
    }

    bool isConnected(const T& x, const T& y) {
        if (!(type2int.count(x) && type2int.count(y))) {
            cout << "Not Exist" << endl;
            return false;
        }
        return root(type2int[x]) == root(type2int[y]);
    }
};

int main() {
    disjoint_set<string> myDS {"apple", "banana", "orange", "grape", 
        "lemon", "peach", "cherry", "mango", "melon", 
        "berry", "olive", "pear"};

    cout << myDS.isConnected("apple", "banana") << endl;
    
    myDS.connect("apple", "banana");

    cout << myDS.isConnected("apple", "banana") << endl << myDS.isConnected("orange", "banana") << endl;

    myDS.connect("apple", "orange");

    cout << myDS.isConnected("orange", "banana") << endl;
}

