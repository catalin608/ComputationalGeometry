#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <random>
#include <tuple> //* for std::tie() to make tuple
#include "ConvexHull.hpp"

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


//*                                            ^R.
//*                                           /
//*                                          /
//*                                         /
//*                                        /
//* 3 points P,Q and R.                  P.------------------------------>Q.
//* Then, R becomes Q and we keep searching for the next point that makes a left turn with respect to the line segment PQ.
//* This algo is O(N.h) where h is the complexity of the convexe hull and N the number of points.
std::vector<Point> computeConvexHullV2(const std::vector<Point>& points)
{
    std::vector<Point> convexHull;
    size_t n = points.size();
    Point P = points[n - 1];
    convexHull.push_back(P);
    for(int i = n - 2; i >= 0; --i)
    {
        Point Q = points[i];
        for(int j = i - 1; j >= 0; --j)
        {
            Point R = points[j];
            if(isLeftTurn(P, Q, R))
            {
                Q = R;
            }
        }
        convexHull.push_back(Q);
        P = Q;
    }

    return convexHull;
} 