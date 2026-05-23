#pragma once
#include <iostream>
using namespace std;

template <typename T>
class List {
private:
    struct Node {
        T data;
        Node* next;

        Node(T val, Node* next = nullptr) {
            data = val;
            this->next = next;
        }
    };

    Node* head;

public:
    List() {
        head = nullptr;
    }

    ~List() {
        clear();
    }

    Node* getHead() const {
        return head;
    }

    void pushBack(T value) {
        Node* newNode = new Node(value);

        if (!head) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next)
            temp = temp->next;

        temp->next = newNode;
    }

    void clear() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    Node* clone() const {
        if (!head) return nullptr;

        Node* newHead = new Node(head->data);
        Node* curNew = newHead;
        Node* curOld = head->next;

        while (curOld) {
            curNew->next = new Node(curOld->data);
            curNew = curNew->next;
            curOld = curOld->next;
        }

        return newHead;
    }

    Node* operator+(const List& other) const {
        Node* newHead = nullptr;
        Node* tail = nullptr;

        auto addNode = [&](T val) {
            Node* n = new Node(val);
            if (!newHead) {
                newHead = tail = n;
            }
            else {
                tail->next = n;
                tail = n;
            }
            };

        Node* cur = head;
        while (cur) {
            addNode(cur->data);
            cur = cur->next;
        }

        cur = other.head;
        while (cur) {
            addNode(cur->data);
            cur = cur->next;
        }

        return newHead;
    }

    Node* operator*(const List& other) const {
        Node* newHead = nullptr;
        Node* tail = nullptr;

        auto existsInOther = [&](T val) {
            Node* cur = other.head;
            while (cur) {
                if (cur->data == val)
                    return true;
                cur = cur->next;
            }
            return false;
            };

        Node* cur = head;
        while (cur) {
            if (existsInOther(cur->data)) {

                bool alreadyAdded = false;
                Node* tmp = newHead;
                while (tmp) {
                    if (tmp->data == cur->data) {
                        alreadyAdded = true;
                        break;
                    }
                    tmp = tmp->next;
                }

                if (!alreadyAdded) {
                    Node* n = new Node(cur->data);

                    if (!newHead) {
                        newHead = tail = n;
                    }
                    else {
                        tail->next = n;
                        tail = n;
                    }
                }
            }
            cur = cur->next;
        }

        return newHead;
    }

    void print(Node* start = nullptr) const {
        if (!start) start = head;

        Node* cur = start;
        while (cur) {
            cout << cur->data << " ";
            cur = cur->next;
        }
        cout << endl;
    }
};