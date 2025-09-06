#include <vector>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

#include "particle.h"
#define MAXTIME 50

using std::cin;
using std::cout;
using std::ifstream;
using std::ofstream;
using std::vector;


int main(void) {

    // Initialize timeStep variable
    float timeStep = 1;
    float minRadius = 0;
    float maxSpeed = 0;
    float maxRadius = 0;

    // Create vector to hold all of our items
    vector<Particle> items;

    // Create a vector of vectors for the exits
    // Each exit should have an x and y value - assume z will be zero
    // The third value is 0 for parallel to x-axis and 1 for parallel to y-axis
    vector<vector<float>> exits = {{6, ymax, 0}};

    // Open input file
    ifstream inputFile;
    inputFile.open("starting_data.txt");

    float r;
    float m;
    float s;
    vector<float> coord(DIM);
    vector<float> vel(DIM);
    vector<float> dir(DIM);
    vector<float> shoulderCoord1(DIM);
    vector<float> shoulderCoord2(DIM);
    float temp;
    int counter = 0;

    while(!inputFile.eof()){
        // read radius and mass
        inputFile >> r;
        inputFile >> m;

        // Create coordinates vector
        for(int i = 0; i < DIM; i++){
            inputFile >> temp;
            coord[i] = temp;
        }

        inputFile >> s;

        Particle newParticle = Particle(counter, r, m, coord, vel, dir, shoulderCoord1, shoulderCoord2);

        newParticle.setVelocities(exits, s);
        newParticle.setDirection(s);
        newParticle.setShoulders();

        // Add to items vector
        cout << r << " " << m << " " << coord[0];
        cout << " " << coord[1] << " " << s << "\n";
        items.push_back(newParticle);

        cout << items.size() << " item(s)\n";
        
        // assign a permanent particle index - leave some values for the shoulders
        counter += 3;

        // Temperarily account for shoulders when finding max r
        float new_maxradius = r + 2 * (r * 0.5);

        if (minRadius == 0) 
        {
            minRadius = r;
            maxSpeed = s;
            maxRadius = r;
        }

        if (minRadius > r) 
        {
            minRadius = r;
        }

        if (maxSpeed < s) 
        {
            maxSpeed = s;
        }

        if (maxRadius < new_maxradius) 
        {
            maxRadius = new_maxradius;
        }
    }

    // Close the input file as soon as we are done using it
    inputFile.close();

    // The new timeStep is equal to 1/10 the minRadius / maxSpeed, so no particle will overlap more than 10%
    timeStep = 0.1 * minRadius / maxSpeed;

    inputFile.close();

    cout << "Run Simulation\n";

    // open output file
    ofstream outfile;
    outfile.open("results.txt");

    // The particle stats code needs to know how many dimensions we are using
    outfile << DIM << "\n";

    // Simulation is run over a loop of MAXTIME with intervals of size timeStep  
    for (int t = 0; t < MAXTIME; t++)
    {        
        
        for (int nObj = 0; nObj < items.size(); nObj++)
        {   
            // print the time
            items[nObj].passTime(t);
            outfile << items[nObj];
            outfile << "\n";
        }
        

        // update positions and check for wall collisions
        for (int nObj = 0; nObj < items.size(); nObj++)
        {
            items[nObj].update(timeStep);

            // Check to see if it is at the exit
            // If it is close enough to an exit
            // We need to pass the exits vector and l
            
            if(items[nObj].checkExits(exits, maxRadius)){
                // remove it from items

                auto it = items.begin() + nObj;
                items.erase(it);
                cout << "Particle removed!!" << endl;

            }else{
                // If it is not close enough to an exit to be removed - carry on 
                items[nObj].hitWall();
                //cout << nObj << "\n";
                cout << items[nObj] << endl;
            }
        }



        // check for crashes
        for (int obj1 = 0; obj1 < items.size(); obj1++)
        {
            for (int obj2 = obj1 + 1; obj2 < items.size(); obj2++)
            {
                cout << t << " " << obj1 << " " << obj2 << "\n";
                cout << "hit " << items[obj1] << items[obj2] << "\n";
                items[obj1].bounce(items[obj2]);
            }
        }
    }

    // Done with simulation -> need to close outfile
    outfile.close();
}
