#include "particle.h"
#include <vector>

int t = 0;

Particle::Particle()
{
    radius = 1;
    leftRadius = radius * 0.5;
    rightRadius = radius * 0.5;
    collision = 0;
}

// Particle build function with only position vector
Particle::Particle(int idx, float r, float m, vector<float> xyz)
{
    index = idx;
    radius = r;
    leftRadius = radius * 0.5;
    rightRadius = radius * 0.5;
    mass =  m;
    coordinates = xyz;

    collision = 0;


    for (int i = 0; i < coordinates.size(); i++)
    {
        velocity[i] = 0;
    }

    
}

// Particle build function with position and velocity vectors AND direction vector
Particle::Particle(int idx, float r, float m, vector<float> xyz, vector<float> v, vector<float> dir, vector<float> shoulder1, vector<float> shoulder2)
{
    index = idx;
    radius = r;
    //radii = r;
    leftRadius = radius * 0.5;
    rightRadius = radius * 0.5;
    mass = m;
    coordinates = xyz;
    direction = dir;
    velocity = v;
    collision = 0;

    leftCoordinates = shoulder1;
    rightCoordinates = shoulder2;
    
}

void Particle::passTime(int& s){
    t = s;
}


// Function for printing out results
ostream &operator<<(ostream &out, Particle &a)
{
    out << t << "\t";
    out << a.index << "\t";
    out << a.radius << "\t"; // only printing out the middle or "head" radius
    out << a.mass << "\t";
    //out << a.collision << "\t";

    // out << "Left Shoulder: (" << setw(6) << a.leftCoordinates[0] << ", " 
    //     << setw(6) << a.leftCoordinates[1] << ")\t";
    // out << "Right Shoulder: (" << setw(6) << a.rightCoordinates[0] << ", " 
    //     << setw(6) << a.rightCoordinates[1] << ")\t";

    for (int i = 0; i < a.coordinates.size(); i++)
    {
        out << setw(6) <<  a.coordinates[i] << "\t";
    }

    for (int i = 0; i < a.velocity.size(); i++)
    {
        out << setw(6) << a.velocity[i] << "\t";
    }

   
    // Print the shoulders as if they were their own particles
    // newline radius mass coordinates velocities
    out << '\n' << t << "\t" << a.index + 1 << "\t";

    out << a.leftRadius << "\t" << 0.25 << "\t";
    
    for (int i = 0; i < a.leftCoordinates.size(); i++)
    {
        out << setw(6) <<  a.leftCoordinates[i] << "\t";
    }

    for (int i = 0; i < a.velocity.size(); i++)
    {
        out << setw(6) << a.velocity[i] << "\t";
    }

    // Print right shoulder
    out << '\n' << t << "\t" << a.index + 2 << "\t";
    out << a.rightRadius << "\t" << 0.25 << "\t";
    
    for (int i = 0; i < a.rightCoordinates.size(); i++)
    {
        out << setw(6) <<  a.rightCoordinates[i] << "\t";
    }

    for (int i = 0; i < a.velocity.size(); i++)
    {
        out << setw(6) << a.velocity[i] << "\t";
    }

    return out;
}

// Multiplies the velocity along each axis with the length of the timestep  
// Adds it to the position along each axis
// Sets the position equal to this new value
void Particle::update(float timeStep) 
{
    // head particle's position
    for (int i = 0; i < coordinates.size(); i++)
    {
        coordinates[i] += velocity[i] * timeStep;
        leftCoordinates[i] += velocity[i] * timeStep;
        rightCoordinates[i] += velocity[i] * timeStep;
    }
}

// Helper func to determine the distance between two particles
float Particle::distance(Particle& particle2) 
{
    float sum = 0.0;
    for (int i = 0; i < particle2.coordinates.size(); i++ ) 
    {
        float dif = this->coordinates[i] - particle2.coordinates[i];
        sum += dif * dif;
    }
    float ans = sqrt(sum);
    // print distance to terminal
    cout << "Distance: " << ans << endl;
    return ans;
}

// Helper function to determine if the particles hit
// Checks whether the sum of the radii < than the distance between particles
bool Particle::hit(Particle& particle2)
{
    float dist = this->distance(particle2);
    float sumR = this->radius + particle2.radius;  // head radius collision
    float sumLeftR = this->leftRadius + particle2.rightRadius;  // left circle collision
    float sumRightR = this->rightRadius + particle2.leftRadius;  // right circle collision
    return dist < sumR || dist < sumLeftR || dist < sumRightR;  // true if they hit ???
    //return dist < sumR;
}

// Checks to see if particles hit and updates velocities accordingly if they do
void Particle::bounce(Particle& particle2) 
{
    // Uses the helper function to find distance between centers
    float dist = this->distance(particle2);

    // Uses the helper function to determine whether particles overlap/hit
    if (Particle::hit(particle2)) {  
        // Collision detected
        // record that there was a collision
        collision = 1;
        particle2.collision = 1;
        // initialized relative velocity, distance, and dvdr
        vector<float> relativeVelocity(coordinates.size());
        vector<float> relativeDistance(coordinates.size());
        float dvdr = 0;

        // find relative velocity and distance of particles along all dimensions
        // calculate dvdr (parameter used to find impulse)
        for (int i = 0; i < velocity.size(); i++) 
        {
            relativeVelocity[i] = velocity[i] - particle2.velocity[i];
            relativeDistance[i] = coordinates[i] - particle2.coordinates[i];
            dvdr += relativeDistance[i] * relativeVelocity[i];
        }

        // calculate the scalar impulse
        float Impulse = (2 * mass * particle2.mass * dvdr) / (dist * (mass + particle2.mass));

        // break scalar impulse into vector components and use them to update velocities
        for (int i = 0; i < velocity.size(); ++i) 
        {
            float vectorImpulse = Impulse * relativeDistance[i] / dist;
            velocity[i]  = velocity[i] - vectorImpulse / mass;
            particle2.velocity[i] = particle2.velocity[i] + vectorImpulse / particle2.mass;
        }        

        float velocityAlongNormal = 0.0;

        // balls moving apart do nothing
        //if (velocityAlongNormal > 0) return;
    }
    
    else
    {
        // there is no collision add 0 to the collisions vectors
        collision = 0;
        particle2.collision = 0;
    }
}

// When the particle reaches the bounds of the box it reverses velocity along the normal and adjusts its position to remain in bounds
void Particle::hitWall() 
{

    // Shoulders should always be the same size
    float shoulderRadius = rightRadius;

    // If one of the shoulders hits a wall, change the position of all three particles
    if(coordinates[0] < xmin + radius + shoulderRadius){
        // Change the direction
        velocity[0] = -velocity[0];
        // Reset the position so it is not overlapping with the wall
        coordinates[0] = 2 * (xmin + radius + shoulderRadius) - coordinates[0];
        setShoulders();
    }

    if(coordinates[0] > xmax - radius - shoulderRadius){
        velocity[0] = -velocity[0];
        coordinates[0] = 2 * (xmin - radius - shoulderRadius) - coordinates[0];
        setShoulders();
    }

    if(coordinates[1] < ymin + radius + shoulderRadius){
        velocity[1] = -velocity[1];
        coordinates[1] = 2 * (xmin + radius + shoulderRadius) - coordinates[1];
        setShoulders();

    }

    if(coordinates[1] > ymax - radius - shoulderRadius){
        velocity[1] = -velocity[1];
        coordinates[1] = 2 * (xmin - radius - shoulderRadius) - coordinates[1];
        setShoulders();
    }

    // Just in case something goes wrong and a particle runs head first into a wall
    if(coordinates[0] < xmin + radius){
        // Change the direction
        velocity[0] = -velocity[0];
        // Reset the position so it is not overlapping with the wall
        coordinates[0] = 2 * (xmin + radius) - coordinates[0];
        setShoulders();
        cout << "Error 1: Particle ran straight into a wall" << endl;
    }

    if(coordinates[0] > xmax - radius){
        velocity[0] = -velocity[0];
        coordinates[0] = 2 * (xmin - radius) - coordinates[0];
        setShoulders();
        cout << "Error 2: Particle ran straight into a wall" << endl;
    }

    if(coordinates[1] < ymin + radius){
        velocity[1] = -velocity[1];
        coordinates[1] = 2 * (xmin + radius) - coordinates[1];
        setShoulders();
        cout << "Error 3: Particle ran straight into a wall" << endl;
    }

    if(coordinates[1] > ymax - radius){
        velocity[1] = -velocity[1];
        coordinates[1] = 2 * (xmin - radius) - coordinates[1];
        setShoulders();
        cout << "Error 4: Particle ran straight into a wall" << endl;

    }
    
}

// Helper function that runs through all possible exits and creates a list of distances from the given point
vector<float> Particle::exitPath(vector<float> position, vector<vector<float>> exitList) 
{
    vector<float> exitDistances(exitList.size());
    for (int i = 0; i < exitList.size(); i++) 
    {
        exitDistances[i] = (hypotenuse(position, exitList[i]));
    }
    return exitDistances;
}


// Helper function that calculates the hypotenuse between two sets of coordinates
float Particle::hypotenuse(vector<float> list1, vector<float> list2) 
{
    int sum = 0;
    for (int i = 0; i < list1.size(); i++) 
    {
        sum += (list1[i] - list2[i]) * (list1[i] - list2[i]);
    }
    return sqrt(sum);
}

// Helper function that finds the shortest path to an exit and sets the velocity accordingly
void Particle::setVelocities(vector<vector<float>> exits, float speed) 
{
    vector<float> exitList = exitPath(coordinates, exits);
    float closestExit = exitList[0];
    int closestIndex = 0;

    for (int i = 0; i < exitList.size(); i++) 
    {
        if (closestExit > exitList[i])
        {
            closestExit = exitList[i];
            closestIndex = i;
        }
    }

    for (int i = 0; i < velocity.size(); i++) 
    {
        velocity[i] = speed * (exits[closestIndex][i] - coordinates[i]) / closestExit;
        cout << velocity[i] << "\n";
    }
}

// Iterates through the vector of exits, if a particle is sufficiently close to an exit, return true so the particle can be removed
bool Particle::checkExits(vector<vector<float>> &exits, float &l){
    // exit = <x, y, alignment>
    for (int i = 0; i < exits.size(); i++){
        // hard code error for now
        float error = 0.5;

        // The exit is parallel to the x-axis
        if (exits[i][3] == 0)
        {
            // Exit is between x coordinates
            if ((exits[i][0] - (l/2) - error) <= coordinates[0] && (exits[i][0] + (l/2) + error) >= coordinates[0])
            {

                // check if exit is between y coordinates
                if (coordinates[1] >= (exits[i][1] - radius - error) && coordinates[1] <= (exits[i][1] + radius + error))
                {
                    return true;
                }
            }
        }
        // The exit is parallel to the y-axis
        else if (exits[i][3] == 1)
        {
            // Exit is between y coordinates
            if ((exits[i][1] - (l/2)) <= coordinates[1] && (exits[i][1] + (l/2)) >= coordinates[1])
            {

                // check if exit is between x coordinates
                if (coordinates[0] >= (exits[i][0] - radius - error) && coordinates[0] <= (exits[i][0] + radius + error))
                {
                    return true;
                }
            }
        }

    }

    return false;
}

void Particle::setDirection(float speed) 
{
    for (int i = 0; i < velocity.size(); i++) 
    {
        direction[i] = velocity[i] / speed;
    }
}

void Particle::setShoulders() 
{
    leftCoordinates[0] = coordinates[0] - (radius * direction[1]);
    leftCoordinates[1] = coordinates[1] + (radius * direction[0]);
    rightCoordinates[0] = coordinates[0] + (radius * direction[1]);
    rightCoordinates[1] = coordinates[1] - (radius * direction[0]);

    cout << leftCoordinates[0] << " " << leftCoordinates[1] << "\n";
    cout << rightCoordinates[0] << " " << rightCoordinates[1] << "\n";
}