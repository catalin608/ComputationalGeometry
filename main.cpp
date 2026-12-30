#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <random>
#include <tuple> //* for std::tie() to make tuple

struct Point {
    double x, y;
};

//* Compare in lexicographical order using std::tie() to make tuple
bool compare(const Point& a, const Point& b) 
{
    return std::tie(a.x, a.y) < std::tie(b.x, b.y);
}    

bool isLeftTurn(const std::vector<Point>::const_iterator start, const std::vector<Point>::const_iterator end) 
{
    const Point& p = *start;
    const Point& q = *(start + 1);
    const Point& r = *(start + 2);

    double crossProduct = (q.x - p.x) * (r.y - p.y) - (q.y - p.y) * (r.x - p.x);
    return crossProduct > 0; // Returns true if the turn is left
}

//! ConvexHull algo from the book that runs in O(n log n) time complexity
std::vector<Point> computeConvexHull(const std::vector<Point>& points) 
{
    std::vector<Point> upperConvexHull;
    upperConvexHull.push_back(points[0]);
    upperConvexHull.push_back(points[1]);

    for (size_t i = 2; i < points.size(); ++i) 
    {
        upperConvexHull.push_back(points[i]);
        while (upperConvexHull.size() >= 3 && isLeftTurn(upperConvexHull.end() - 3, upperConvexHull.end())) 
        {
            upperConvexHull.erase(upperConvexHull.end() - 2);
        }
    }

    std::vector<Point> lowerConvexHull;
    lowerConvexHull.push_back(points[points.size() - 1]);
    lowerConvexHull.push_back(points[points.size() - 2]);

    for (int i = points.size() - 3; i >= 0; --i) 
    {
        lowerConvexHull.push_back(points[i]);
        while (lowerConvexHull.size() >= 3 && isLeftTurn(lowerConvexHull.end() - 3, lowerConvexHull.end())) 
        {
            lowerConvexHull.erase(lowerConvexHull.end() - 2);
        }
    }

    lowerConvexHull.pop_back();
    lowerConvexHull.erase(lowerConvexHull.begin());

    std::vector<Point> convexHull;
    convexHull.insert(convexHull.end(), upperConvexHull.begin(), upperConvexHull.end());
    convexHull.insert(convexHull.end(), lowerConvexHull.begin(), lowerConvexHull.end());

    return convexHull;
}

int main()
{
    int nbPoints = 1000;
    double minVal = 0.2, maxVal = 0.8; 

    //*Random number generator from ChatGPT====================
    std::random_device rd;
    std::mt19937 gen(rd());

    //std::uniform_real_distribution<double> dist(minVal, maxVal);
    double mean = 0.5;
    double stddev = 0.1;

    std::normal_distribution<double> dist(mean, stddev);
    //*Random number generator from ChatGPT====================

    std::vector<Point> points(nbPoints);
    for(int i = 0; i < nbPoints; ++i) 
    {
        points[i].x = dist(gen);
        points[i].y = dist(gen);
    }
    std::sort(points.begin(), points.end(), compare);

    std::vector<Point> convexHull = computeConvexHull(points);

    //! Export from ChatGPT=====================
    // Export all points
    std::ofstream filePoints("points.csv");
    for (const auto& p : points)
        filePoints << p.x << "," << p.y << "\n";

    // Export convex hull
    std::ofstream fileHull("hull.csv");
    for (const auto& p : convexHull)
        fileHull << p.x << "," << p.y << "\n";
    //! Export from ChatGPT=====================

    return 0;
}