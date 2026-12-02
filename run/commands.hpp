#ifndef LAB4_RUN_COMMANDS_H_
#define LAB4_RUN_COMMANDS_H_

#include <functional>
#include <string>

class Command {
 public:
  // Constructs a command with its task, description, and task number.
  Command(std::function<void()> task_function, std::string description,
          double task_number);

  // Executes the task associated with this command.
  void UseCommand();

  // Returns the command description.
  std::string get_description() const;

  // Returns the task number.
  double get_task_number() const;

 private:
  std::function<void()> task_function_;
  std::string description_;
  double task_number_;
};

#endif  // LAB4_RUN_COMMANDS_H_
