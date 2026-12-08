#include "../include/Geodesic.hpp"
#include <iostream>
#include <fstream>
#include <cmath>

int totalSteps = 100000;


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
    astra.M = 1.0;  // Natural units 0.0 - 1.0 
    astra.a = 0.8;  // 0.0 <= a < M
    
    // Create a planet (bh, r0, theta0, phi0, vr, vtheta, vphi)
    Planet ares = Planet::create(astra, 6.0, M_PI/2.0, 0.0, 0.0, 0.0, 0.2);
    Planet athena = Planet::create(astra, 0, 0, 0, 0, 0, 0);
   

    for (int i = 0; i) {
        std::ofstream csv("../results/trajectory_" << i << ".csv");
    }
    csv << "step,t,r,theta,phi,x,y,z\n";

    for (int i = 0; i <= totalSteps; ++i) {

        double x, y, z;
        toCartesian(astra, ares.r, ares.theta, ares.phi, x, y, z);
        csv << i << "," << ares.t << "," << ares.r << ","
            << ares.theta << "," << ares.phi << ","
            << x << "," << y << "," << z << "\n";
        

        if (ares.r < astra.horizonRadius() * 1.0001) break;  // stop just before falls into horizon
        double h = std::min(0.002, 0.05 / (ares.r * ares.r));
        ares.step(astra, h);

        if (i % 5000 == 0 || i == totalSteps) {
        int percent = i * 100 / totalSteps;
        int width = 50;
        int filled = percent * width / 100;

        std::cout << "\r[";

        for (int j = 0; j < width; ++j) {
            std::cout << (j < filled ? '|' : '-');
        }

        std::cout << "] " << percent << "%" << std::flush;
    }
    };

    csv.close();
    std::cout << "\nSaved trajectory.csv\n";

    std::ofstream params("../results/params.csv");
    params << "bh.M,bh.a\n" << astra.M << "," << astra.a << "\n";
    params.close();
    std::cout << "Saved params.csv\n";
    
    return 0;
}