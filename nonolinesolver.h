#ifndef LINESOLVER_H
#define LINESOLVER_H

#include <vector>
#include <cstddef>

class nonolinesolver {
public:
    void solve(std::size_t length, std::size_t knownSolid, std::size_t knownDot,
               const std::vector<std::size_t> *clue);
    std::size_t getSolid() const { return m_improvedSolid; }
    std::size_t getDot() const { return m_improvedDotMask ^ m_improvedDot; }

private:
    bool isDotCovered(std::size_t test) const;
    bool isSolidAbutted(std::size_t test) const;
    bool isSolidRevealed(std::size_t test) const;
    bool isSolidMatch(std::size_t test) const;
    std::size_t bitRepresentationOfBlock(std::size_t blockSize, std::size_t position) const;
    bool solveRecursive(std::size_t block, std::size_t position, std::size_t parents);

    std::size_t m_length = 0;
    const std::vector<std::size_t> *m_clue = nullptr;
    std::size_t m_partialSolid = 0;
    std::size_t m_partialDot = 0;
    std::size_t m_improvedSolid = 0;
    std::size_t m_improvedDot = 0;
    std::size_t m_improvedDotMask = 0;
};

#endif // LINESOLVER_H
