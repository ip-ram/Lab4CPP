#include "run.hpp"

#include <iostream>
#include <limits>
#include <string>
#include <utility>

RunCommands::RunCommands(std::vector<Command*> commands)
    : commands_(std::move(commands)) {}

void RunCommands::PrintDescription() const {
  for (int i = commands_.size(), count = 0; i != 0; i -= 1, count += 1) {
    std::string description = commands_[count]->get_description();
    std::cout << count + 1 << ": Task "
              << commands_[count]->get_task_number() << " Description"
              << description << std::endl;
  }
}

void RunCommands::ChooseFunction(int number_of_function) const {
  commands_[number_of_function]->UseCommand();
}

int RunCommands::Run() const {
  bool user_option = true;
  std::cout << "welcome to lab task manager" << std::endl;

  while (user_option) {
    std::cout << std::endl;
    std::cout << "0. close program" << std::endl;
    PrintDescription();
    std::cout << "choose the task (0-" << commands_.size() << "): ";
    int choosen_task;
    std::cin >> choosen_task;

    if (choosen_task > 0 && choosen_task <= commands_.size()) {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << std::endl << "[===- taks №"
                << commands_[choosen_task - 1]->get_task_number()
                << " -===]" << std::endl;
      ChooseFunction(choosen_task - 1);
      std::cout << "[===- end of task -===]" << std::endl;
    } else {
      return 1;
    }
  }
  return 1;
}
