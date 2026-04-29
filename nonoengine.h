#ifndef NONOENGINE_H
#define NONOENGINE_H

#include <vector>
#include <cstddef>

class nonoengine {
public:
    nonoengine(int w, int h);

    const std::vector<std::vector<std::size_t>> &xAxis() const { return m_xAxis; }
    const std::vector<std::vector<std::size_t>> &yAxis() const { return m_yAxis; }
    const std::vector<std::size_t> &field() const { return m_field; }

    void print() const;

private:
    void generateField();
    void generatePuzzle();
    double probability(int above, int left) const;

    int m_width = 0;
    int m_height = 0;
    int m_solids = 0;
    int m_dots = 0;
    std::vector<std::size_t> m_field;
    std::vector<std::vector<std::size_t>> m_xAxis;
    std::vector<std::vector<std::size_t>> m_yAxis;
};

#endif // NONOENGINE_H
