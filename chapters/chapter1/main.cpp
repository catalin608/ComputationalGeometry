#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <random>
#include <tuple> //* for std::tie() to make tuple
#include "ConvexHull.hpp"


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

    std::vector<Point> convexHull = computeConvexHullV2(points);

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