#include "Stack.h"

int main() {
    List<int> a;
    List<int> b;

    a.pushBack(1);
    a.pushBack(2);
    a.pushBack(3);

    b.pushBack(3);
    b.pushBack(4);
    b.pushBack(5);

    cout << "A: ";
    a.print();

    cout << "B: ";
    b.print();

    auto c1 = a.clone();
    cout << "Clone A: ";
    a.print(c1);

    auto c2 = a + b;
    cout << "A + B: ";
    a.print(c2);

    auto c3 = a * b;
    cout << "A * B: ";
    a.print(c3);
}