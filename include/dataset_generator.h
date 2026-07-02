#ifndef DATASET_GENERATOR_H
#define DATASET_GENERATOR_H

#include <vector>
#include "bfs_solver.h"
#include "utec/algebra/tensor_backend.h"

struct MazeDataset {
    utec::tf::Tensor<float> x;
    utec::tf::Tensor<float> y;
};

utec::tf::Tensor<float> create_local_view(
    const Maze& maze,
    Position agent_position,
    int view_size = 5);

std::vector<float> direction_one_hot(Direction direction);

MazeDataset generate_dataset(const Maze& maze, int view_size = 5);
MazeDataset generate_dataset(const std::vector<Maze>& mazes, int view_size = 5);

#endif
