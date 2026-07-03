#include "TaskManager.h"
#include "Person.h"
#include <stdexcept>
class TaskPriorityBumper {
private:
    TaskType type;
    int bump;

public:
    TaskPriorityBumper(TaskType type, int bump) : type(type), bump(bump) {}

    Task operator()(const Task& t) const {
        if (t.getType() == type) {
            Task updated(t.getPriority() + bump, t.getType(), t.getDescription());
            updated.setId(t.getId());
            return updated;
        }
        return t;
    }
};
TaskManager::TaskManager() : employeeCount(0), TaskId(0) {
    for (int i = 0; i < MAX_PERSONS; ++i) {
        employees[i] = nullptr;
    }
}
TaskManager::~TaskManager() {
    for (int i = 0; i < employeeCount; ++i) {
        delete employees[i];
    }
}
int TaskManager::findPerson(const string &Name) const {
    for (int i = 0; i< employeeCount; i++) {
        if (employees[i]->getName() == Name) {
            return i;
        }
    }
    return -1;
}
void TaskManager::assignTask(const string& Name, const Task& task) {
    int index = findPerson(Name);
    if (index == -1) {
        if (employeeCount >= MAX_PERSONS) {
            throw std::runtime_error("system is full");
        }
        employees[employeeCount] = new Person(Name);
        index = employeeCount;
        employeeCount++;
    }
    Task Task1 = task;
    Task1.setId(TaskId++);
    employees[index]->assignTask(Task1);

}
void TaskManager::completeTask(const string &Name) {
    int index = findPerson(Name);
    if (index != -1) {
        employees[index]->completeTask();
    }
}
void TaskManager::bumpPriorityByType(TaskType type, int priority) {
    if (priority <= 0) {
        return;
    }
    TaskPriorityBumper bumper(type, priority);
    for (int i = 0; i < employeeCount; ++i) {
        SortedList<Task> updated = employees[i]->getTasks().apply(bumper);
        employees[i]->setTasks(updated);
    }
}
void TaskManager::printAllEmployees() const {
    for (int i = 0; i < employeeCount; ++i) {
        std::cout << *employees[i] << std::endl;
    }
}

void TaskManager::printAllTasks() const {
    SortedList<Task> allTasks;
    for (int i = 0; i < employeeCount; ++i) {
        for (const Task& t : employees[i]->getTasks()) {
            allTasks.insert(t);
        }
    }
    for (const Task& t : allTasks) {
        std::cout << t << std::endl;
    }
}

void TaskManager::printTasksByType(TaskType type) const {
    SortedList<Task> checkedTasks;
    for (int i = 0; i < employeeCount; ++i) {
        for (const Task& t : employees[i]->getTasks()) {
            if (t.getType() == type) {
                checkedTasks.insert(t);
            }
        }
    }
    for (const Task& t : checkedTasks) {
        std::cout << t << std::endl;
    }
}




