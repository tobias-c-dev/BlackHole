#include "../include/Geodesic.hpp"
#include <iostream>
#include <fstream>
#include <cmath>

void toCartesian(const BlackHole& astra, double r, double theta, double phi,
                 double& x, double& y, double& z) {
    const double rHyp = std::sqrt(r * r + astra.a * astra.a);
    const double sinT = std::sin(theta);
    x = rHyp * sinT * std::cos(phi);
    y = rHyp * sinT * std::sin(phi);
    z = r * std::cos(theta);
}


int main() {

    BlackHole astra;
    
    Planet ares = Planet::create(astra, 8.0, M_PI/2.0, 0.0, 0.0, 0.0, 0.2);

    std::ofstream csv("trajectory.csv");
    csv << "step,t,r,theta,phi,x,y,z\n";

    for (int i = 0; i <= 10000; ++i) {
        if (i % 10 == 0) {
            double x, y, z;
            toCartesian(astra, ares.r, ares.theta, ares.phi, x, y, z);
            csv << i << "," << ares.t << "," << ares.r << ","
                << ares.theta << "," << ares.phi << ","
                << x << "," << y << "," << z << "\n";
        }

        ares.step(astra, 0.002);
    };

    csv.close();
    std::cout << "../Saved trajectory.csv\n";
    return 0;
}