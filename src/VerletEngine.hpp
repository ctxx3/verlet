#pragma once

#include "Ball.hpp"
#include <SFML/Graphics.hpp>
#include <array>
#include <cstdint>
#include <future>
#include <memory>
#include <thread>
#include <vector>

class VerletEngine {
public:
  std::vector<std::unique_ptr<Ball>> circles;
  Vector2f w_size;
  static constexpr std::size_t num_balls = 12000;
  static constexpr int steps = 8;
  static constexpr unsigned size = 2;

  VerletEngine(Vector2u window_size) {
    numThreads = std::thread::hardware_concurrency();
    grid_size = 5;
    updateSize(window_size);
  }
  void updateSize(Vector2u newSize) {
    w_size = Vector2f(newSize);
    numCellsX = newSize.x / grid_size + 1;
    numCellsY = newSize.y / grid_size + 1;

    threadCells = numCellsX * numCellsY / numThreads;

    grid = std::vector<std::vector<std::vector<Ball *>>>(
        numCellsX, std::vector<std::vector<Ball *>>(numCellsY));

    std::vector<std::vector<std::vector<Ball *>>> list(
        numCellsX, std::vector<std::vector<Ball *>>(numCellsY));
    grid.swap(list);

    unsigned maxDimension = std::max(newSize.x, newSize.y);
    grid_lookup.resize(maxDimension);
    for (unsigned i = 0; i < maxDimension; i++) {
      grid_lookup[i] = i / grid_size;
    }
  }

  void updatePhysics(float dt) {

    for (int k = 0; k < steps; k++) {
      // clear grid
      for (auto &column : grid) {
        for (auto &cell : column) {
          cell.clear();
        }
      }
      // Populate grid
      for (auto &ballPtr : circles) {
        std::uint16_t posX = (std::uint16_t)ballPtr->position_current.x;
        std::uint16_t posY = (std::uint16_t)ballPtr->position_current.y;
        if (posX < w_size.x && posY < w_size.y)
          grid[grid_lookup[posX]][grid_lookup[posY]].push_back(ballPtr.get());
        else
          grid[0][0].push_back(ballPtr.get());
      }

      // calculate collisions and constraints async for even cells
      for (unsigned i = 0; i < numThreads; i++) {
        unsigned startCell = i * threadCells;
        unsigned endCell = std::min((i + 1) * threadCells, numCellsX * numCellsY);
        if (startCell % 2 == 0) // if startCell is even
        {
          futures.push_back(std::async(std::launch::async, &VerletEngine::worker,
                                       this, startCell, endCell));
        }
      }
      // wait for all tasks to finish
      waitForWorkers();

      // calculate collisions and constraints async for odd cells
      for (unsigned i = 0; i < numThreads; i++) {
        unsigned startCell = i * threadCells;
        unsigned endCell = std::min((i + 1) * threadCells, numCellsX * numCellsY);
        if (startCell % 2 != 0) // if startCell is odd
        {
          futures.push_back(std::async(std::launch::async, &VerletEngine::worker,
                                       this, startCell, endCell));
        }
      }
      // wait for all tasks to finish
      waitForWorkers();

      for (auto &ballPtr : circles) {
        // Physics update
        ballPtr->update((dt / steps));

        // Gravity
        ballPtr->applyForce(Vector2f(0, 1000));

        // Wall collisions
        ballPtr->wallConstraint(w_size.x, w_size.y);
      }
    }
  }

private:
  unsigned grid_size = 1 + size * 2;
  unsigned numThreads;
  unsigned threadCells;

  std::array<Color, num_balls> colors;
  std::vector<std::vector<std::vector<Ball *>>> grid;
  std::vector<unsigned> grid_lookup;
  std::vector<std::future<void>> futures;

  unsigned numCellsX;
  unsigned numCellsY;

  void waitForWorkers() {
    for (auto &future : futures) {
      future.get();
    }
    futures.clear();
  }

  void collide(Ball *a, Ball *b) {
    float collision_axis_x = (*a).position_current.x - (*b).position_current.x;
    float collision_axis_y = (*a).position_current.y - (*b).position_current.y;
    float dist_sq = (collision_axis_x * collision_axis_x) +
                    (collision_axis_y * collision_axis_y);
    float main_dist = (*a).radius + (*b).radius;
    if (dist_sq < main_dist * main_dist) {
      float dist = sqrt(dist_sq);
      Vector2f n = Vector2f(collision_axis_x / dist, collision_axis_y / dist);
      float delta = main_dist - dist;

      // Move the balls apart
      (*a).position_current.x += 0.5f * delta * n.x;
      (*a).position_current.y += 0.5f * delta * n.y;
      (*b).position_current.x -= 0.5f * delta * n.x;
      (*b).position_current.y -= 0.5f * delta * n.y;
    }
  }

  void worker(unsigned startCell, unsigned endCell) {
    for (unsigned cell = startCell; cell < endCell; ++cell) {
      unsigned i = cell / numCellsY;
      unsigned j = cell % numCellsY;
      for (auto &obj : grid[i][j]) {
        for (unsigned ii = std::max(i, 1u) - 1;
             ii <= std::min(i + 1, numCellsX - 1); ++ii) {
          for (unsigned jj = std::max(j, 1u) - 1;
               jj <= std::min(j + 1, numCellsY - 1); ++jj) {
            for (auto &other : grid[ii][jj]) {
              if (obj != other) {
                collide(obj, other);
              }
            }
          }
        }
      }
    }
  }
};
