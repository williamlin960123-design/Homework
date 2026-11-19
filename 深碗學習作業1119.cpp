#include <iostream>
#include <stdexcept>
using namespace std;

template <class T>
class Chain;

template <class T>
class ChainNode {
    friend class Chain<T>;
public:
    ChainNode() : link(nullptr) {}
    ChainNode(const T& data) : data(data), link(nullptr) {}
    ChainNode(const T& data, ChainNode<T>* link) : data(data), link(link) {}

private:
    T data;
    ChainNode<T>* link;
};

template <class T>
class Chain {
public:
    Chain() : first(nullptr) {}

    ~Chain() {
        while (first != nullptr) {
            ChainNode<T>* nextNode = first->link;
            delete first;
            first = nextNode;
        }
    }

    bool IsEmpty() const {
        return first == nullptr;
    }

    void PushFront(const T& item) {
        first = new ChainNode<T>(item, first);
    }

    void PopFront() {
        if (IsEmpty()) {
            throw underflow_error("Stack is empty");
        }
        ChainNode<T>* delNode = first;
        first = first->link;
        delete delNode;
    }

    T& Front() {
        if (IsEmpty()) {
            throw underflow_error("Stack is empty");
        }
        return first->data;
    }

    void Display() const {
        if (IsEmpty()) {
            cout << "Stack is empty" << endl;
            return;
        }
        ChainNode<T>* curr = first;
        while (curr != nullptr) {
            cout << curr->data;
            if (curr->link != nullptr) {
                cout << " -> ";
            }
            curr = curr->link;
        }
        cout << endl;
    }

private:
    ChainNode<T>* first;
};

template <class T>
class LinkedStack {
public:
    bool IsEmpty() const {
        return chain.IsEmpty();
    }

    T& Top() {
        return chain.Front();
    }

    void Push(const T& item) {
        chain.PushFront(item);
    }

    void Pop() {
        chain.PopFront();
    }

    void Display() const {
        chain.Display();
    }

private:
    Chain<T> chain;
};

void printMenu() {
    cout << "1.Push 2.pop 3.top 4.isempty 5.display 0.exit choice: ";
}

int main() {
    LinkedStack<int> s;
    int choice = -1;

    while (true) {
        printMenu();
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input" << endl;
            continue;
        }

        if (choice == 0) {
            break;
        }

        try {
            switch (choice) {
            case 1: {
                int val;
                cout << "Enter value: ";
                cin >> val;
                s.Push(val);
                break;
            }
            case 2:
                s.Pop();
                cout << "Popped" << endl;
                break;
            case 3:
                cout << "Top: " << s.Top() << endl;
                break;
            case 4:
                cout << (s.IsEmpty() ? "True (Empty)" : "False (Not empty)") << endl;
                break;
            case 5:
                s.Display();
                break;
            default:
                cout << "Invalid choice" << endl;
                break;
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }

    return 0;
}