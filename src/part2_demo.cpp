#include "part2_demo.h"

#include <iostream>
#include "bfs_solver.h"
#include "dataset_generator.h"

namespace {
const char* direction_name(Direction direction) {
    switch (direction) {
        case Direction::Up: return "Arriba";
        case Direction::Down: return "Abajo";
        case Direction::Left: return "Izquierda";
        case Direction::Right: return "Derecha";
    }
    return "Desconocida";
}
}

void run_part2_demo(const Maze& maze) {
    const auto path = solve_bfs(maze);

    std::cout << "\n--- Parte 2: BFS y dataset ---\n";
    std::cout << "Ruta mas corta (" << path.size() << " movimientos):\n";
    for (Direction direction : path) {
        std::cout << "- " << direction_name(direction) << '\n';
    }

    const auto dataset = generate_dataset(maze, 5);
    std::cout << "Shape de X: " << dataset.x.shape() << '\n';
    std::cout << "Shape de Y: " << dataset.y.shape() << '\n';
    std::cout << "--------------------------------\n";
}
