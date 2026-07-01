//
// Created by sebpe on 01/07/2026.
//

#ifndef FEATURE_1_MAZE_H
#define FEATURE_1_MAZE_H

#include <vector>
#include <iostream>

// Tipos de celdas en el laberinto
enum class Cell {
    Path,  // 0: Camino libre
    Wall,  // 1: Pared
    Start, // 2: Punto de inicio
    Goal   // 3: Salida/Meta
};

// Direcciones que el agente o la red neuronal pueden decidir tomar
enum class Direction {
    Up,
    Down,
    Left,
    Right
};

// Estructura auxiliar para manejar coordenadas fácilmente
struct Position {
    int row;
    int col;

    // Operador para comparar si dos posiciones son exactamente iguales
    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }
};

class Maze {
private:
    std::vector<std::vector<Cell>> grid_;
    Position start_pos_;
    Position goal_pos_;
    Position agent_pos_;

    int rows_;
    int cols_;
    int step_count_;

public:
    // Constructor: define el tamaño del laberinto
    Maze(int rows, int cols);

    // --- MÉTODOS DE GENERACIÓN ---
    // Crea un mapa predefinido y pequeño (ideal para las primeras pruebas)
    void generate_static_test();
    // Genera un laberinto aleatorio usando Depth-First Search
    void generate_random_dfs();

    // --- MÉTODOS DE FÍSICAS Y REGLAS ---
    // Mueve al agente. Retorna 'true' si fue válido, 'false' si chocó con pared.
    bool move_agent(Direction dir);

    // --- GETTERS ---
    // Estos métodos serán cruciales para que tus compañeros conecten la red neuronal
    bool has_reached_goal() const { return agent_pos_ == goal_pos_; }
    int get_step_count() const { return step_count_; }
    Position get_agent_position() const { return agent_pos_; }

    // Expone la cuadrícula para que tus compañeros la conviertan a un Tensor
    const std::vector<std::vector<Cell>>& get_grid() const { return grid_; }

    // --- UTILIDADES ---
    // Dibuja el laberinto en la consola (con paredes, camino y agente)
    void print() const;
};

#endif //FEATURE_1_MAZE_H