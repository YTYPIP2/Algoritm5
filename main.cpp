#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
using namespace std;

// сохраняем нечётные элементы
void keepOdd(vector<int>& values) {
    size_t count = 0;
    for (int value : values)
        if (value % 2 != 0)
            values[count++] = value;
    values.resize(count);
}

class Stack {
    vector<int> a;

public:
    bool isEmpty() const { return a.empty(); }
    size_t size() const { return a.size(); }
    void push(int x) { a.push_back(x); }

    int top() const {
        if (isEmpty())
            throw out_of_range("Empty stack");
        return a.back();
    }

    int pop() {
        int x = top();
        a.pop_back();
        return x;
    }

    void removeEven() { keepOdd(a); }
};

class Queue {
    vector<int> a = vector<int>(4);
    size_t first = 0;
    size_t count = 0;

    // расширение кольцевого буфера
    void grow() {
        vector<int> bigger(a.size() * 2);
        for (size_t i = 0; i < count; ++i)
            bigger[i] = a[(first + i) % a.size()];
        a.swap(bigger);
        first = 0;
    }

public:
    bool isEmpty() const { return count == 0; }
    size_t size() const { return count; }

    void enqueue(int x) {
        if (count == a.size())
            grow();
        a[(first + count) % a.size()] = x;
        ++count;
    }

    int front() const {
        if (isEmpty())
            throw out_of_range("Empty queue");
        return a[first];
    }

    int dequeue() {
        int x = front();
        first = (first + 1) % a.size();
        --count;
        return x;
    }

    // переносим очередной минимум
    void sort() {
        Queue sorted;
        while (!isEmpty()) {
            size_t remaining = size();
            int smallest = front();
            for (size_t i = 0; i < remaining; ++i) {
                int x = dequeue();
                if (x < smallest)
                    smallest = x;
                enqueue(x);
            }
            bool removed = false;
            for (size_t i = 0; i < remaining; ++i) {
                int x = dequeue();
                if (!removed && x == smallest)
                    removed = true;
                else
                    enqueue(x);
            }
            sorted.enqueue(smallest);
        }
        a.swap(sorted.a);
        swap(first, sorted.first);
        swap(count, sorted.count);
    }
};

class Deque {
    vector<int> a;

public:
    bool isEmpty() const { return a.empty(); }
    size_t size() const { return a.size(); }
    void push_front(int x) { a.insert(a.begin(), x); }
    void push_back(int x) { a.push_back(x); }

    int front() const {
        if (isEmpty())
            throw out_of_range("Empty deque");
        return a.front();
    }

    int back() const {
        if (isEmpty())
            throw out_of_range("Empty deque");
        return a.back();
    }

    int pop_front() {
        int x = front();
        a.erase(a.begin());
        return x;
    }

    int pop_back() {
        int x = back();
        a.pop_back();
        return x;
    }

    void removeEven() { keepOdd(a); }
};

struct Task {
    string name;
    int priority;
};

class PriorityQueue {
    vector<Task> a;

public:
    bool isEmpty() const { return a.empty(); }
    size_t size() const { return a.size(); }

    void push(Task task) {
        a.push_back(task);
        size_t i = a.size() - 1;
        // подъём новой задачи
        while (i != 0) {
            size_t parent = (i - 1) / 2;
            if (a[parent].priority >= a[i].priority)
                break;
            swap(a[i], a[parent]);
            i = parent;
        }
    }

    const Task& top() const {
        if (isEmpty())
            throw out_of_range("Empty scheduler");
        return a[0];
    }

    Task pop() {
        Task next = top();
        a[0] = a.back();
        a.pop_back();
        size_t i = 0;
        // восстановление порядка кучи
        while (2 * i + 1 < a.size()) {
            size_t child = 2 * i + 1;
            if (child + 1 < a.size() && a[child + 1].priority > a[child].priority)
                ++child;
            if (a[i].priority >= a[child].priority)
                break;
            swap(a[i], a[child]);
            i = child;
        }
        return next;
    }
};

int main() {
    Stack stack;
    for (int x : {2, 1, 4, 3, -5, 0})
        stack.push(x);
    stack.removeEven();
    cout << "Stack top first:";
    while (!stack.isEmpty())
        cout << ' ' << stack.pop();

    Queue queue;
    for (int x : {4, -1, 9, 2, -1, 0})
        queue.enqueue(x);
    queue.sort();
    cout << "\nQueue sorted:";
    while (!queue.isEmpty())
        cout << ' ' << queue.dequeue();

    Deque deque;
    for (int x : {2, 3, 4, 5, 6})
        deque.push_back(x);
    deque.push_front(-3);
    deque.removeEven();
    cout << "\nDeque first: " << deque.pop_front() << " last: " << deque.pop_back();
    cout << "\nDeque remains: " << deque.pop_front();
    deque.push_back(8);
    deque.push_back(0);
    deque.removeEven();
    cout << "\nOnly even deque: " << (deque.isEmpty() ? "empty" : "not empty");

    PriorityQueue scheduler;
    scheduler.push({"Render", 1});
    scheduler.push({"Network", 5});
    scheduler.push({"Export", 3});
    cout << "\nTasks:";
    while (!scheduler.isEmpty()) {
        Task task = scheduler.pop();
        cout << ' ' << task.name << '(' << task.priority << ')';
    }
    cout << '\n';
}
