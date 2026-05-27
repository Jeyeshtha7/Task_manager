#include <iostream>
#include <string>
#include <limits>
#include "TaskManager.h"

// ── Input helpers ─────────────────────────────────────────────────────────────

int getInt(const std::string& prompt) {
    int v;
    while (true) {
        std::cout << prompt;
        if (std::cin >> v) { std::cin.ignore(); return v; }
        std::cout << "  Invalid input. Please enter a number.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string getLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

Priority pickPriority() {
    std::cout << "  Priority  1=LOW  2=MEDIUM  3=HIGH: ";
    int c; std::cin >> c; std::cin.ignore();
    if (c == 3) return Priority::HIGH;
    if (c == 2) return Priority::MEDIUM;
    return Priority::LOW;
}

Status pickStatus() {
    std::cout << "  Status  1=TODO  2=IN_PROGRESS  3=DONE: ";
    int c; std::cin >> c; std::cin.ignore();
    if (c == 3) return Status::DONE;
    if (c == 2) return Status::IN_PROGRESS;
    return Status::TODO;
}

// ── Menu rendering ────────────────────────────────────────────────────────────

void printHeader() {
    std::cout << "\n========================================\n";
    std::cout <<   "     Task Management System v1.0        \n";
    std::cout <<   "========================================\n";
}

void printMenu() {
    std::cout << "\n-- TASKS --------------------------------\n";
    std::cout << "  1. Add task          2. Delete task\n";
    std::cout << "  3. Update status     4. Update priority\n";
    std::cout << "  5. Assign task       6. Task details\n";
    std::cout << "  7. List all tasks\n";
    std::cout << "\n-- FILTER -------------------------------\n";
    std::cout << "  8. Filter by status  9. Filter by priority\n";
    std::cout << " 10. Filter by user   11. Filter by project\n";
    std::cout << "\n-- USERS --------------------------------\n";
    std::cout << " 12. Add user         13. Delete user\n";
    std::cout << " 14. List all users\n";
    std::cout << "\n-- PROJECTS -----------------------------\n";
    std::cout << " 15. Add project      16. Delete project\n";
    std::cout << " 17. Add task to project\n";
    std::cout << " 18. List all projects  19. Project details\n";
    std::cout << "\n  0. Save & Exit\n";
    std::cout << "----------------------------------------\n";
    std::cout << "Choice: ";
}

// ── Main ──────────────────────────────────────────────────────────────────────

int main() {
    printHeader();
    std::cout << "Loading saved data...\n";

    TaskManager tm;

    int choice;
    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore();

        switch (choice) {

        // ── Tasks ─────────────────────────────────────────────────
        case 1: {
            std::string title    = getLine("  Title: ");
            std::string desc     = getLine("  Description: ");
            Priority    priority = pickPriority();
            std::string deadline = getLine("  Deadline (YYYY-MM-DD, or blank): ");
            int uid = getInt("  Assign to user ID (-1 = none): ");
            tm.addTask(title, desc, priority, deadline, uid);
            break;
        }
        case 2:
            tm.deleteTask(getInt("  Task ID to delete: "));
            break;
        case 3:
            tm.updateTaskStatus(getInt("  Task ID: "), pickStatus());
            break;
        case 4:
            tm.updateTaskPriority(getInt("  Task ID: "), pickPriority());
            break;
        case 5:
            tm.assignTask(getInt("  Task ID: "), getInt("  User ID: "));
            break;
        case 6:
            tm.showTaskDetails(getInt("  Task ID: "));
            break;
        case 7:
            tm.listAllTasks();
            break;

        // ── Filter ────────────────────────────────────────────────
        case 8:
            tm.filterByStatus(pickStatus());
            break;
        case 9:
            tm.filterByPriority(pickPriority());
            break;
        case 10:
            tm.filterByUser(getInt("  User ID: "));
            break;
        case 11:
            tm.filterByProject(getInt("  Project ID: "));
            break;

        // ── Users ─────────────────────────────────────────────────
        case 12:
            tm.addUser(getLine("  Name: "), getLine("  Email: "));
            break;
        case 13:
            tm.deleteUser(getInt("  User ID to delete: "));
            break;
        case 14:
            tm.listAllUsers();
            break;

        // ── Projects ─────────────────────────────────────────────
        case 15:
            tm.addProject(getLine("  Project name: "),
                          getLine("  Description: "),
                          getLine("  Deadline (YYYY-MM-DD): "));
            break;
        case 16:
            tm.deleteProject(getInt("  Project ID to delete: "));
            break;
        case 17:
            tm.addTaskToProject(getInt("  Task ID: "), getInt("  Project ID: "));
            break;
        case 18:
            tm.listAllProjects();
            break;
        case 19:
            tm.showProjectDetails(getInt("  Project ID: "));
            break;

        case 0:
            std::cout << "Saving data... Goodbye!\n";
            return 0;

        default:
            std::cout << "Invalid choice. Try again.\n";
        }
    }
}
