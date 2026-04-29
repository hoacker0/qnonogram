#ifndef SOLVER_H
#define SOLVER_H

#include "nonolinesolver.h"
#include <vector>
#include <array>
#include <cstddef>

constexpr int STAT_SIZE = 3;

class nonosolver {
public:
    nonosolver(std::size_t w, std::size_t h,
               const std::vector<std::vector<std::size_t>> &x,
               const std::vector<std::vector<std::size_t>> &y);

    void printResult() const;
    bool solve();

private:
    void updateYStats(std::size_t column);
    void updateXStats(std::size_t row);

    std::size_t m_width = 0;
    std::size_t m_height = 0;
    const std::vector<std::vector<std::size_t>> &m_xAxisClue;
    const std::vector<std::vector<std::size_t>> &m_yAxisClue;
    std::vector<std::array<std::size_t, STAT_SIZE>> m_xStats;
    std::vector<std::array<std::size_t, STAT_SIZE>> m_yStats;
};

#endif // SOLVER_H
