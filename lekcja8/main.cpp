#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include "myqueue.hpp"

void test_constructor() {
    MyQueue<int> Q;
    assert(Q.empty());
    assert(!Q.full());
    assert(Q.size() == 0);
    assert(Q.max_size() == 10);

    MyQueue<int> R(4);
    assert(R.empty());
    assert(R.max_size() == 4);
}

void test_example() {
    MyQueue<int> Q;
    assert(Q.empty());
    for (auto item : {1, 2, 3, 5, 7}) {
        Q.push(item);
    }
    assert(Q.front() == 1);
    assert(Q.back() == 7);
    assert(Q.size() == 5);
    Q.front() = 11;
    Q.back() = 77;
    assert(Q.front() == 11);
    assert(Q.back() == 77);
    for (auto item : {11, 2, 3, 5, 77}) {
        assert(Q.front() == item);
        Q.pop();
    }
    assert(Q.empty());
}

void test_full() {
    MyQueue<int> Q(4);
    Q.push(1);
    Q.push(2);
    Q.push(3);
    assert(!Q.full());
    Q.push(4);
    assert(Q.full());
    assert(Q.size() == 4);
    assert(Q.front() == 1);
    assert(Q.back() == 4);
}

void test_cyclic() {
    MyQueue<int> Q(3);
    for (int i = 0; i < 20; ++i) {
        Q.push(i);
        Q.push(i + 1);
        assert(Q.size() == 2);
        assert(Q.front() == i);
        assert(Q.back() == i + 1);
        Q.pop();
        Q.pop();
        assert(Q.empty());
    }
}

void test_clear() {
    MyQueue<int> Q(4);
    Q.push(1);
    Q.push(2);
    Q.clear();
    assert(Q.empty());
    assert(Q.size() == 0);
    Q.push(7);
    assert(Q.front() == 7);
    assert(Q.back() == 7);
}

void test_copy() {
    MyQueue<int> Q1(4);
    Q1.push(1);
    Q1.push(2);
    Q1.push(3);

    MyQueue<int> Q2(Q1);
    assert(Q2.size() == 3);
    assert(Q2.max_size() == 4);
    assert(Q2.front() == 1);
    assert(Q2.back() == 3);
    Q2.front() = 5;
    assert(Q1.front() == 1);

    MyQueue<int> Q3(8);
    Q3.push(9);
    Q3 = Q1;
    assert(Q3.size() == 3);
    assert(Q3.max_size() == 4);
    assert(Q3.front() == 1);
    assert(Q3.back() == 3);
    Q3.pop();
    assert(Q1.size() == 3);
}

void test_move() {
    MyQueue<int> Q1(4);
    Q1.push(1);
    Q1.push(2);

    MyQueue<int> Q2(std::move(Q1));
    assert(Q2.size() == 2);
    assert(Q2.front() == 1);
    assert(Q2.back() == 2);
    assert(Q1.empty());
    assert(Q1.max_size() == 0);

    MyQueue<int> Q3(8);
    Q3.push(9);
    Q3 = std::move(Q2);
    assert(Q3.size() == 2);
    assert(Q3.max_size() == 4);
    assert(Q3.front() == 1);
    assert(Q3.back() == 2);
    assert(Q2.empty());
    assert(Q2.max_size() == 0);
}

void test_strings() {
    MyQueue<std::string> Q(3);
    std::string word = "ma";
    Q.push("ala");
    Q.push(word);
    Q.push(std::string("kota"));
    assert(Q.full());
    assert(Q.front() == "ala");
    assert(Q.back() == "kota");
    assert(word == "ma");
    Q.display();
}

int main() {
    test_constructor();
    test_example();
    test_full();
    test_cyclic();
    test_clear();
    test_copy();
    test_move();
    test_strings();
    std::cout << "Wszystkie testy zakończone pomyślnie." << std::endl;
    return 0;
}
