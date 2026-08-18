// Libraries used for this code
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include <sstream>
#include <cctype>
#include <cstdlib>
using namespace std;   // Allows us to write 'string' instead of 'std::string'

// Task structure: defines what a single task looks like
// Each task has:
//   - id: unique number (auto‑incremented)
//   - title: short name of the task
//   - description: longer explanation
//   - dueDate: deadline in YYYY-MM-DD format
//   - completed: true if done, false otherwise
struct Task {
    int id;
    string title;
    string description;
    string dueDate;
    bool completed;
};

// Global storage for all tasks (accessible from any function)
vector<Task> tasks;

// Next ID to assign to a new task. Starts at 1 and increments.
int nextId = 1;

// saveTasks() – writes all tasks to a file called "tasks.txt"
// Uses '|' as a separator between fields so we can read them back later.
void saveTasks() {
    // ofstream = output file stream (write mode)
    ofstream out("tasks.txt");
    if (!out) return;   // If file couldn't be opened, exit the function

    // Loop through every task in the tasks vector
    for (const auto& t : tasks) {
        // Write each field, separated by '|', and finish with a newline
        // completed is written as 1 (true) or 0 (false)
        out << t.id << '|' << t.title << '|' << t.description << '|'
            << t.dueDate << '|' << t.completed << '\n';
    }
    // File closes automatically when 'out' goes out of scope
}

// loadTasks() – reads tasks from "tasks.txt" (if it exists) into memory
// This runs at program start to restore previously saved tasks.
void loadTasks() {
    ifstream in("tasks.txt");   // input file stream (read mode)
    if (!in) return;            // No file? Just start with empty task list

    tasks.clear();              // Remove any existing tasks (just for safety)

    string line;                // Will hold each line of the file
    while (getline(in, line)) { // Read one line (one task) at a time
        stringstream ss(line);  // Convert the line into a stream we can parse it
        string token;           // Creates a temporary storage for each field
        Task t;                 // Temporary task to fulfill

        // Parse each field: read until a '|' character
        getline(ss, token, '|'); t.id = stoi(token);   // id is an integer
        getline(ss, t.title, '|');
        getline(ss, t.description, '|');
        getline(ss, t.dueDate, '|');
        getline(ss, token);                // Last field (completed)
        t.completed = (token == "1");      // '1' means true, anything else is false

        tasks.push_back(t);                // Add the task to the vector

        // Update nextId so it's always one more than the highest existing ID
        nextId = max(nextId, t.id + 1);
    }
}

// clearScreen() – sends ANSI escape codes to clear the terminal and
// move the cursor to home position. Works on most modern terminals.
// This is optional; the program works fine without it. But it's there
// for our sanity.

// showMenu() – prints the main menu options to the console.
void showMenu() {
    cout << "\n=== Task Manager ===\n";
    cout << "1. Create new Task\n";
    cout << "2. View Tasks\n";
    cout << "3. Edit Task\n";
    cout << "4. Delete Task\n";
    cout << "Q. Quit\n";
    cout << "Choice: ";
}

// createTask() – asks the user for a new task's information and adds it.
// If the user presses Enter without typing a title, the creation is cancelled.
void createTask() {
    string title, desc, dueDate;

    cout << "\n--- Create New Task ---\n";
    cout << "Title (press Enter to cancel): ";

    // cin.ignore() discards any leftover newline from previous input
    // (e.g., from the menu choice)
    cin.ignore();
    getline(cin, title);      // Read the whole line, including spaces

    // Cancel if the user entered nothing
    if (title.empty()) {
        cout << "Creation cancelled.\n";
        cout << "Press Enter to continue...";
        cin.get();            // Wait for Enter before returning to menu
        return;
    }

    cout << "Description: ";
    getline(cin, desc);
    cout << "Due date (YYYY-MM-DD): ";
    getline(cin, dueDate);

    // Add the new task to the vector.
    // nextId++ uses the current ID then increments for the next task.
    // "false" means the task is not completed by default.
    tasks.push_back({nextId++, title, desc, dueDate, false});

    saveTasks();              // Immediately write to disk

    cout << "\nTask created! Press Enter to continue...";
    cin.get();                // Wait for user to press Enter
}

// viewTasks() – displays all tasks with their status, ID, title, due date,
// and description. If there are no tasks, it shows a message.
void viewTasks() {
    if (tasks.empty()) {
        cout << "\nNo tasks yet. Create one first!\n";
        cout << "Press Enter to continue...";
        cin.ignore();        // Discard leftover newline from menu choice
        cin.get();           // Wait for Enter
        return;
    }

    cout << "\n--- Your Tasks ---\n";
    for (const auto& t : tasks) {
        // Show checkbox: [X] if completed, [ ] if not
        string status = t.completed ? "[X]" : "[ ]";
        cout << status << " " << t.id << ": " << t.title
             << " (due " << t.dueDate << ")\n";
        cout << "    " << t.description << "\n";   // Indented description
    }
    cout << "\nPress Enter to continue...";
    cin.ignore();            // Clear input buffer before waiting
    cin.get();
}

// editTask() – modifies an existing task.
// First shows a list of current tasks, then asks for an ID.
// Entering 0 cancels the operation.
// For each field, the user can leave it blank to keep the current value.
void editTask() {
    if (tasks.empty()) {
        cout << "\nNo tasks to edit.\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return;
    }

    // Show current tasks so the user knows which ID to choose
    cout << "\n--- Current Tasks ---\n";
    for (const auto& t : tasks) {
        string status = t.completed ? "[X]" : "[ ]";
        cout << status << " ID " << t.id << ": " << t.title
             << " (due " << t.dueDate << ")\n";
    }

    cout << "\nEnter task ID to edit (or 0 to cancel): ";
    int id;
    cin >> id;

    if (id == 0) {
        cout << "Editing cancelled.\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return;
    }

    // find_if returns an iterator (like a pointer) to the task with matching ID
    auto it = find_if(tasks.begin(), tasks.end(),
                      [id](const Task& t) { return t.id == id; });
    if (it == tasks.end()) {
        cout << "Task not found.\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return;
    }

    string input;
    cin.ignore();    // Clear the newline left by cin >> id

    cout << "\n--- Edit Task (leave blank to keep current) ---\n";
    cout << "Title [" << it->title << "]: ";
    getline(cin, input);
    if (!input.empty()) it->title = input;

    cout << "Description [" << it->description << "]: ";
    getline(cin, input);
    if (!input.empty()) it->description = input;

    cout << "Due date [" << it->dueDate << "]: ";
    getline(cin, input);
    if (!input.empty()) it->dueDate = input;

    cout << "Completed? (y/n) [current: " << (it->completed ? "yes" : "no") << "]: ";
    getline(cin, input);
    if (!input.empty()) {
        if (tolower(input[0]) == 'y') it->completed = true;
        else if (tolower(input[0]) == 'n') it->completed = false;
        // If user types something else, the value stays unchanged
    }

    saveTasks();   // Write changes to file

    cout << "\nTask updated! Press Enter to continue...";
    cin.get();
}

// deleteTask() – removes a task after confirmation.
// Shows the current task list, asks for an ID (0 to cancel),
// then asks for a final y/n confirmation before deleting.
void deleteTask() {
    if (tasks.empty()) {
        cout << "\nNo tasks to delete.\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return;
    }

    // Display tasks so the user can choose the correct ID
    cout << "\n--- Current Tasks ---\n";
    for (const auto& t : tasks) {
        string status = t.completed ? "[X]" : "[ ]";
        cout << status << " ID " << t.id << ": " << t.title
             << " (due " << t.dueDate << ")\n";
    }

    cout << "\nEnter task ID to delete (or 0 to cancel): ";
    int id;
    cin >> id;

    if (id == 0) {
        cout << "Deletion cancelled.\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return;
    }

    auto it = find_if(tasks.begin(), tasks.end(),
                      [id](const Task& t) { return t.id == id; });
    if (it == tasks.end()) {
        cout << "Task not found.\n";
        cout << "Press Enter to continue...";
        cin.ignore();
        cin.get();
        return;
    }

    cout << "Delete task '" << it->title << "'? (y/n): ";
    char ans;
    cin >> ans;
    if (tolower(ans) == 'y') {
        tasks.erase(it);    // Remove the task from the vector
        saveTasks();        // Update the file
        cout << "Task deleted.\n";
    } else {
        cout << "Deletion cancelled.\n";
    }
    cout << "Press Enter to continue...";
    cin.ignore();   // Discard newline from the y/n answer
    cin.get();
}

// main() – The entry point for the program.
// Loads existing tasks, then enters a loop that displays the menu
// and calls the appropriate function based on user input.
int main() {
    loadTasks();   // Restore tasks from previous sessions

    char choice;
    do {
        // Uncomment the next line if you want the screen to clear each time
        // clearScreen();

        showMenu();          // Display the menu
        cin >> choice;       // Get user's choice

        switch (choice) {
            case '1': createTask(); break;
            case '2': viewTasks();  break;
            case '3': editTask();   break;
            case '4': deleteTask(); break;
            case 'q':
            case 'Q':
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Press Enter to try again...";
                cin.ignore();
                cin.get();
        }
    } while (choice != 'q' && choice != 'Q');   // Loop until user quits

    return 0;   // Successful exit
}
