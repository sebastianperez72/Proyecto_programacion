#include <iostream>
#include "utec/algebra/shape.h"
#include "utec/algebra/tensor_backend.h"
#include "utec/algebra/tensor_ops.h"
#include "utec/nn/nn_ops.h"
#include "maze.h"

using namespace utec::tf;

int main() {
    Maze mi_laberinto(5, 5);
    mi_laberinto.generate_static_test();

    std::cout << "Estado Inicial:\n";
    mi_laberinto.print();

    // Intentemos un movimiento inválido (Hacia arriba, chocará con el borde)
    mi_laberinto.move_agent(Direction::Up);

    // Movimientos para resolver parte del laberinto 5x5 estático
    mi_laberinto.move_agent(Direction::Right);
    mi_laberinto.move_agent(Direction::Down);
    mi_laberinto.move_agent(Direction::Right);

    std::cout << "Despues de moverse:\n";
    mi_laberinto.print();

    return 0;
}