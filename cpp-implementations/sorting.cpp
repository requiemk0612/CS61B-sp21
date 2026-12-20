#include <bits/stdc++.h>
using namespace std;

//unstable
template <typename T>
void selection(const vector<T> data) {
    for (size_t i = 0; i < data.size(); ++i) {
        size_t max_idx = i;
        for (size_t j = i; j < data.size(); ++j) {
            max_idx = data[j] > data[max_idx] ? j : max_idx;
        }
        swap(data[i], data[max_idx]);
    }
}

//stable
template <typename T>
void bubble(const vector<T> data) {
    for (size_t i = data.size(); i > 0; --i) {
        for (size_t j = 1; j < i; ++j) {
            if (data[j-1] > data[j]) {swap(data[j-1], data[j]);}
        }
    }
}

//stable
template <typename T>
void insertion(const vector<T> data) {
    for (size_t i = 1; i < data.size(); ++i) {
        T& key = data[i];
        size_t idx = i - 1;
        while (data[idx] > key) {
            data[idx + 1] = data[idx];
            --idx;
        }
        data[idx] = key;
    }
}

//stable
template <typename T>
const vector<T>& counting(const vector<T> data, int k) {
    vector<T> ordered(data.size());
    vector<size_t> freq(k+1);

    for (size_t i = 0; i < data.size(); ++i) {++freq[data[i]];}
    for (size_t i = 1; i < k+1; ++i) {freq[i] += freq[i-1];}
    for (size_t i = data.size() - 1; i >= 0; --i) {
        ordered[freq[data[i]]] = data[i];
        --freq[data[i]];
    }
    return ordered;
}

//stable
const vector<int>& radix(const vector<int> data) {
    size_t size = data.size();
    vector<pair<uint8_t, size_t> > ordered(size);
    vector<int> result(size);
    for (size_t i = 0; i < size; ++i) {ordered[i].second = i;}
    for (unsigned pass = 0; ; ++pass) {
        int sum = 0;
        for (size_t i = 0; i < size; ++i) {
            ordered[i].first = (data[i] >> (pass * 8)) & 0xFF;
            sum += ordered[i].first;
        }
        if (!sum) {break;}
        ordered = counting(ordered, 256);
    }

    for (size_t i = 0; i < size; ++i) {
        result[i] = data[ordered[i].second];
    }
}

template <typename T>
void _partition(const vector<T> data) {
    
}

//unstable
void quick() {
    
}

void merge() {

}

void _build_heap() {

}

void heap() {

}

void bucket() {

}

void shell() {

}

