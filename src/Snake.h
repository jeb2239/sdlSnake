#pragma once
#include <deque>
#include <utility>

struct Snake {

  std::deque<std::pair<int, int>> tail;
  std::pair<int, int> head;
  std::pair<int, int> direction;
  bool extend = false;
};