#include <iostream>
#include "pqueue_utec.h"

void ejemplo_1() {
    utec::priority_queue<int> pq1;
    pq1.push(10);
    pq1.push(14);
    pq1.push(5);
    pq1.push(25);

    while (!pq1.empty()) {
        std::cout << pq1.top() << " ";
        pq1.pop();
    }
}


int main() {
    ejemplo_1();
}