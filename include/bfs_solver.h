#ifndef BFS_SOLVER_H
#define BFS_SOLVER_H
#include <vector>
#include "maze.h"

std::vector<Direction> solve_bfs(const Maze& maze);
Position move_position(Position position, Direction direction);

#endif
