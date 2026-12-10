#pragma once
#include <string>
#include <vector>
#include <utility>

namespace planner {
using Grid = std::vector<std::vector<int>>;
using Cell = std::pair<int,int>;
struct Labeled { std::vector<std::vector<int>> id; int count=0; };
struct Result {
  bool applicable=false; int length=-1, islands=0;
  std::vector<Cell> path;
  long long explored=0, pushes=0, checks=0, collisions=0;
  double milliseconds=0; long long memory_bytes=0;
  std::string algorithm;
};
bool validate(const Grid&, std::string&);
Labeled label_islands(const Grid&);
Result repeated_bfs(const Grid&);
Result multisource_bfs(const Grid&);
Result oracle(const Grid&);
}
