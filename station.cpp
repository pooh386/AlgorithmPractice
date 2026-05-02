#include <iostream>
#include <cmath>

using namespace std;

//staiton pointer를 구조체로 명명
struct Point {
    double x, y, z;
};

//cmath library를 활용한 pow함수 이용 (AI tool로 이해)
double getDistance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2) + pow(p1.z - p2.z, 2));
}

Point getPoint(Point P1, Point P2, double t) {
    return {
        P1.x + (P2.x - P1.x) * t,
        P1.y + (P2.y - P1.y) * t,
        P1.z + (P2.z - P1.z) * t
    };
}

double ternarySearchCD(Point P, Point C, Point D) {
    double low = 0.0, high = 1.0;
    
    for (int i = 0; i < 100; ++i) {
        double mid1 = low + (high - low) / 3.0;
        double mid2 = high - (high - low) / 3.0;
        
        Point p1 = getPoint(C, D, mid1);
        Point p2 = getPoint(C, D, mid2);
        
        if (getDistance(P, p1) < getDistance(P, p2)) {
            high = mid2;
        } else {
            low = mid1;
        }
    }
    return getDistance(P, getPoint(C, D, low));
}

double ternarySearchAB(Point A, Point B, Point C, Point D) {
    double low = 0.0, high = 1.0;
    
    for (int i = 0; i < 100; ++i) {
        double mid1 = low + (high - low) / 3.0;
        double mid2 = high - (high - low) / 3.0;
        
        Point p1 = getPoint(A, B, mid1);
        Point p2 = getPoint(A, B, mid2);
        
        double dist1 = ternarySearchCD(p1, C, D);
        double dist2 = ternarySearchCD(p2, C, D);
        
        if (dist1 < dist2) {
            high = mid2;
        } else {
            low = mid1;
        }
    }
    
    Point optimalP = getPoint(A, B, low);
    return ternarySearchCD(optimalP, C, D);
}

int main() {
    Point A, B, C, D;
    
    if (cin >> A.x >> A.y >> A.z >> 
               B.x >> B.y >> B.z >> 
               C.x >> C.y >> C.z >> 
               D.x >> D.y >> D.z) {
                   
        double min_dist = ternarySearchAB(A, B, C, D);
        
        cout << (long long)ceil(min_dist) << "\n";
    }

    return 0;
}