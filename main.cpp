#include "run/run.hpp"
#include "tasks/classes.hpp"

#include <vector>

void Run() {
  std::vector<Command*> commands{
      new Command(Task, "Time Task", 1.1),
  };

  RunCommands lab = RunCommands(commands);
  lab.Run();
}

int main() { Run(); }
