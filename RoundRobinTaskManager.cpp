// Round Robin Task Manager - Circular Linked List + Queue
#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

struct Task {
    int id, burstTime, remainingTime, completionTime;
    string name;
};

struct Node {
    Task data;
    Node* next;
    Node(Task t) : data(t), next(nullptr) {}
};

class CircularList {
    Node* last = nullptr;
public:
    bool isEmpty() { return last == nullptr; }

    void insertEnd(Task t) {
        Node* n = new Node(t);
        if (!last) { last = n; n->next = n; }
        else { n->next = last->next; last->next = n; last = n; }
    }

    Task* front() { return last ? &last->next->data : nullptr; }

    void rotate() { if (last) last = last->next; }   // first task goes to back

    void removeFront() {
        if (!last) return;
        Node* first = last->next;
        if (first == last) last = nullptr;
        else last->next = first->next;
        delete first;
    }

    void display() {
        if (!last) { cout << "  (no tasks waiting)\n"; return; }
        cout << left << setw(6) << "ID" << setw(18) << "Name" << setw(8) << "Burst" << "Remaining\n";
        Node* t = last->next;
        do {
            cout << left << setw(6) << t->data.id << setw(18) << t->data.name
                 << setw(8) << t->data.burstTime << t->data.remainingTime << "\n";
            t = t->next;
        } while (t != last->next);
    }

    ~CircularList() { while (!isEmpty()) removeFront(); }
};


class Queue {
    Node *frontPtr = nullptr, *rearPtr = nullptr;
public:
    void enqueue(Task t) {
        Node* n = new Node(t);
        if (!rearPtr) frontPtr = rearPtr = n;
        else { rearPtr->next = n; rearPtr = n; }
    }

    void displayReport() {
        if (!frontPtr) { cout << "  (no task has finished yet)\n"; return; }
        cout << left << setw(6) << "ID" << setw(18) << "Name" << setw(8) << "Burst"
             << setw(12) << "Completed" << "Waiting\n";
        int count = 0;
        double totalWait = 0, totalTurn = 0;
        for (Node* t = frontPtr; t; t = t->next) {
            int wait = t->data.completionTime - t->data.burstTime;   // all tasks arrive at time 0
            cout << left << setw(6) << t->data.id << setw(18) << t->data.name
                 << setw(8) << t->data.burstTime << setw(12) << t->data.completionTime << wait << "\n";
            totalWait += wait;
            totalTurn += t->data.completionTime;
            count++;
        }
        cout << fixed << setprecision(2)
             << "\n  Average waiting time    : " << totalWait / count
             << "\n  Average turnaround time : " << totalTurn / count << "\n";
    }

    ~Queue() {
        while (frontPtr) { Node* t = frontPtr; frontPtr = frontPtr->next; delete t; }
    }
};

class Scheduler {
    CircularList readyList;
    Queue completed;
    int timeQuantum = 3, clock = 0, nextId = 1;
public:
    void setQuantum(int q) { timeQuantum = q; }
    int getQuantum() { return timeQuantum; }
    void showReadyTasks() { readyList.display(); }
    void showReport() { completed.displayReport(); }

    void addTask(string name, int burst) {
        readyList.insertEnd({nextId, burst, burst, 0, name});
        cout << "  Task added with ID " << nextId++ << "\n";
    }

    void runOneTurn() {
        if (readyList.isEmpty()) { cout << "  No tasks to run.\n"; return; }
        Task* cur = readyList.front();
        int runTime = min(timeQuantum, cur->remainingTime);

        cout << "  [Time " << clock << " -> " << clock + runTime << "] Running "
             << cur->name << " (ID " << cur->id << ") for " << runTime << " unit(s)";
        clock += runTime;
        cur->remainingTime -= runTime;

        if (cur->remainingTime == 0) {
            cur->completionTime = clock;
            completed.enqueue(*cur);
            readyList.removeFront();
            cout << "  -> FINISHED\n";
        } else {
            readyList.rotate();
            cout << "  -> " << cur->remainingTime << " left, goes to back\n";
        }
    }

    void runAll() {
        if (readyList.isEmpty()) { cout << "  No tasks to run.\n"; return; }
        while (!readyList.isEmpty()) runOneTurn();
        cout << "  All tasks completed at time " << clock << ".\n";
    }
};

int readPositiveInt(string message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value && value > 0) return value;
        cout << "  Please enter a positive number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main() {
    Scheduler scheduler;
    int choice;
    do {
        cout << "\n===== ROUND ROBIN TASK MANAGER =====\n"
             << " 1. Add a task\n 2. Show waiting tasks\n 3. Run one turn\n"
             << " 4. Run all tasks\n 5. Show completed tasks report\n"
             << " 6. Change time quantum\n 0. Exit\n"
             << "Time quantum is " << scheduler.getQuantum() << ". Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            choice = -1;
        }

        switch (choice) {
            case 1: {
                string name;
                cout << "Task name (one word): ";
                cin >> name;
                scheduler.addTask(name, readPositiveInt("Time needed (burst time): "));
                break;
            }
            case 2: scheduler.showReadyTasks(); break;
            case 3: scheduler.runOneTurn(); break;
            case 4: scheduler.runAll(); break;
            case 5: scheduler.showReport(); break;
            case 6: scheduler.setQuantum(readPositiveInt("New time quantum: ")); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "  Invalid choice, try again.\n";
        }
    } while (choice != 0);
}