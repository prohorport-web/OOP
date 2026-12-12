#pragma once
#include <string>

class Vectors{
    private:
        int x;
        int y;

    public:
        Vectors();
        Vectors(int cordinate_x, int cordinate_y);

        ~Vectors();

        int get_x() const;
        int get_y() const;

        bool set_x(int new_x);
        bool set_y(int new_y);

        Vectors add(Vectors transferred) const;

        bool ifCordinatesAreEqual(Vectors transferred) const;

        int distanceCalculation(Vectors transferred) const;

        int chebyshevDistanceCalculation(Vectors transferred) const;

        std::string toString() const;

        bool isOnBoard(int min_x, int max_x, int min_y, int max_y) const;
};