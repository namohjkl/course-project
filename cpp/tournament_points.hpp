#pragma once

#include <compare>
#include <iostream>

namespace tournament
{

// Значимый класс: турнирные очки в полуочках (точно хранит 0.5, 1.0, 1.5, 2.5 без ошибок float).
class TournamentPoints
{
private:
    int m_halfPoints{ 0 };

public:
    TournamentPoints() = default;

    // explicit запрещает неявное превращение int в TournamentPoints.
    explicit TournamentPoints(int whole, int halves = 0)
        : m_halfPoints{ whole * 2 + halves }
    {}

    [[nodiscard]] double ToDouble() const
    {
        return static_cast<double>(m_halfPoints) / 2.0;
    }

    // Составные операторы — методы, меняют левый операнд и возвращают *this.
    TournamentPoints& operator+=(TournamentPoints other)
    {
        m_halfPoints += other.m_halfPoints;
        return *this;
    }

    TournamentPoints& operator*=(int multiplier)
    {
        m_halfPoints *= multiplier;
        return *this;
    }

    // Бинарные операторы — свободные функции-друзья (симметричные).
    friend TournamentPoints operator+(TournamentPoints left, TournamentPoints right)
    {
        left += right;
        return left;
    }

    friend TournamentPoints operator*(TournamentPoints pts, int multiplier)
    {
        pts *= multiplier;
        return pts;
    }

    friend TournamentPoints operator*(int multiplier, TournamentPoints pts)
    {
        return pts * multiplier;
    }

    // C++20: генерирует все шесть согласованных сравнений (==, !=, <, <=, >, >=).
    auto operator<=>(const TournamentPoints&) const = default;

    // Дружественный оператор вывода: левый операнд std::ostream&, нужен доступ к m_halfPoints.
    friend std::ostream& operator<<(std::ostream& out, TournamentPoints pts)
    {
        const int whole = pts.m_halfPoints / 2;
        const int rem   = (pts.m_halfPoints >= 0 ? pts.m_halfPoints : -pts.m_halfPoints) % 2;
        return out << whole << (rem != 0 ? ".5" : ".0") << " очк.";
    }
};

} // namespace tournament
