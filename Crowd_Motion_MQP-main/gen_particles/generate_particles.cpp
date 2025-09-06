#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <math.h>

using std::cout;
using std::ofstream;

// add to makefile
// g++ generate_particles.cpp -o generate_particles
// ./generate_particles

float random(float mean, float stddev) {
    //return min + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min))); // for just any random range

    // using box muller bc could not figure out c++ norm dist built in functions ...
    // gen 2 uniformly dist rand # between 0 and 1
    float u1 = static_cast<float>(rand()) / RAND_MAX;
    float u2 = static_cast<float>(rand()) / RAND_MAX;

    // box muller transform to obtain 2 std norm variables
    float z0 = sqrt(-2.0f * log(u1)) * cos(2.0f * M_PI * u2);
    
    // scale & shift result to mean and std dev
    return mean + z0 * stddev;
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    int numParticles = 2;

    // r, m, s, and coord ranges
    float meanRadius = 1.0f, stddevRadius = 0.5f;   // radius
    float meanMass = 5.0f, stddevMass = 2.0f;       // mass
    float meanSpeed = 1.5f, stddevSpeed = 0.5f;     // speed
    float meanCoord = 10.0f, stddevCoord = 5.0f;     // std dev

    ofstream outFile("starting_data.txt");
    
    if (!outFile.is_open()) {
        cout << "Error opening file" << std::endl;
        return 1;
    }

    // particle data for the specified number of particles
    for (int i = 0; i < numParticles; ++i) {
        float r = random(meanRadius, stddevRadius);
        float m = random(meanMass, stddevMass);
        float x = random(meanCoord, stddevCoord);
        float y = random(meanCoord, stddevCoord);
        float s = random(meanSpeed, stddevSpeed);

        // want pos radius, mass, and speed
        if (r < 0.0f) r = 0.1f;
        if (m < 0.0f) m = 0.1f;
        if (s < 0.0f) s = 0.1f;

        // write to file
        outFile << r << " " << m << " " << x << " " << y << " " << s << "\n";
        
        // debugging stuff
        // cout << "Generated Particle " << i + 1 << " : "
        //      << "Radius: " << r << ", Mass: " << m 
        //      << ", Coordinates: (" << x << ", " << y << "), Speed: " << s << "\n";
    }

    outFile.close();
    cout << "Particle data to starting_data.txt success!" << std::endl;

    return 0;
}