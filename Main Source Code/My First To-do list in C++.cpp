#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>

struct Task
{
    std::string name;
    int priority;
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
              << "5.Edit task\n"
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

bool tryParseInt(const std::string &str, int &outNumber)
{
    try
    {
        size_t pos = 0;
        int temp = std::stoi(str, &pos);

        if (pos != str.length())
        {
            return false;
        }

        outNumber = temp;
        return true;
    }
    catch (const std::exception &)
    {
        return false;
    }
}

void add_task()
{
    std::string input1;
    std::string input2;
    int index2 = 0;
    std::cout << "Please enter your task title here (type '0' to exit): \n";
    while (true)
    {
        std::cout << "> ";
        std::getline(std::cin >> std::ws, input1);
        if (input1 == "0")
            break;

        if (!isblank(input1))
        {
            std::cout << "Please enter the priority (1=Low, 2=Med, 3=High)\n";
            std::cout << "> ";
            std::getline(std::cin >> std::ws, input2);

            if (!isblank(input2) && tryParseInt(input2, index2) && index2 > 0 && index2 < 4)
            {
                tasks.push_back({input1, index2});
                std::cout << "Task: " << "'" << input1 << "'" << " Added!\n";
            }

            else
            {
                std::cout << "Invalid input, please enter your task title again!\n";
            }
        }
        else if (isblank(input1))
        {
            std::cout << "Invalid input, please try again!\n";
            continue;
        }
    }
}

void view_tasks()
{
    std::cout << "--------------YOUR TASKS--------------\n";
    {
        for (size_t i = 0; i < tasks.size(); ++i)
        {
            if (!tasks[i].done)
            {
                if (tasks[i].priority == 1)
                    std::cout << (i + 1) << ". " << tasks[i].name << " --- " << "has not done yet --- " << "Priority: Low\n";
                else if (tasks[i].priority == 2)
                    std::cout << (i + 1) << ". " << tasks[i].name << " --- " << "has not done yet --- " << "Priority: Medium\n";
                else if (tasks[i].priority == 3)
                    std::cout << (i + 1) << ". " << tasks[i].name << " --- " << "has not done yet --- " << "Priority: High\n";
            }
            else if (tasks[i].done)
            {
                if (tasks[i].priority == 1)
                    std::cout << (i + 1) << ". " << tasks[i].name << " --- " << "done --- " << "Priority: Low\n";
                else if (tasks[i].priority == 2)
                    std::cout << (i + 1) << ". " << tasks[i].name << " --- " << "done --- " << "Priority: Medium\n";
                else if (tasks[i].priority == 3)
                    std::cout << (i + 1) << ". " << tasks[i].name << " --- " << "done --- " << "Priority: High\n";
            }
        }
    }
}

void delete_task()
{
    view_tasks();
    std::string input;
    int index = 0;
    std::cout << "Enter task you want to delete (type '0' to exit): \n";
    while (true)
    {
        std::cout << "> ";
        std::getline(std::cin >> std::ws, input);
        if (tryParseInt(input, index))
        {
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
        else
        {
            std::cout << "Invalid input, please try again!\n";
        }
    }
}

void mark_task()
{
    view_tasks();
    int index = 0;
    std::string input;
    std::cout << "Enter task you want to mark as completed (type '0' to exit): \n";
    while (true)
    {
        std::cout << "> ";
        std::getline(std::cin >> std::ws, input);
        if (tryParseInt(input, index))
        {
            if (index == 0)
                break;
            else if (index > 0 && index <= tasks.size())
            {
                tasks[index - 1].done = true;
                view_tasks();
                std::cout << "Task number " << index << " has been marked as completed!\n";
            }
            else
                std::cout << "Invalid task number\n";
            if (allCompleted(tasks))
            {
                std::cout << "All task has been marked as completed.\n";
                break;
            }
        }
        else
        {
            std::cout << "Invalid input, please try again!\n";
        }
    }
}

void edit_task()
{
    view_tasks();
    int index1 = 0;
    int index2 = 0;
    int index3 = 0;
    std::string taskindex;
    std::string newname;
    std::string type;
    std::string newpriority;
    std::cout << "Enter task you want to edit (type '0' to exit): \n";
    while (true)
    {
        std::cout << "> ";
        std::getline(std::cin >> std::ws, taskindex);
        if (tryParseInt(taskindex, index1))
        {
            if (index1 == 0)
                break;
            else if (index1 > 0 && index1 <= tasks.size())
            {
                std::cout << "Enter what you want to edit\n1.Task name\n2.Task priority\n> ";
                std::getline(std::cin >> std::ws, type);
                if (tryParseInt(type, index2))
                {
                    if (index2 > 0 && index2 <= 2 && index2 == 1)
                    {
                        std::cout << "Enter your new task title here: ";
                        std::getline(std::cin >> std::ws, newname);
                        tasks[index1 - 1].name = newname;
                        view_tasks();
                        std::cout << "Task number '" << index1 << "' has been edited into '" << newname << "'\n";
                    }
                    else if (index2 > 0 && index2 <= 2 && index2 == 2)
                    {
                        std::cout << "Enter your new task priority here (1=Low, 2=Med, 3=High): ";
                        std::getline(std::cin >> std::ws, newpriority);
                        if (tryParseInt(newpriority, index3))
                        {
                            if (index3 > 0 && index3 <= 3)
                            {
                                tasks[index1 - 1].priority = index3;
                                view_tasks();
                                if (index3 == 1)
                                {
                                    std::cout << "Task number '" << index1 << "' has been change into priority '" << "low" << "'\n";
                                }
                                else if (index3 = 2)
                                {
                                    std::cout << "Task number '" << index1 << "' has been change into priority '" << "medium" << "'\n";
                                }
                                else if (index3 = 3)
                                {
                                    std::cout << "Task number '" << index1 << "' has been change into priority '" << "high" << "'\n";
                                }
                            }
                            else
                                std::cout << "Invalid input1, please enter your input over again!\n";
                        }
                        else
                        {
                            std::cout << "Invalid input2, please enter your input over again!\n";
                        }
                    }
                    else
                    {
                        std::cout << "Invalid input3, please enter your input over again!\n";
                    }
                }
                else
                {
                    std::cout << "Invalid input4, please enter your input over again!\n";
                }
            }
            else
            {
                std::cout << "Invalid input5, please enter your input over again!\n";
            }
        }
        else
        {
            std::cout << "Invalid input6, please enter your input over again!\n";
        }
    }
}

int main()
{
    std::string input;
    int index = 0;
    while (true)
    {
        show_menu();
        std::getline(std::cin >> std::ws, input);
        if (tryParseInt(input, index) && index > 0 && index <= 6)
        {
            if (index == 1)
                add_task();
            else if (index == 2)
            {
                if (tasks.empty())
                {
                    std::cout << "No tasks yet.\n";
                    continue;
                }
                else
                    view_tasks();
            }
            else if (index == 3)
            {
                if (tasks.empty())
                {
                    std::cout << "No tasks yet\n";
                    continue;
                }
                else
                    delete_task();
            }
            else if (index == 4)
            {
                if (tasks.empty())
                {
                    std::cout << "No tasks yet\n";
                    continue;
                }
                else if (allCompleted(tasks))
                {
                    std::cout << "All tasks has been marked as completed\n";
                    continue;
                }
                else
                    mark_task();
            }
            else if (index == 5)
            {
                if (tasks.empty())
                {
                    std::cout << "No tasks yet\n";
                    continue;
                }
                else
                    edit_task();
            }
            else if (index == 6)
            {
                std::cout << "GoodBye!";
                return 0;
            }
        }
        else
        {
            std::cout << "Invalid input, please try again!\n";
        }
    }
}
