#include "commands.hpp"

#include <utility>

Command::Command(std::function<void()> task_function,
                 std::string description, double task_number)
    : task_function_(std::move(task_function)),
      description_(std::move(description)),
      task_number_(task_number) {}

void Command::UseCommand() { task_function_(); }

std::string Command::get_description() const { return description_; }

double Command::get_task_number() const { return task_number_; }
