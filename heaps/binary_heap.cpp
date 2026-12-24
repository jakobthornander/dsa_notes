#include <iostream>
#include <vector>
#include <algorithm>
#include <cassert>
#include <stdexcept>

class MinHeap {
private:
    std::vector<int> data;

    int parent(int i);
    int left(int i);
    int right(int i);

    void swim(int i);
    void sink(int i);

public:
    bool is_empty();
    int size();
    int get_min();

    void insert(int val);
    int remove_min();

    void build_heap_bottom_up(const std::vector<int>& values);
    void build_heap_top_down(const std::vector<int>& values);
    void merge(const MinHeap& other);   
};

int MinHeap::parent(int i) {
    return (i - 1) / 2;
}

int MinHeap::left(int i) {
    return 2*i + 1;
}

int MinHeap::right(int i) {
    return 2*i + 2;
}

void MinHeap::insert(int val){
    data.push_back(val);
    swim(data.size() - 1);
}

int MinHeap::get_min() {
    if (is_empty()) {
        throw std::out_of_range("Heap is empty");
    }

    return data[0];
}

bool MinHeap::is_empty(){
    return data.size() == 0;
}

int MinHeap::remove_min(){

    if(is_empty()){
        throw std::out_of_range("Heap is empty");
    }

    int min = data[0];

    data[0] = data[data.size() - 1];
    data.pop_back();

    if(!is_empty()){
        sink(0);
    }

    return min;
}

void MinHeap::swim(int i){
    if (i > 0 && data[parent(i)] > data[i]) {
        int temp = data[i];
        data[i] = data[parent(i)];
        data[parent(i)] = temp;

        swim(parent(i));
    }
}

void MinHeap::sink(int i) {
    int next = i;

    if (left(i) < data.size() && data[left(i)] < data[next]) {
        next = left(i);
    }

    if (right(i) < data.size() && data[right(i)] < data[next]) {
        next = right(i);
    }

    if (next != i) {
        std::swap(data[i], data[next]);
        sink(next);
    }
}

int MinHeap::size(){
    return data.size();
}

void MinHeap::build_heap_top_down(const std::vector<int>& values){
    data = values;

    for(int i = 1; i < data.size() - 1; i++){
        swim(i);
    }

}

void MinHeap::build_heap_bottom_up(const std::vector<int>& values){
    data = values;

    int start = ((data.size() - 1) - 1) / 2;


    for(int i = start; i >= 0; i--){
        sink(i);
    }
}

/*
Varför är bottom up snabbare?

Totalt färre max steg för alla noder
*/

void MinHeap::merge(const MinHeap& other){
    for(int val : other.data){
        data.push_back(val);
    }

    build_heap_bottom_up(data);

}

int main() {
    MinHeap heap;

    assert(heap.is_empty());

    heap.insert(10);
    heap.insert(4);
    heap.insert(15);
    heap.insert(2);
    heap.insert(7);

    assert(heap.size() == 5);
    assert(heap.get_min() == 2);

    assert(heap.remove_min() == 2);
    assert(heap.remove_min() == 4);
    assert(heap.remove_min() == 7);
    assert(heap.remove_min() == 10);
    assert(heap.remove_min() == 15);

    assert(heap.is_empty());
    assert(heap.size() == 0);

    std::cout << "All tests passed!\n";

    return 0;
}

/*
 * Time complexity:
 *   get_min()       O(1)
 *   is_empty()      O(1)
 *   size()          O(1)
 *   swim()          O(log n)
 *   sink()          O(log n)
 *   insert()        O(log n) amortized
 *   remove_min()    O(log n)
 *   search(value)   O(n)
 *   build_heap()    O(n) using bottom-up heapification
 *
 * Space complexity:
 *   Storage:        O(n)
 *   Recursive swim/sink: O(log n) auxiliary space
*/