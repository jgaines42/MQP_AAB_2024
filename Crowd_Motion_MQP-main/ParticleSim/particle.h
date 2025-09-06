#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
using std::setw;
using std::cin;
using std::cout;
using std::istream;
using std::ostream;
using std::vector;
using std::endl;


#define DIM 2
#define xmax 11
#define ymax 10
// We assume that the bottom left is (0, 0) so we are only dealing with postive numbers
#define xmin 0
#define ymin 0



class Particle{
    public:
        Particle();
        Particle(int, float, float, vector<float>);
        Particle(int, float, float, vector<float>, vector<float>, vector<float>, vector<float>, vector<float>);
        //Particle(vector<float>, float, vector<float>);
        //Particle(vector<float>, float, vector<float>, vector<float>); 
        void update(float);
        void hitWall();
        bool operator==(const Particle &) const;  //operator<< ??
        void bounce(Particle &);
        void bounce();
        friend ostream &operator<<(ostream &, Particle &);
        friend istream &operator>>(istream &, Particle &);

        float distance(Particle&);
        bool hit(Particle&);

        vector<float> exitPath(vector<float>, vector<vector<float>>);
        float hypotenuse(vector<float>, vector<float>);
        void setVelocities(vector<vector<float>>, float);
        void setDirection(float);
        void setShoulders();

        vector<float> getCoordinates();

        void passTime(int&);

        // Function to compare the position of the particle + radius against the location of an exit
        bool checkExits(vector<vector<float>> &, float &);

    private:
        //vector<float> radii; 
        float radius; 
        float leftRadius;
        float rightRadius;
        float mass;
        int index;
        vector<float> velocity;
        vector<float> coordinates;
        vector<float> leftCoordinates;
        vector<float> rightCoordinates;
        vector<float> direction;
        int collision;
};
