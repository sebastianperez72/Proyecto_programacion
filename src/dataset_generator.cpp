#include "dataset_generator.h"

#include <stdexcept>
#include <utility>

namespace {
float encode_cell(Cell cell) {
    switch (cell) {
        case Cell::Wall: return 1.0f;
        case Cell::Goal: return 2.0f;
        case Cell::Path:
        case Cell::Start: return 0.0f;
    }
    return 0.0f;
}

Position find_start(const std::vector<std::vector<Cell>>& grid) {
    for (int row = 0; row < static_cast<int>(grid.size()); ++row) {
        for (int col = 0; col < static_cast<int>(grid[row].size()); ++col) {
            if (grid[row][col] == Cell::Start) return {row, col};
        }
    }
    throw std::logic_error("No se encontro el inicio del laberinto");
}

int count_samples(const std::vector<Maze>& mazes) {
    int total = 0;
    for (const auto& maze : mazes) {
        total += static_cast<int>(solve_bfs(maze).size());
    }
    return total;
}

void copy_maze_samples(
    const Maze& maze,
    int view_size,
    int& output_index,
    utec::tf::Tensor<float>& x,
    utec::tf::Tensor<float>& y) {

    const auto path = solve_bfs(maze);
    Position current = find_start(maze.get_grid());

    for (Direction direction : path) {
        const auto view = create_local_view(maze, current, view_size);
        for (int row = 0; row < view_size; ++row) {
            for (int col = 0; col < view_size; ++col) {
                x(output_index, row, col, 0) = view(0, row, col, 0);
            }
        }

        const auto label = direction_one_hot(direction);
        for (int action = 0; action < 4; ++action) {
            y(output_index, action) = label[action];
        }

        current = move_position(current, direction);
        ++output_index;
    }
}
}

utec::tf::Tensor<float> create_local_view(
    const Maze& maze,
    Position agent_position,
    int view_size) {

    if (view_size <= 0 || view_size % 2 == 0) {
        throw std::invalid_argument("view_size debe ser positivo e impar");
    }

    const auto& grid = maze.get_grid();
    utec::tf::Tensor<float> view(utec::tf::Shape{1, view_size, view_size, 1});
    const int radius = view_size / 2;

    for (int local_row = 0; local_row < view_size; ++local_row) {
        for (int local_col = 0; local_col < view_size; ++local_col) {
            const int row = agent_position.row + local_row - radius;
            const int col = agent_position.col + local_col - radius;

            float value = 1.0f;
            if (row >= 0 && row < static_cast<int>(grid.size()) &&
                col >= 0 && col < static_cast<int>(grid[row].size())) {
                value = encode_cell(grid[row][col]);
            }

            view(0, local_row, local_col, 0) = value;
        }
    }

    view(0, radius, radius, 0) = 3.0f;
    return view;
}

std::vector<float> direction_one_hot(Direction direction) {
    std::vector<float> label(4, 0.0f);
    switch (direction) {
        case Direction::Up: label[0] = 1.0f; break;
        case Direction::Down: label[1] = 1.0f; break;
        case Direction::Left: label[2] = 1.0f; break;
        case Direction::Right: label[3] = 1.0f; break;
    }
    return label;
}

MazeDataset generate_dataset(const Maze& maze, int view_size) {
    return generate_dataset(std::vector<Maze>{maze}, view_size);
}

MazeDataset generate_dataset(const std::vector<Maze>& mazes, int view_size) {
    if (mazes.empty()) {
        throw std::invalid_argument("Se necesita al menos un laberinto");
    }
    if (view_size <= 0 || view_size % 2 == 0) {
        throw std::invalid_argument("view_size debe ser positivo e impar");
    }

    const int samples = count_samples(mazes);
    if (samples == 0) {
        throw std::runtime_error("No se encontraron movimientos para generar el dataset");
    }

    utec::tf::Tensor<float> x(utec::tf::Shape{samples, view_size, view_size, 1});
    utec::tf::Tensor<float> y(utec::tf::Shape{samples, 4});

    int output_index = 0;
    for (const auto& maze : mazes) {
        copy_maze_samples(maze, view_size, output_index, x, y);
    }

    return MazeDataset{std::move(x), std::move(y)};
}
