#include "bfs_solver.h"

#include <algorithm>
#include <queue>
#include <stdexcept>

namespace {
Position find_cell(const std::vector<std::vector<Cell>>& grid, Cell target) {
    for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
        for (int col = 0; col < static_cast<int>(grid[row].size()); ++col) {
            if (grid[row][col] == target) {
                return {row, col};
            }
        }
    }
    throw std::logic_error("No se encontro la celda requerida en el laberinto");
}

bool is_inside(const std::vector<std::vector<Cell>>& grid, Position position) {
    return position.row >= 0 && position.row < static_cast<int>(grid.size()) &&
           position.col >= 0 && position.col < static_cast<int>(grid[position.row].size());
}
}

Position move_position(Position position, Direction direction) {
    switch (direction) {
        case Direction::Up: --position.row; break;
        case Direction::Down: ++position.row; break;
        case Direction::Left: --position.col; break;
        case Direction::Right: ++position.col; break;
    }
    return position;
}

std::vector<Direction> solve_bfs(const Maze& maze) {
    const auto& grid = maze.get_grid();
    if (grid.empty() || grid.front().empty()) {
        throw std::invalid_argument("El laberinto esta vacio");
    }

    const Position start = find_cell(grid, Cell::Start);
    const Position goal = find_cell(grid, Cell::Goal);
    const int rows = static_cast<int>(grid.size());

    std::vector<std::vector<bool>> visited(rows);
    std::vector<std::vector<Position>> parent(rows);
    std::vector<std::vector<Direction>> parent_direction(rows);

    for (int row = 0; row < rows; ++row) {
        const int cols = static_cast<int>(grid[row].size());
        visited[row].assign(cols, false);
        parent[row].assign(cols, Position{-1, -1});
        parent_direction[row].assign(cols, Direction::Up);
    }

    std::queue<Position> pending;
    pending.push(start);
    visited[start.row][start.col] = true;

    const Direction directions[] = {
        Direction::Up,
        Direction::Down,
        Direction::Left,
        Direction::Right
    };

    while (!pending.empty()) {
        Position current = pending.front();
        pending.pop();

        if (current == goal) {
            break;
        }

        for (Direction direction : directions) {
            Position next = move_position(current, direction);
            if (!is_inside(grid, next)) continue;
            if (visited[next.row][next.col]) continue;
            if (grid[next.row][next.col] == Cell::Wall) continue;

            visited[next.row][next.col] = true;
            parent[next.row][next.col] = current;
            parent_direction[next.row][next.col] = direction;
            pending.push(next);
        }
    }

    if (!visited[goal.row][goal.col]) {
        throw std::runtime_error("El laberinto no tiene una ruta hasta la meta");
    }

    std::vector<Direction> path;
    Position current = goal;
    while (!(current == start)) {
        Direction direction = parent_direction[current.row][current.col];
        path.push_back(direction);
        current = parent[current.row][current.col];
    }

    std::reverse(path.begin(), path.end());
    return path;
}
