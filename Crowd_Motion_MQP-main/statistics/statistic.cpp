#include <iostream>
#include <vector>
#include <cmath>

using std::cin;
using std::cout;
using std::istream;
using std::ostream;
using std::vector;

using namespace std;

#include "statistic.h"

int printIndex;


// This is for the functions that take in particle data and calculate for the output data 
Stat::Stat(){
    radius = 0;
    // Mass cannot be 0 - ruins equations
    mass = 1;
}

Stat::Stat(int idx, float r, float m, int c, vector<float> p, vector<float> v, Stat &a)
{
    a.index = idx;
    a.radius = r;
    a.mass =  m;
    a.positions.push_back(p);
    a.velocities.push_back(v);

    a.KE.push_back(calcKE(v, m));
    a.P.push_back(calcP(v, m));
    a.collisions.push_back(c);
    a.calcDelta();
}

Stat::Stat(int idx, float r, float m, int c, vector<float> p, vector<float> v){
    index = idx;
    radius = r;
    mass = m;
    positions.push_back(p);
    velocities.push_back(v);

    KE.push_back(calcKE(v, m));
    P.push_back(calcP(v, m));
    collisions.push_back(c);
    calcDelta();

}


 float Stat::calcKE(vector<float> v, float m){
    // for each x, y, z value in the velocity vector get the magnitude of the velocity
    // |v| = sqrt(x^2 + y^2 + z^2)

    float magnitude = 0;
    float ke = 0;

    for(int i = 0; i < v.size(); i++){
        // Get the square of each component and add them
        magnitude += pow(v[i], 2);
        }

    // take the square root
    magnitude = sqrt(magnitude);

    // ke = 1/2 * m * v^2
    ke = 0.5 * m * pow(magnitude, 2);

    // return ke to be added to a particles KE vector
    return ke;
 }

 vector<float> Stat::calcP(vector<float> v, float m){
    // vector p = m * vector v
    vector<float> p;
    for(int i = 0; i < v.size(); i++){
        p.push_back((m * v[i]));
    }

    return p;
 }

 void Stat::calcDelta(){
    // the velcities vector is always the same size as the positions vector
    int size = positions.size();
    int size1 = size - 1;
    int size2 = size - 2;
    
    if(size > 1){
        vector<float> temp;
        for(int i = 0; i < positions[size1].size(); i++){
            float result = (positions[size1][i]) - (positions[size2][i]);
            temp.push_back(result);
        }

        deltaXYZ.push_back(temp);

        vector<float> temp1;
        for(int i = 0; i < velocities[size1].size(); i++){
            float result = (velocities[size1][i]) - (velocities[size2][i]);
            temp1.push_back(result);
        }

        deltaVxyz.push_back(temp1);
    }else{

        vector<float> temp;
        for(int i = 0; i < positions[size1].size(); i++){
            float result = (positions[size1][i]);
            temp.push_back(result);
        }

        deltaXYZ.push_back(temp);

        vector<float> temp1;
        for(int i = 0; i < velocities[size1].size(); i++){
            float result = (velocities[size1][i]);
            temp1.push_back(result);
        }

        deltaVxyz.push_back(temp1);
    }

 }

 void Stat::passIndex(int i){
    printIndex = i;
 }

ostream &operator<<(ostream &out, Stat &a){

    out << a.index << "\t";

    if(printIndex < a.positions.size()){
        out << a.radius << "\t";
        out << a.mass << "\t";

        for(int k = 0; k < a.positions[printIndex].size(); k++){
            out << a.positions[printIndex][k] << "\t";
        }

        for(int k = 0; k < a.velocities[printIndex].size(); k++){
            out << a.velocities[printIndex][k] << "\t";
        }


    }else{
        // The particle has been removed, so we need to do something to get it out of the simulation
        // position -> (-5, -5), velocity -> (0, 0)
        // print no radius and no mass
        out << 0 << "\t";
        out << 0 << "\t";
        out << -5 << "\t" << -5 << "\t" << 0 << "\t" << 0 << "\t";
    }

    out << "\n";
    
    return out;
}


/*
ostream &operator<<(ostream &out, Stat &a)
{
    out << "Idx: " << a.index << "\t";
    out << "R: " << a.radius << "\t";
    out << "M: " << a.mass << "\t";

    // Print all positions
    for (int i = 0; i < a.positions.size(); i++){
        for(int j = 0; j < a.positions[i].size(); j++){
            out << "Pos: " << a.positions[i][j] << "\t";
        }
        
    }      

    // Print all velocites
    for (int i = 0; i < a.velocities.size(); i++){
        for(int j = 0; j < a.velocities[i].size(); j++){
            out << "Vel: " <<  a.velocities[i][j] << "\t";
        }
        
    }  

    // Print all kinetic energies
    for(int i = 0; i < a.KE.size(); i++){
        out << "KE: " << a.KE[i] << "\t";
    }    

    // Print all linear momentums
    for (int i = 0; i < a.P.size(); i++){
        for(int j = 0; j < a.P[i].size(); j++){
            out << "P: " <<  a.P[i][j] << "\t";
        }
        
    }  

    // Print all collision postitions
    for (int i = 0; i < a.collisions.size(); i++){
        out << "Collision: ";
        if(a.collisions[i] == 1){
            out << "Yes" << "\t";
        }else{
            out << "No" << "\t";
        }

    }  

    return out;
}*/
 

/* 

// Print total KE and some info about particles 
ostream &operator<<(ostream &out, Stat &a){
    out << "Idx: " << setw(3) << a.index << "\t";
    out << "R: " << setw(3) << a.radius << "\t";
    out << "M: " << setw(3) << a.mass;

    return out;

} */

/*
ostream &operator<<(ostream &out, Stat &a)
{
    out << "Idx: " << setw(3) << a.index << "\t";
    out << "R: " << setw(3) << a.radius << "\t";
    out << "M: " << setw(3) << a.mass << "\n";

    // Print all positions
    for (int i = 0; i < a.positions.size(); i++){

        out << "Postion: ( ";
        for(int j = 0; j < a.positions[i].size(); j++){
            out << a.positions[i][j] << " ";
        }
        out << ")\t";

        out << "Velocity: ( ";
        for(int j = 0; j < a.velocities[i].size(); j++){
            out << a.velocities[i][j] << " ";
        }
        out << ")\t KE: " << a.KE[i] << "\t";

        out << "Linear Momentum: ( ";
        for(int j = 0; j < a.P[i].size(); j++){
            out << a.P[i][j] << " ";
        }
        out << ")\t";

        out << "Collision: ";
        if(a.collisions[i] == 1){
            out << setw(3) << "Yes" << "\t";
        }else{
            out << setw(3) << "No" << "\t";
        }

        out << "Delta Pos: ( ";
        for(int j = 0; j < a.deltaXYZ[i].size(); j++){
            out << a.deltaXYZ[i][j] << " ";
        }
        out << ")\t";

        out << "Delta V: ( ";
        for(int j = 0; j < a.deltaVxyz[i].size(); j++){
            out << a.deltaVxyz[i][j] << " ";
        }
        out << ")\t";

        out << "\n";
    }      


    return out;
}
*/