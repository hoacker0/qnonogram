#include "nonoengine.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

nonoengine::nonoengine(int w, int h)
    : m_width(w), m_height(h), m_field(static_cast<std::size_t>(h))
{
    m_xAxis.resize(static_cast<std::size_t>(w));
    m_yAxis.resize(static_cast<std::size_t>(h));

    generateField();
    generatePuzzle();
}

void nonoengine::print() const
{
    for (int i = 0; i < m_height; ++i) {
        for (std::size_t j = (std::size_t(1) << (m_width - 1)); j > 0; j >>= 1) {
            if (m_field[static_cast<std::size_t>(i)] & j) {
                std::cout << "X";
            } else {
                std::cout << " ";
            }
        }
        std::cout << std::endl;
    }
}

void nonoengine::generatePuzzle()
{
    std::size_t temp = 0;
    for (int i = 0; i < m_height; ++i) {
        temp = 0;
        m_yAxis[static_cast<std::size_t>(i)].clear();
        for (std::size_t j = (std::size_t(1) << (m_width - 1)); j > 0; j >>= 1) {
            if (!(m_field[static_cast<std::size_t>(i)] & j)) {
                if (temp > 0) {
                    m_yAxis[static_cast<std::size_t>(i)].push_back(temp);
                }
                temp = 0;
            } else {
                ++temp;
            }
        }
        if (temp > 0 || m_yAxis[static_cast<std::size_t>(i)].empty()) {
            m_yAxis[static_cast<std::size_t>(i)].push_back(temp);
        }
    }

    std::size_t mask = std::size_t(1) << m_width;
    for (int i = 0; i < m_width; ++i) {
        mask >>= 1;
        m_xAxis[static_cast<std::size_t>(i)].clear();
        temp = 0;
        for (int j = 0; j < m_height; ++j) {
            if (!(m_field[static_cast<std::size_t>(j)] & mask)) {
                if (temp > 0) {
                    m_xAxis[static_cast<std::size_t>(i)].push_back(temp);
                }
                temp = 0;
            } else {
                ++temp;
            }
        }
        if (temp > 0 || m_xAxis[static_cast<std::size_t>(i)].empty()) {
            m_xAxis[static_cast<std::size_t>(i)].push_back(temp);
        }
    }
}

void nonoengine::generateField()
{
    int above, left;
    std::size_t mask = std::size_t(1) << (m_width - 1);
    double prob;
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    for (int i = 0; i < m_height; ++i) {
        m_field[static_cast<std::size_t>(i)] = 0;
        for (std::size_t j = mask; j > 0; j >>= 1) {
            if (i == 0) {
                above = -1;
            } else {
                above = ((m_field[static_cast<std::size_t>(i - 1)] & j) > 0) ? 1 : 0;
            }
            if (j == mask) {
                left = -1;
            } else {
                left = ((m_field[static_cast<std::size_t>(i)] & (j << 1)) > 0) ? 1 : 0;
            }
            prob = probability(above, left);
            int random = std::rand();
            if (random > prob * RAND_MAX) {
                ++m_dots;
            } else {
                m_field[static_cast<std::size_t>(i)] |= j;
                ++m_solids;
            }
        }
    }
}

double nonoengine::probability(int above, int left) const
{
    double p = 0.5;
    switch (above + left) {
    case -2:
    case 1:
        break;
    case -1:
        p = 0.25;
        break;
    case 0:
        if (above == 0) {
            p = 0.1;
        } else {
            p = 0.75;
        }
        break;
    case 2:
        p = 0.9;
        break;
    }
    p += (1.0 / (m_width * m_height)) * (m_dots - m_solids);
    return p;
}
