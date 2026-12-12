#include "vectors.h"

Vectors::Vectors() {
    x = 0;
    y = 0;
}

Vectors::Vectors(int cordinate_x, int cordinate_y) {
    x = cordinate_x;
    y = cordinate_y;
}

Vectors::~Vectors() {}

int Vectors::get_x() const {
    return x;
}

int Vectors::get_y() const {
    return y;
}

bool Vectors::set_x(int new_x) {
    if (new_x < 0) {
        return false;
    }

    x = new_x;
    return true;
}

bool Vectors::set_y(int new_y) {
    if (new_y < 0) {
        return false;
    }

    y = new_y;
    return true;
}

Vectors Vectors::add(Vectors transferred) const {
    int new_x = x + transferred.x;
    int new_y = y + transferred.y;

    Vectors result(new_x, new_y);
    return result;
}

bool Vectors::ifCordinatesAreEqual(Vectors transferred) const {
    if (x == transferred.x && y == transferred.y) {
        return true;
    }
    else {
        return false;
    }
}

int Vectors::distanceCalculation(Vectors transferred) const {
    int difference_x = x - transferred.x;
    int difference_y = y - transferred.y;

    if (difference_x < 0) {
        difference_x = -difference_x;
    }
    if (difference_y < 0) {
        difference_y = -difference_y;
    }

    return difference_x + difference_y;
}

int Vectors::chebyshevDistanceCalculation(Vectors transferred) const {
    int difference_x = x - transferred.x;
    int difference_y = y - transferred.y;

    if (difference_x < 0) {
        difference_x = -difference_x;
    }
    if (difference_y < 0) {
        difference_y = -difference_y;
    }

    return difference_x > difference_y ? difference_x : difference_y;
}

bool Vectors::isOnBoard(int min_x, int max_x, int min_y, int max_y) const {
    if (x >= min_x && x <= max_x && y >= min_y && y <= max_y) {
        return true;
    }
    else {
        return false;
    }
}

std::string Vectors::toString() const {
    return "(" + std::to_string(x) + "," + std::to_string(y) + ")";
}