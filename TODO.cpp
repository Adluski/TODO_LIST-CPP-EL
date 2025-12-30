#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// Abstract class to define the structure of a task
class Task {
protected:
    string description;
    bool isCompleted;
    int id;
    
    // Static counter to generate a unique ID for every new task
    static int taskCounter; 

public:
    Task(string desc) {
        description = desc;
        isCompleted = false;
        taskCounter++;
        id = taskCounter;
    }

    virtual ~Task() {}

    // Abstract function, must be defined by specific task types
    virtual void displayTask() const = 0;

    void markCompleted() {
        isCompleted = true;
    }

    int getID() { return id; }

    // Friend function to display task status/ID using cout
    friend ostream& operator<<(ostream& os, const Task& t);
};

// Initialize the ID counter
int Task::taskCounter = 0;

// Overload << to print the ID and completion status
ostream& operator<<(ostream& os, const Task& t) {
    os << "ID: " << t.id << " | Status: " << (t.isCompleted ? "[DONE]" : "[PENDING]");
    return os;
}

// Standard task with just a description
class SimpleTask : public Task {
public:
    SimpleTask(string desc) : Task(desc) {}

    void displayTask() const override {
        cout << " [General] " << description << endl;
    }
};

// Task with a deadline
class WorkTask : public Task {
    string deadline; 
public:
    WorkTask(string desc, string time) : Task(desc) {
        deadline = time;
    }

    void displayTask() const override {
        cout << " [Work]    " << description << " (Due: " << deadline << ")" << endl;
    }
};

// Task with a location
class PersonalTask : public Task {
    string location; 
public:
    PersonalTask(string desc, string loc) : Task(desc) {
        location = loc;
    }

    void displayTask() const override {
        cout << " [Personal] " << description << " (At: " << location << ")" << endl;
    }
};

// Task that includes both a deadline and a location
class DetailedTask : public Task {
    string deadline;
    string location;
public:
    DetailedTask(string desc, string time, string loc) : Task(desc) {
        deadline = time;
        location = loc;
    }

    void displayTask() const override {
        cout << " [Detailed] " << description 
             << " (Due: " << deadline << " @ " << location << ")" << endl;
    }
};

int main() {
    // Array to store pointers to different task objects
    Task* myTodoList[100]; 
    int count = 0;
    int choice;

    while (true) {
        cout << "\n=== TODO LIST MANAGER ===" << endl;
        cout << "1. Add General Task" << endl;
        cout << "2. Add Work Task (with Deadline)" << endl;
        cout << "3. Add Personal Task (with Location)" << endl;
        cout << "4. Add Detailed Task (Deadline + Location)" << endl;
        cout << "5. View All Tasks" << endl;
        cout << "6. Mark Task as Completed" << endl;
        cout << "7. Delete a Task by ID" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear(); 
            cin.ignore(1000, '\n');
            cout << "Invalid input! Please enter a number." << endl; 
            continue;
        }

        // Add new tasks based on user choice
        if (choice >= 1 && choice <= 4) {
            if (count >= 100) {
                cout << "List is full!" << endl;
                continue;
            }
            
            cin.ignore(); // Clear the buffer before getline
            string desc;
            cout << "Enter Description: ";
            getline(cin, desc);

            if (choice == 1) {
                myTodoList[count++] = new SimpleTask(desc);
            } 
            else if (choice == 2) {
                string time;
                cout << "Enter Deadline (e.g., 5 PM): ";
                getline(cin, time);
                myTodoList[count++] = new WorkTask(desc, time);
            } 
            else if (choice == 3) {
                string loc;
                cout << "Enter Location: ";
                getline(cin, loc);
                myTodoList[count++] = new PersonalTask(desc, loc);
            }
            else if (choice == 4) {
                string time, loc;
                cout << "Enter Deadline: ";
                getline(cin, time);
                cout << "Enter Location: ";
                getline(cin, loc);
                myTodoList[count++] = new DetailedTask(desc, time, loc);
            }
            cout << "Task Added Successfully!" << endl;
        }
        // View Tasks
        else if (choice == 5) {
            cout << "\n--- YOUR TASKS ---" << endl;
            if (count == 0) {
                cout << "No tasks available." << endl;
            } else {
                for (int i = 0; i < count; i++) {
                    cout << *myTodoList[i]; // Print the common task info (ID/Status)
                    myTodoList[i]->displayTask(); // Print the specific task details
                }
            }
        }
        // Mark Completed
        else if (choice == 6) {
            int targetId;
            cout << "Enter ID to mark complete: ";
            cin >> targetId;
            bool found = false;
            for(int i = 0; i < count; i++) {
                if(myTodoList[i]->getID() == targetId) {
                    myTodoList[i]->markCompleted();
                    cout << "Task " << targetId << " marked as done." << endl;
                    found = true;
                    break;
                }
            }
            if(!found) cout << "Task ID not found." << endl;
        }
        // Remove a task and shift the array to fill the gap
        else if (choice == 7) {
            if (count == 0) {
                cout << "List is empty." << endl;
            } else {
                int targetId;
                cout << "Enter ID to delete: ";
                cin >> targetId;
                bool found = false;
                
                for (int i = 0; i < count; i++) {
                    if (myTodoList[i]->getID() == targetId) {
                        delete myTodoList[i]; // Free the memory first
                        
                        // Shift remaining tasks to the left
                        for (int j = i; j < count - 1; j++) {
                            myTodoList[j] = myTodoList[j + 1];
                        }
                        
                        count--; 
                        found = true;
                        cout << "Task " << targetId << " deleted successfully." << endl;
                        break;
                    }
                }
                if (!found) cout << "Task ID not found." << endl;
            }
        }
        // Exit
        else if (choice == 8) {
            for (int i = 0; i < count; i++) {
                delete myTodoList[i];
            }
            cout << "Exited" << endl;
            break;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    }
    return 0;
}