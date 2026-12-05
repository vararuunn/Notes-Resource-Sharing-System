// StudyPlanner.cpp
// Lets students make a study plan using resources in the project.
// Include this file AFTER ResourceManager has been defined.

#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <string>
using namespace std;

struct StudyTask {
    int resourceId;
    string resourceTitle;
    string subject;
    string taskName;
    int priority;
    bool completed;
};

class StudyPlanner {
private:
    StudyTask tasks[100];
    int count;

    // Read a whole line so invalid input does not break the menu.
    bool readNumber(int &number) {
        string line;
        if (!getline(cin, line)) {
            return false;
        }
        stringstream input(line);
        char extra;
        if (!(input >> number) || (input >> extra)) {
            cout << "Please enter a valid number.\n";
            return false;
        }
        return true;
    }

    string priorityName(int priority) const {
        if (priority == 1)
            return "High";
        if (priority == 2)
            return "Medium";
        return "Low";
    }

    // Save each task in a text file. Quoted keeps spaces in names.
    void saveTasks() const {
        ofstream file("study_plan.txt");
        if (!file) {
            cout << "Unable to save the study plan.\n";
            return;
        }
        for (int i = 0; i < count; i++) {
            file << tasks[i].resourceId << "\n";
            file << quoted(tasks[i].resourceTitle) << "\n";
            file << quoted(tasks[i].subject) << "\n";
            file << quoted(tasks[i].taskName) << "\n";
            file << tasks[i].priority << "\n";
            file << tasks[i].completed << "\n";
        }
        file.close();
        if (!file) {
            cout << "The study plan could not be saved completely.\n";
        }
    }

    // Load old tasks when the object is created.
    void loadTasks() {
        ifstream file("study_plan.txt");
        StudyTask task;
        while (count < 100 &&
               file >> task.resourceId >> quoted(task.resourceTitle)
                    >> quoted(task.subject) >> quoted(task.taskName)
                    >> task.priority >> task.completed) {
            if (task.priority >= 1 && task.priority <= 3) {
                tasks[count] = task;
                count++;
            }
        }
        file.close();
    }

    // Display one task with its current number in the array.
    void displayTask(int i) const {
        cout << "\nTask Number: " << i + 1;
        cout << "\nTask: " << tasks[i].taskName;
        cout << "\nResource: " << tasks[i].resourceTitle;
        cout << " (ID: " << tasks[i].resourceId << ")";
        cout << "\nSubject: " << tasks[i].subject;
        cout << "\nPriority: " << priorityName(tasks[i].priority);
        if (tasks[i].completed) {
            cout << "\nStatus: Completed\n";
        } else {
            cout << "\nStatus: Pending\n";
        }
        cout << "-----------------------------\n";
    }

public:
    StudyPlanner() {
        count = 0;
        loadTasks();
    }

    // Select an existing resource and make a task for it.
    void addTask(const ResourceManager &manager) {
        if (count == 100) {
            cout << "Study plan is full!\n";
            return;
        }
        if (manager.getCount() == 0) {
            cout << "No resources available. Add a resource first.\n";
            return;
        }

        cout << "\n===== AVAILABLE RESOURCES =====\n";
        for (int i = 0; i < manager.getCount(); i++) {
            cout << i + 1 << ". ";
            cout << manager.getResource(i).getTitle();
            cout << " (" << manager.getResource(i).getSubject() << ")\n";
        }

        int number;
        cout << "Enter resource number: ";
        if (!readNumber(number))
            return;
        if (number < 1 || number > manager.getCount()) {
            cout << "Resource not found.\n";
            return;
        }

        // The displayed list starts at 1, but the array starts at 0.
        const Resource &resource = manager.getResource(number - 1);
        StudyTask task;
        task.resourceId = resource.getId();
        task.resourceTitle = resource.getTitle();
        task.subject = resource.getSubject();

        cout << "Enter task (example: Revise chapter 1): ";
        if (!getline(cin, task.taskName))
            return;
        if (task.taskName.find_first_not_of(" \t\r") == string::npos) {
            cout << "Task name cannot be empty.\n";
            return;
        }

        cout << "\n1. High Priority\n";
        cout << "2. Medium Priority\n";
        cout << "3. Low Priority\n";
        cout << "Choose priority: ";
        if (!readNumber(task.priority))
            return;
        if (task.priority < 1 || task.priority > 3) {
            cout << "Invalid priority.\n";
            return;
        }

        task.completed = false;
        tasks[count] = task;
        count++;
        saveTasks();
        cout << "Task added to your study plan.\n";
    }

    void displayAllTasks() const {
        if (count == 0) {
            cout << "No study tasks available.\n";
            return;
        }
        cout << "\n===== ALL STUDY TASKS =====\n";
        for (int i = 0; i < count; i++) {
            displayTask(i);
        }
    }

    // Show high priority tasks first without changing the array.
    void displayPendingTasks() const {
        bool found = false;
        cout << "\n===== PENDING TASKS =====\n";
        for (int p = 1; p <= 3; p++) {
            for (int i = 0; i < count; i++) {
                if (!tasks[i].completed && tasks[i].priority == p) {
                    displayTask(i);
                    found = true;
                }
            }
        }
        if (!found) {
            cout << "No pending study tasks.\n";
        }
    }

    void markCompleted() {
        if (count == 0) {
            cout << "No tasks to complete.\n";
            return;
        }
        displayAllTasks();
        int number;
        cout << "Enter task number to complete: ";
        if (!readNumber(number))
            return;
        if (number < 1 || number > count) {
            cout << "Invalid task number.\n";
            return;
        }
        if (tasks[number - 1].completed) {
            cout << "This task is already completed.\n";
            return;
        }
        tasks[number - 1].completed = true;
        saveTasks();
        cout << "Task marked as completed!\n";
    }

    void deleteTask() {
        if (count == 0) {
            cout << "No tasks to delete.\n";
            return;
        }
        displayAllTasks();
        int number;
        cout << "Enter task number to delete: ";
        if (!readNumber(number))
            return;
        if (number < 1 || number > count) {
            cout << "Invalid task number.\n";
            return;
        }
        // Move remaining tasks one position to the left.
        for (int i = number - 1; i < count - 1; i++) {
            tasks[i] = tasks[i + 1];
        }
        count--;
        saveTasks();
        cout << "Task deleted successfully.\n";
    }

    void showProgress() const {
        int completed = 0;
        for (int i = 0; i < count; i++) {
            if (tasks[i].completed) {
                completed++;
            }
        }
        double percentage = 0;
        if (count > 0) {
            percentage = completed * 100.0 / count;
        }
        cout << "\n===== STUDY PROGRESS =====\n";
        cout << "Total tasks: " << count << "\n";
        cout << "Completed tasks: " << completed << "\n";
        cout << "Pending tasks: " << count - completed << "\n";
        cout << "Completion: " << percentage << "%\n";
    }

    // Open a separate study planner menu from the main program.
    void menu(const ResourceManager &manager) {
        int choice = -1;
        while (choice != 0) {
            cout << "\n===== STUDY PLANNER =====\n";
            cout << "1. Add Study Task\n2. Display All Tasks\n";
            cout << "3. Display Pending Tasks\n4. Mark Task Completed\n";
            cout << "5. Delete Task\n6. Show Study Progress\n";
            cout << "0. Back to Main Menu\nEnter choice: ";
            if (!readNumber(choice)) {
                if (cin.eof() || cin.bad())
                    return;
                choice = -1;
                continue;
            }
            switch (choice) {
                case 1: addTask(manager); break;
                case 2: displayAllTasks(); break;
                case 3: displayPendingTasks(); break;
                case 4: markCompleted(); break;
                case 5: deleteTask(); break;
                case 6: showProgress(); break;
                case 0: break;
                default: cout << "Invalid choice. Try again.\n";
            }
        }
    }
};
