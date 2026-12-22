#pragma once
#include "model.h"
namespace worlds {
struct Gallery {
 Scene current{};
 std::vector<Scene> favorites;
 int choice=-1;
 bool shuffle=false,dayCycle=false,seasonal=false;
 bool show(HWND owner);
};
}
