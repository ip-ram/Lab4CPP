#ifndef LAB4_RUN_RUN_H_
#define LAB4_RUN_RUN_H_

#include "../run/commands.hpp"

#include <vector>

class RunCommands {
 public:
  // Constructs the task manager with the available commands.
  explicit RunCommands(std::vector<Command*> commands);

  // Prints the descriptions of the available commands.
  void PrintDescription() const;

  // Executes the selected command.
  void ChooseFunction(int number_of_function) const;

  // Runs the task manager.
  int Run() const;

 private:
  std::vector<Command*> commands_;
};

#endif  // LAB4_RUN_RUN_H_
