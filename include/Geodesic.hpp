#pragma once

#include <cmath>
#include <algorithm>

struct BlackHole {

    double M = 0.0; // Natural Units  0-1
    double a = 0.0; // Rotation variable 0 <= a < M

    double horizonRadius() const {
        return M + std::sqrt(std::max(0.0, M*M - a*a));
    }

    int orbits[];

    int getNumberOrbits() {
        return sizeof(orbits)/sizeof(orbits[0]);
    }
};

// Next work -> change from boyer-lindquist to kerr-schild coordinates to avoid the 1/sin^2 singularity
struct Planet {

    // planet id
    int id = 0;

    // current position and radial/polar velocities
    double t = 0.0, r = 0.0, theta = 0.0, phi = 0.0;
    double vr = 0.0, vtheta = 0.0, vphi = 0.0;

    // conserved quantities along geodesic
    double E = 0.0, Lz = 0.0, Q = 0.0;

    static Planet create(const BlackHole& bh, double r0, double theta0, double phi0,
                        double vr, double vtheta, double vphi) {
    
        Planet obj;
        
        count = bh.getNumberOrbits();
        obj.id = count

        obj.r = r0;
        obj.theta = theta0;
        obj.phi = phi0;
        
        double v2 = (vr * vr) + (vtheta * vtheta) + (vphi * vphi);

        const double gamma = 1/std::sqrt(1-v2);
        const double r2 = r0 * r0;
        const double a2 = bh.a * bh.a;
        const double sinT = std::sin(theta0);
        const double cosT = std::cos(theta0);
        const double sin2 = sinT * sinT;
        const double cos2 = cosT * cosT;

        const double sigma = r2 + a2 * cos2;
        const double delta = r2 - 2.0 * bh.M * r0 + a2;
        const double A = (r2 + a2) * (r2 + a2) - a2 * delta * sin2;
        const double omega = (2.0 * bh.M * bh.a * r0) / A;

        // Convert local velocity into conserved constants and initial Mino-time rates
        obj.Lz     = gamma * std::sqrt(A / sigma) * sinT * vphi;
        obj.E      = gamma * std::sqrt((sigma * delta) / A) + omega * obj.Lz;
        obj.vr     = gamma * std::sqrt(sigma * delta) * vr;
        obj.vtheta = gamma * std::sqrt(sigma) * vtheta;
        obj.Q      = obj.vtheta * obj.vtheta + cos2 * (
            a2 * (1.0 - obj.E * obj.E) + (obj.Lz * obj.Lz) / std::max(sin2, 1e-14)
        );

        return obj;
    }


    // State derivative in Mino time. y = {t, r, theta, phi, vr, vtheta}
    struct State { double t, r, th, ph, vr, vth; };
 
    State deriv(const BlackHole& bh, const State& s) const {
        const double r2 = s.r * s.r, a2 = bh.a * bh.a;
        const double sinT = std::sin(s.th), cosT = std::cos(s.th);
        const double sin2 = sinT * sinT, sin3 = sin2 * sinT;
        const double delta = r2 - 2.0 * bh.M * s.r + a2;
        const double P = E * (r2 + a2) - bh.a * Lz;
        const double k = (Lz - bh.a * E) * (Lz - bh.a * E) + Q;
        State d;
        d.t   = ((r2 + a2) * P) / delta - bh.a * (bh.a * E * sin2 - Lz);
        d.ph  = (bh.a * P) / delta - (bh.a * E - Lz / sin2);
        d.r   = s.vr;
        d.vr  = 2.0 * E * s.r * P - (s.r - bh.M) * (r2 + k) - s.r * delta;
        d.th  = s.vth;
        d.vth = a2 * (1.0 - E * E) * sinT * cosT + (Lz * Lz * cosT) / sin3;
        return d;
    }
 
    // Radial potential R(r); should equal vr^2 along the true orbit.
    double Rpot(const BlackHole& bh, double rr) const {
        const double r2 = rr * rr, a2 = bh.a * bh.a;
        const double delta = r2 - 2.0 * bh.M * rr + a2;
        const double P = E * (r2 + a2) - bh.a * Lz;
        const double k = (Lz - bh.a * E) * (Lz - bh.a * E) + Q;
        return P * P - delta * (r2 + k);
    }
 
    // RK4 in Mino time
    void step(const BlackHole& bh, double h) {
        auto add = [](const State& a, const State& b, double c) {
            return State{a.t + c*b.t, a.r + c*b.r, a.th + c*b.th,
                         a.ph + c*b.ph, a.vr + c*b.vr, a.vth + c*b.vth};
        };
        State y{t, r, theta, phi, vr, vtheta};
        State k1 = deriv(bh, y);
        State k2 = deriv(bh, add(y, k1, 0.5 * h));
        State k3 = deriv(bh, add(y, k2, 0.5 * h));
        State k4 = deriv(bh, add(y, k3, h));
        t      += h/6.0 * (k1.t  + 2*k2.t  + 2*k3.t  + k4.t);
        r      += h/6.0 * (k1.r  + 2*k2.r  + 2*k3.r  + k4.r);
        theta  += h/6.0 * (k1.th + 2*k2.th + 2*k3.th + k4.th);
        phi    += h/6.0 * (k1.ph + 2*k2.ph + 2*k3.ph + k4.ph);
        vr     += h/6.0 * (k1.vr + 2*k2.vr + 2*k3.vr + k4.vr);
        vtheta += h/6.0 * (k1.vth+ 2*k2.vth+ 2*k3.vth+ k4.vth);
    }
};