# Round Robin Task Management System

A C++ console project that simulates **Round Robin CPU scheduling**, built for a Data Structures and Algorithms (DSA) course.

## Data Structures Used
- **Circular Linked List**: holds the tasks waiting for the CPU. The first task can be moved to the back in O(1) time.
- **Queue (FIFO)**: records finished tasks in the order they finish, used for the final report.

## How It Works
1. Every task needs some time (burst time).
2. The CPU gives each task a fixed slice of time called the **time quantum**.
3. If the task is not finished, it goes to the back of the circular list.
4. If it is finished, it moves to the completed queue.
5. This repeats until no task is left.

## Features
- Add tasks with a name and burst time
- Show waiting tasks
- Run one turn or run all tasks
- Change the time quantum
- Report with completion time, waiting time, average waiting time and average turnaround time
- Input validation (no crash on wrong input)

## How to Run
```
g++ RoundRobinTaskManager.cpp
.\a.exe
```

## Sample Run (time quantum = 3)
| Task | Burst Time | Completed At | Waiting Time |
|------|-----------|--------------|--------------|
| Music | 3 | 9 | 6 |
| Word | 5 | 11 | 6 |
| Chrome | 8 | 16 | 8 |

Average waiting time: 6.67
Average turnaround time: 12.00

## Time Complexity
| Operation | Complexity |
|-----------|-----------|
| Insert task | O(1) |
| Rotate (move front to back) | O(1) |
| Remove front | O(1) |
| Enqueue / Dequeue | O(1) |

## Future Scope
- Task priority and arrival time
- Delete a task by ID
- Gantt chart output
- Save report to a file
