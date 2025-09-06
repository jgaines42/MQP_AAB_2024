# Makefile for Simulations of High-density Crowds MQP

#### COMMANDS ####
# make simulation -> runs with ./a.out
# make stats -> runs with ./a.exe
# make data -> runs with ./data
# make clean 

# Define compiler
CXX := g++

# include -Wall to display all warnings
CXXFLAGS := -g

simulation: ./ParticleSim/particle_sim.o ./ParticleSim/particle.o 
	$(CXX) ./ParticleSim/particle_sim.o ./ParticleSim/particle.o -o a.out $(CXXFLAGS)
./ParticleSim/particle_sim.o: ./ParticleSim/particle.cpp ./ParticleSim/particle.h
./ParticleSim/particle.o: ./ParticleSim/particle_sim.cpp ./ParticleSim/particle.h


stats: ./statistics/calculate.o ./statistics/statistic.o
	$(CXX) ./statistics/calculate.o ./statistics/statistic.o -o a.exe $(CXXFLAGS)
./statistics/calculate.o: ./statistics/statistic.cpp ./statistics/statistic.h
./statistics/statistic.o: ./statistics/calculate.cpp ./statistics/statistic.h

data: ./gen_particles/generate_particles.o
	$(CXX) ./gen_particles/generate_particles.o -o data $(CXXFLAGS)
./gen_particles.generate_particles.o: 



clean: 
	rm -f simulation ./ParticleSim/*.o
	rm -f stats ./statistics/*.o
	rm -f data ./gen_particles/*.o