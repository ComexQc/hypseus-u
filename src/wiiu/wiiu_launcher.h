#ifndef WIIU_LAUNCHER_H
#define WIIU_LAUNCHER_H

#include <string>
#include <vector>

// Shows the game picker. Changes the current directory to SD:/hypseus.
// Returns true and fills args (without argv[0]) when a game was chosen,
// false when the user quit.
bool wiiu_launcher(std::vector<std::string> &args);

#endif
