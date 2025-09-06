#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cmath>

using std::cin;
using std::cout;
using std::istream;
using std::ostream;
using std::vector;

using namespace std;

#include "statistic.h"

int main(void){

    // Get input data file
    //Assuming file format: time, particle index, radius, mass, hit(1||0) position(x, y), velocity(x, y)
    ifstream inputFile;
    inputFile.open("results.txt");

    // DIM determines how many values of positions and velcities there will be -> x y z
    int DIM;

    // create a vector of particles
    vector<Stat> items;

    int index;
    float r;
    float m;
    float temp;
    int c;
    int time;

    // Get the dim from the first line of the file
    int firstline = true;

    while(!inputFile.eof()){
        if(firstline){
            inputFile >> DIM;
            firstline = false;
        }else{
            vector<float> p(DIM);
            vector<float> v(DIM);

            // get the time step
            // time will not be tracked, we only care about the highest value time will hold which 
            // will come naturally at the end of the file
            inputFile >> time;

            // get the particle index
            inputFile >> index;

            inputFile >> r;
            inputFile >> m;
            
            // Is this a collision? Yes/No
            // inputFile >> c;

            // add to position vector
            for(int i = 0; i < DIM; i++){
                inputFile >> temp;
                p[i] = temp;
            }

            // add to velocity vector
            for(int i = 0; i < DIM; i++){
                inputFile >> temp;
                v[i] = temp;
            }


            // check if particle exists
            // if index of the file item is less than the size of vector the index (particle) exists in the vector
            if(index < items.size()){               

                // Send reference to particle we want to update and the new values
                Stat(index, r, m, c, p, v, items[index]);

            }else{

                // Add a new particle to vector of particles
                items.push_back(Stat(index, r, m, c, p, v));
            }

        
        }
    }

    inputFile.close();

    /*Need to run through the particles and print in the format of 
     - items.size()
     - 
     - index mass radius position velocity
    */

    ofstream outFile;
    outFile.open("calculations.xyz");

    
    for(int i = 0; i <= time; i++){
        // Print # of particles and skip a line
        // Needs to change depending on if we actually have values for the items
        outFile << items.size() << "\n\n";

        for(int j = 0; j < items.size(); j++){
            items[j].passIndex(i);
            outFile << items[j];
        }
    }

   /*  // Need to cycle through all data for each particle and output it to a file
    ofstream outFile;
    outFile.open("calculations.txt"); */

   /*  for(int i = 0; i <= time; i++){
        float totalKE = 0;

        outFile << "\n" << "Time: " << i << "\n";

        for(int objects = 0; objects < items.size(); objects++){
            outFile << items[objects];
            outFile << "\n";
            totalKE += items[objects].KE[i];
        } 

        outFile << "Total KE: " << totalKE << "\n";

    } */

    cout << "finished" << endl;    
    outFile.close();
    
}

