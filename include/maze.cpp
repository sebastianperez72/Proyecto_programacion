#include "maze.h"

// --- CONSTRUCTOR ---
Maze::Maze(int rows, int cols) : rows_(rows), cols_(cols), step_count_(0) {
    // Inicializa la cuadrícula llena de paredes por defecto
    grid_.resize(rows, std::vector<Cell>(cols, Cell::Wall));
    start_pos_ = {0, 0};
    goal_pos_ = {rows - 1, cols - 1};
    agent_pos_ = start_pos_;
}

// --- GENERACIÓN ESTÁTICA ---
void Maze::generate_static_test() {
    // Redefinimos el tamaño a 5x5 para este test específico
    rows_ = 5;
    cols_ = 5;
    
    // Dibujamos el mapa a mano (como si fuera arte ASCII)
    grid_ = {
        {Cell::Start, Cell::Path, Cell::Wall, Cell::Wall, Cell::Wall},
        {Cell::Wall,  Cell::Path, Cell::Path, Cell::Path, Cell::Wall},
        {Cell::Wall,  Cell::Wall, Cell::Wall, Cell::Path, Cell::Wall},
        {Cell::Wall,  Cell::Path, Cell::Path, Cell::Path, Cell::Wall},
        {Cell::Wall,  Cell::Path, Cell::Wall, Cell::Goal, Cell::Wall}
    };
    
    // Configuramos las posiciones iniciales según el mapa de arriba
    start_pos_ = {0, 0};
    goal_pos_ = {4, 3}; 
    agent_pos_ = start_pos_;
    step_count_ = 0;
}

// Dejaremos esto vacío por ahora para que el código compile
void Maze::generate_random_dfs() {
    std::cout << "[Info] Generacion aleatoria DFS pendiente...\n";
}

// --- FÍSICAS Y REGLAS ---
bool Maze::move_agent(Direction dir) {
    Position next_pos = agent_pos_;
    
    // 1. Proyectar a dónde nos queremos mover
    switch (dir) {
        case Direction::Up:    next_pos.row--; break;
        case Direction::Down:  next_pos.row++; break;
        case Direction::Left:  next_pos.col--; break;
        case Direction::Right: next_pos.col++; break;
    }

    // 2. Comprobar límites (no salirse de la matriz)
    if (next_pos.row < 0 || next_pos.row >= rows_ || 
        next_pos.col < 0 || next_pos.col >= cols_) {
        return false; // Movimiento inválido (borde del mundo)
    }

    // 3. Comprobar colisiones (no atravesar paredes)
    if (grid_[next_pos.row][next_pos.col] == Cell::Wall) {
        return false; // Movimiento inválido (pared)
    }

    // 4. Si pasamos todas las pruebas, actualizamos al agente
    agent_pos_ = next_pos;
    step_count_++;
    return true;
}

// --- UTILIDADES ---
void Maze::print() const {
    for (int r = 0; r < rows_; ++r) {
        for (int c = 0; c < cols_; ++c) {
            Position current{r, c};
            
            // Priorizamos dibujar al agente si está en esta celda
            if (current == agent_pos_) {
                std::cout << "A "; // A = Agente
            } else if (grid_[r][c] == Cell::Wall) {
                std::cout << "# "; // # = Pared
            } else if (grid_[r][c] == Cell::Start) {
                std::cout << "S "; // S = Inicio
            } else if (grid_[r][c] == Cell::Goal) {
                std::cout << "G "; // G = Meta (Goal)
            } else {
                std::cout << ". "; // . = Camino
            }
        }
        std::cout << "\n";
    }
    std::cout << "Pasos: " << step_count_ << "\n";
    if (has_reached_goal()) {
        std::cout << "¡META ALCANZADA!\n";
    }
    std::cout << "-------------------\n";
}