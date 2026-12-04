#include "city.h"
#include "citylist.h"
#include "path.h"
#include "chromosome.h"
#include <fstream>
#include <iostream>
#include <stdio.h>
#include <cstdlib>
#include <time.h>

using namespace std;

int main (){

    time_t t1=time(NULL);
    time_t t2;

    cout<<endl<<"---TRAVELLING SALESMAN PROBLEM---"<<endl;
    cout<<"  A genetic algorithm approach"<<endl<<endl;

    int n=100;          //number of cities
    const int p=114;    //population size (number of paths)
    int pm=50;          //probability of mutation
    int maxGen=50000;   //number of generations (should be increased if n>150)
    double prevFit=0;
    int it=0;

    cout<<"Map: "<<n<<" cities."<<endl;
    cout<<"Max number of generations: "<<maxGen<<endl;
    cout<<"Working... [This may take a few minutes]"<<endl;

    ofstream fitnessfile ("fitness.data");
    fitnessfile<<"#Gen   Fitness"<<endl;

    Chromosome myChrom(n,p,pm);
    myChrom.create();
    myChrom.update();

    for(int i=0; i<maxGen; i++){
        myChrom.cross();
        myChrom.mutate();
        myChrom.evaluate();
        myChrom.sort();
        myChrom.new_chrom.resize(p);
        myChrom.update();
        fitnessfile<<i<<"       "<<myChrom.old_chrom[0].get_fitness()<<endl;
        if (prevFit==myChrom.old_chrom[0].get_fitness()){
            it++;
        }
        else{
            prevFit=myChrom.old_chrom[0].get_fitness();
            it=0;
        }

        if (it>=500){i=maxGen;}	//if the fitness does not improve in 500 generations, assume the solution has been reached
        						//if n>100, it should be increased to 1000-1500

    }

    cout<<"Computation done"<<endl;
    cout<<"Generating graphs...";

    fitnessfile.close();

    ofstream pointsfile ("finalpoints.data");
    pointsfile<<"#X   Y"<<endl;

    for (int i=0; i<n; i++){
        int city=myChrom.new_chrom[0].path[i];
        pointsfile<<myChrom.myList.list[city].get_x()<<"    "<<myChrom.myList.list[city].get_y()<<endl;
    }

    pointsfile<<myChrom.myList.list[myChrom.new_chrom[0].path[0]].get_x()<<"    "<<myChrom.myList.list[myChrom.new_chrom[0].path[0]].get_y()<<endl;

    system("gnuplot mapscript.txt");
    system("gnuplot firstscript.txt");
    system("gnuplot finalscript.txt");
    system("gnuplot fitnesscript.txt");

    cout<<"Done."<<endl;
    cout<<"Graphs, maps, and data saved to folder /src."<<endl;

    t2=time(NULL);

    time_t total=t2-t1;
    cout<<"Running time: "<<total<<" seconds"<<endl;

    return 0;

}
