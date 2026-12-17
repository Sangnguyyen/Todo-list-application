#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

struct Task
{
    std::string name;
    bool done = false;
};

std::vector<Task> tasks;

void show_menu()
{
    std::cout << "\n--- To-Do List ---\n"
              << "1.Add Task\n"
              << "2.View Tasks\n"
              << "3.Delete Task\n"
              << "4.Mark task as complete\n"
              << "5.Havent Think about this yet\n"
              << "6.Exit\n"
              << "Choose an option: ";
}

bool isblank(std::string str)
{
    return std::all_of(str.begin(), str.end(), [](char c)
                       { return std::isspace(c); });
}

bool allCompleted(std::vector<Task> tasks)
{
    return std::all_of(tasks.begin(), tasks.end(), [](const Task &task)
                       { return task.done; });
}

void add_task()
{
    std::string input;
    std::cout << "Please enter your task here (type '0' to exit): \n";
    while (true)
    {
        std::cout << "> ";
        std::getline(std::cin >> std::ws, input);
        if (input == "0")
            break;

        if (!isblank(input))
        {
            tasks.push_back({input});
            std::cout << "Task: " << "'" << input << "'" << " Added!\n";
        }
        else if (isblank(input))
        {
            std::cout << "Please enter a valid input!";
            continue;
        }
    }
}

void view_tasks()
{
    {
        for (int i = 0; i < tasks.size(); ++i)
        {
            if (!tasks[i].done)
                std::cout << (i + 1) << ". " << tasks[i].name << " --- " << "has not complete.\n";
            else if (tasks[i].done)
                std::cout << (i + 1) << ". " << tasks[i].name << " --- " << "completed.\n";
        }
    }
}

void delete_task()
{
    view_tasks();
    int index;
    std::cout << "Enter task you want to delete (type '0' to exit): ";
    while (true)
    {
        std::cin >> index;

        if (index == 0)
            break;

        if (index > 0 && index <= tasks.size())
        {
            tasks.erase(tasks.begin() + index - 1);
            view_tasks();
            std::cout << "Task number " << index << " has been deleted!\n";
        }
        else
            std::cout << "Invalid task number\n";
        if (tasks.size() == 0)
        {
            std::cout << "No more task!\n";
            break;
        }
    }
}

void mark_task()
{
    view_tasks();
    int index;
    std::cout << "Enter task you want to mark as completed (type '0' to exit): ";
    while (true)
    {
        std::cin >> index;

        if (index == 0)
            break;

        if (index > 0 && index <= tasks.size())
        {
            tasks[index - 1].done = true;
            view_tasks();
            std::cout << "Task number " << index << " has been marked as completed!\n";
        }
        else
            std::cout << "Invalid task number\n";
        if (allCompleted)
        {
            std::cout << "All task has been marked as completed.\n";
        }
    }
}

int main()
{
    int choice = 0;
    while (true)
    {
        show_menu();
        std::cin >> choice;
        if (choice == 1)
            add_task();
        else if (choice == 2)
        {
            if (tasks.empty())
            {
                std::cout << "No tasks yet.\n";
                continue;
            }
            else
                view_tasks();
        }
        else if (choice == 3)
        {
            if (tasks.empty())
            {
                std::cout << "No tasks yet\n";
                continue;
            }
            else
                delete_task();
        }
        else if (choice == 4)
        {
            mark_task();
        }
        else if (choice == 6)
        {
            std::cout << "GoodBye!";
            return 0;
        }
    }
}
