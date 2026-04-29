#include "nonosolver.h"
#include <iostream>

nonosolver::nonosolver(std::size_t w, std::size_t h,
                       const std::vector<std::vector<std::size_t>> &x,
                       const std::vector<std::vector<std::size_t>> &y)
    : m_width(w), m_height(h), m_xAxisClue(x), m_yAxisClue(y),
      m_xStats(w), m_yStats(h)
{
}

void nonosolver::updateYStats(std::size_t column)
{
    std::size_t mask = std::size_t(1) << (m_width - column - 1);
    std::size_t row = std::size_t(1) << (m_height - 1);
    for (std::size_t i = 0; i < m_height; ++i) {
        if (row & m_xStats[column][1]) {
            m_yStats[i][1] |= mask;
        } else if (row & m_xStats[column][2]) {
            m_yStats[i][2] |= mask;
        }
        row >>= 1;
    }
}

void nonosolver::updateXStats(std::size_t row)
{
    std::size_t mask = std::size_t(1) << (m_height - row - 1);
    std::size_t column = std::size_t(1) << (m_width - 1);
    for (std::size_t i = 0; i < m_width; ++i) {
        if (column & m_yStats[row][1]) {
            m_xStats[i][1] |= mask;
        } else if (column & m_yStats[row][2]) {
            m_xStats[i][2] |= mask;
        }
        column >>= 1;
    }
}

void nonosolver::printResult() const
{
    for (std::size_t i = 0; i < m_height; ++i) {
        for (std::size_t j = std::size_t(1) << (m_width - 1); j > 0; j >>= 1) {
            if ((m_yStats[i][1] & j) > 0) {
                std::cout << "#";
            } else if ((m_yStats[i][2] & j) > 0) {
                std::cout << "-";
            } else {
                std::cout << "+";
            }
        }
        std::cout << std::endl;
    }
}

bool nonosolver::solve()
{
    nonolinesolver lSolver;
    bool infoIncreased;
    bool isSolved;

    std::size_t xMask = (std::size_t(1) << m_height) - 1;
    std::size_t yMask = (std::size_t(1) << m_width) - 1;
    std::size_t resultSolid, resultDot;

    while (true) {
        infoIncreased = false;
        isSolved = true;

        for (std::size_t i = 0; i < m_width; ++i) {
            if (!m_xStats[i][0]) {
                lSolver.solve(m_height, m_xStats[i][1], m_xStats[i][2], &m_xAxisClue[i]);
                resultSolid = lSolver.getSolid();
                resultDot = lSolver.getDot();
                if (resultSolid != m_xStats[i][1] || resultDot != m_xStats[i][2]) {
                    infoIncreased = true;
                    m_xStats[i][1] = resultSolid;
                    m_xStats[i][2] = resultDot;
                    updateYStats(i);
                }
                m_xStats[i][0] = ((m_xStats[i][1] | m_xStats[i][2]) == xMask);
                if (!m_xStats[i][0]) {
                    isSolved = false;
                }
            }
        }
        if (isSolved) return true;

        isSolved = true;
        for (std::size_t i = 0; i < m_height; ++i) {
            if (!m_yStats[i][0]) {
                lSolver.solve(m_width, m_yStats[i][1], m_yStats[i][2], &m_yAxisClue[i]);
                resultSolid = lSolver.getSolid();
                resultDot = lSolver.getDot();
                if (resultSolid != m_yStats[i][1] || resultDot != m_yStats[i][2]) {
                    infoIncreased = true;
                    m_yStats[i][1] = resultSolid;
                    m_yStats[i][2] = resultDot;
                    updateXStats(i);
                }
                m_yStats[i][0] = ((m_yStats[i][1] | m_yStats[i][2]) == yMask);
                if (!m_yStats[i][0]) {
                    isSolved = false;
                }
            }
        }
        if (isSolved) return true;

        if (!infoIncreased) return false;
    }
}
