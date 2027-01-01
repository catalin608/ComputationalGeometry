struct Point {
    double x, y;
};

bool compare(const Point& a, const Point& b);

bool isLeftTurn(const std::vector<Point>::const_iterator start, const std::vector<Point>::const_iterator end);

std::vector<Point> computeConvexHull(const std::vector<Point>& points);

std::vector<Point> computeConvexHullV2(const std::vector<Point>& points);