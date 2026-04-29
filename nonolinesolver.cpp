#include "nonolinesolver.h"
#include <iostream>

bool nonolinesolver::isDotCovered(std::size_t test) const
{
    return (test & m_partialDot);
}

bool nonolinesolver::isSolidAbutted(std::size_t test) const
{
    return ((((test << 1) | (test >> 1) | test) ^ test) & m_partialSolid);
}

bool nonolinesolver::isSolidRevealed(std::size_t test) const
{
    return ((m_partialSolid & (test << 1)) > test);
}

bool nonolinesolver::isSolidMatch(std::size_t test) const
{
    return ((m_partialSolid & test) == m_partialSolid);
}

std::size_t nonolinesolver::bitRepresentationOfBlock(std::size_t blockSize, std::size_t position) const
{
    return (((std::size_t(1) << (m_length - position)) - 1) ^
            ((std::size_t(1) << (m_length - position - blockSize)) - 1));
}

bool nonolinesolver::solveRecursive(std::size_t block, std::size_t position, std::size_t parents)
{
    std::size_t temp = 0;
    for (std::size_t i = block + 1; i < m_clue->size(); ++i)
        temp += m_clue->at(i) + 1;

    std::size_t rightmost = std::size_t(1) << temp;
    std::size_t bitblock = bitRepresentationOfBlock(m_clue->at(block), position);
    bool done = false;
    bool lastrun = bitblock & rightmost;

    while (!done) {
        if (!isDotCovered(bitblock) && !isSolidAbutted(bitblock)) {
            if (block < m_clue->size() - 1) {
                if (!solveRecursive(block + 1, position + m_clue->at(block) + 1, parents | bitblock))
                    return false;
            } else if (isSolidMatch(temp = parents | bitblock)) {
                m_improvedSolid &= temp;
                m_improvedDot |= temp;
                if (m_improvedSolid == m_partialSolid &&
                    m_improvedDot == m_improvedDotMask - m_partialDot)
                    return false;
            }
        }
        bitblock >>= 1;
        ++position;
        if (lastrun || isSolidRevealed(bitblock)) {
            done = true;
        } else if (bitblock & rightmost) {
            lastrun = true;
        }
    }
    return true;
}

void nonolinesolver::solve(std::size_t length, std::size_t knownSolid, std::size_t knownDot,
                           const std::vector<std::size_t> *clue)
{
    m_length = length;
    m_partialSolid = knownSolid;
    m_partialDot = knownDot;
    m_clue = clue;

    if (clue->at(0) == 0) {
        m_improvedSolid = 0;
        m_improvedDot = 0;
        m_improvedDotMask = (std::size_t(1) << length) - 1;
    } else {
        m_improvedSolid = ~std::size_t(0);
        m_improvedDot = 0;
        m_improvedDotMask = (std::size_t(1) << length) - 1;
        solveRecursive(0, 0, 0);
    }
}
