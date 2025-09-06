#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using std::cin;
using std::cout;
using std::setw;
using std::istream;
using std::ostream;
using std::vector;

using namespace std; 

class Stat{
    public:
        // set up objects
        Stat();
        Stat(int, float, float, int, vector<float>, vector<float>, Stat&);
        Stat(int, float, float, int, vector<float>, vector<float>);

        // calculate the kinetic energy for given x and y vector compents and particle mass
        float calcKE(vector<float>, float);

        // calculate linear momentum
        vector<float> calcP(vector<float>, float);

        // Check deltaX/deltaY - if it changes too much, say something went wrong - could 
        // possibly just check in excel when we do position/velocity over time any jumps will be noticible
        // collisions could effect this

        void calcDelta();

        void passIndex(int);


        friend ostream &operator<<(ostream &out, Stat&);

        // Not currently using - code must be changed if we want to keep track of this
        vector<float> KE;

    private:
        int index;
        float radius;
        float mass;

        // vector containing time steps
        //vector<int> times;

        // vector of a vector - multiple updates of position/velocity each with x y z coordinates
        vector<vector<float>> positions;
        vector<vector<float>> velocities;
        
        // Vector for the linear momentum of each particle
        vector<vector<float>> P;
        
        // Assuming file gives input 1 at the position that the hit took place and 0 otherwise
        vector<int> collisions;

        // To calculate change in a variables -> deltaX = x2 - x1
        vector<vector<float>>  deltaXYZ;      
        vector<vector<float>>  deltaVxyz;   

};