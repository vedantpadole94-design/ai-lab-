// Practical No: 42
// Practical Title: Solar Panel Tilt Angle Optimization using PSO
// Algorithm Used: Particle Swarm Optimization (PSO)
// Objective: Find the optimal solar panel tilt angle [0, 90] degrees maximizing estimated daily solar energy generation.

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

double randDouble() { return static_cast<double>(rand()) / RAND_MAX; }

// Estimate daily solar energy (kWh/m^2) across daylight hours 6..18 for given tilt angle
double estimateSolarEnergy(double tiltDeg, double latitudeDeg = 23.5, double solarDeclinationDeg = 10.0) {
    const double PI = 3.14159265358979323846;
    double lat = latitudeDeg * PI / 180.0;
    double decl = solarDeclinationDeg * PI / 180.0;
    double tilt = tiltDeg * PI / 180.0;

    double totalEnergy = 0.0;
    for (int hour = 6; hour <= 18; ++hour) {
        double hourAngle = (hour - 12) * 15.0 * PI / 180.0;
        // Solar altitude sin(alpha)
        double sinAlpha = sin(lat) * sin(decl) + cos(lat) * cos(decl) * cos(hourAngle);
        if (sinAlpha <= 0.0) continue;

        double cosZenith = sinAlpha;
        // Tilted surface incidence cosine approximation for south-facing panel
        double cosIncidence = sin(lat - tilt) * sin(decl) + cos(lat - tilt) * cos(decl) * cos(hourAngle);
        if (cosIncidence <= 0.0) continue;

        double directIrradiance = 0.95 * pow(0.75, 1.0 / max(0.15, cosZenith)); // kW/m^2
        totalEnergy += directIrradiance * cosIncidence;
    }
    return totalEnergy;
}

int main() {
    srand(42);

    cout << "========================================\n";
    cout << "PRACTICAL 42\n";
    cout << "SOLAR PANEL TILT OPTIMIZATION (PSO)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Particle Swarm Optimization (PSO)\n\n";

    double minTilt = 0.0, maxTilt = 90.0;
    double initialTilt = 0.0; // Flat horizontal baseline
    double initialEnergy = estimateSolarEnergy(initialTilt);

    int nParticles = 20, iterations = 40;
    double w = 0.7, c1 = 1.5, c2 = 1.5;

    vector<double> pos(nParticles), vel(nParticles), pBestPos(nParticles), pBestVal(nParticles);
    double gBestPos = 0.0, gBestVal = -1.0;

    for (int i = 0; i < nParticles; ++i) {
        pos[i] = minTilt + randDouble() * (maxTilt - minTilt);
        vel[i] = -5.0 + randDouble() * 10.0;
        pBestPos[i] = pos[i];
        pBestVal[i] = estimateSolarEnergy(pos[i]);
        if (pBestVal[i] > gBestVal) {
            gBestVal = pBestVal[i];
            gBestPos = pos[i];
        }
    }

    for (int it = 1; it <= iterations; ++it) {
        for (int i = 0; i < nParticles; ++i) {
            double r1 = randDouble(), r2 = randDouble();
            vel[i] = w * vel[i] + c1 * r1 * (pBestPos[i] - pos[i]) + c2 * r2 * (gBestPos - pos[i]);
            pos[i] = max(minTilt, min(maxTilt, pos[i] + vel[i]));

            double e = estimateSolarEnergy(pos[i]);
            if (e > pBestVal[i]) {
                pBestVal[i] = e;
                pBestPos[i] = pos[i];
                if (e > gBestVal) {
                    gBestVal = e;
                    gBestPos = pos[i];
                }
            }
        }
        if (it == 1 || it % 10 == 0 || it == iterations) {
            cout << "Iteration " << setw(2) << it << " | Best Tilt: " << fixed << setprecision(2) << gBestPos
                 << " deg | Energy: " << setprecision(4) << gBestVal << " kWh/m^2/day\n";
        }
    }

    double gainPct = ((gBestVal - initialEnergy) / initialEnergy) * 100.0;
    cout << "\n----------------------------------------\n";
    cout << "SOLAR ENERGY GENERATION COMPARISON\n";
    cout << "----------------------------------------\n";
    cout << fixed << setprecision(2);
    cout << "Initial Tilt (0.00 deg)   : " << setprecision(4) << initialEnergy << " kWh/m^2/day\n";
    cout << "Optimized Tilt (" << setprecision(2) << gBestPos << " deg): "
         << setprecision(4) << gBestVal << " kWh/m^2/day (+" << setprecision(2) << gainPct << "% gain)\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
