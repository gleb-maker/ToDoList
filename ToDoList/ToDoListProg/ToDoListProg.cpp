#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <cstdlib>   
#include <limits>
#include <Windows.h>

using namespace std;

struct Task {
    string title;
    bool done;
};

vector<Task> tasks;

// ---------- Additional functions ----------
void clearScreen() {
    system("cls"); // clear console (Windows)
}

void pause() {
    cout << "\nPress Enter to continues...";
	cin.get();
}

// ---------- File manage ----------
void loadTasks() {
    ifstream file("tasks.txt");
    if (!file.is_open()) return;

    tasks.clear();
    string title;
    bool done;

    while (getline(file, title)) {
        file >> done;
        file.ignore();
        tasks.push_back({ title, done });
    }
    file.close();
}

void saveTasks() {
    ofstream file("tasks.txt");
    for (auto& t : tasks) {
        file << t.title << "\n" << t.done << "\n";
    }
    file.close();
}

// ---------- print list ----------
void printTasks() {
    if (tasks.empty()) {
        cout << "List empty.\n";
        return;
    }

    for (size_t i = 0; i < tasks.size(); i++) {
        cout << i + 1 << ". "
            << (tasks[i].done ? "[✓] " : "[ ] ")
            << tasks[i].title << "\n";
    }
}

void showTasks() {
    clearScreen();
    cout << "=== TASKS LIST ===\n\n";
    printTasks();
    pause();
}

// ---------- logic of the program ----------
void addTask() {
    clearScreen();
    cout << "Enter task:\n> ";
    string title;
    getline(cin, title);

    tasks.push_back({ title, false });
    saveTasks();

    cout << "\nTask added.";
    pause();
}

void markDone() {
    clearScreen();
    cout << "=== CANCEL ACTION ===\n\n";
    printTasks();

    cout << "\nEnter number of the task: ";
    int n;
    cin >> n;
    cin.ignore();

    if (n > 0 && n <= tasks.size()) {
        tasks[n - 1].done = true;
        saveTasks();
        cout << "\nTask marked as complete";
    }
    else {
        cout << "\nWrong number.";
    }
    pause();
}

void deleteTask() {
    clearScreen();
    cout << "=== DELETE TASK ===\n\n";
    printTasks();

    cout << "\nEnter the task number to delete: ";
    int n;
    cin >> n;
    cin.ignore();

    if (n > 0 && n <= tasks.size()) {
        tasks.erase(tasks.begin() + n - 1);
        saveTasks();
        cout << "\nЗадача удалена.";
    }
    else {
        cout << "\nНеверный номер.";
    }
    pause();
}

// ---------- main ----------
int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    loadTasks();

    while (true) {
        clearScreen();

        cout << "===== TO DO LIST =====\n\n";
        cout << "1. Show tasks\n";
        cout << "2. Add task\n";
        cout << "3. Mark as complete\n";
        cout << "4. Delete task\n";
        cout << "0. Exit\n\n";
        cout << "Choose: ";

        int choice;
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1: showTasks(); break;
        case 2: addTask(); break;
        case 3: markDone(); break;
        case 4: deleteTask(); break;
        case 0: return 0;
        default:
            cout << "Wrong enter.";
            pause();
        }
    }
}
