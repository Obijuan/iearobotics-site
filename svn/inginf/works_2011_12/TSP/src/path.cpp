#include "path.h"
#include <iostream>
#include <algorithm>



Path::Path(){}

Path::Path(int x, int n){
    set_n(n);
    try{
        if(x==0){
            for (int i=0; i<n; i++){
                reference.push_back(0);
            }
        }

        else throw 99;
    }

    catch (int i){
        if (i==99){
            cerr<<"ERROR: First parameter in Path(int, int) must be 0"<<endl;
        }
    }
}

void Path::createRef(){ //generates a reference path with the cities in order of creation
    for (int i=0; i<n; i++){
        reference.push_back(i);
    }
}

void Path::create(){    //to create a different path we copy the reference vector and shuffle its contents
    for(int i=0; i<n; i++){
        path.push_back(reference[i]);
    }
    random_shuffle(path.begin(),path.end());
}

void Path::printpath(){
    for (int i=0; i<n; i++){
        cout<<path[i]<<" ";
    }
}

void Path::set_n(int n){
    this->n=n;
}

void Path::set_fitness(double f){
    fitness=f;
}

double Path::get_fitness(){
    return fitness;
}

bool Path::isInPath (int x, int s, int e){
    bool belongs=0;
    for (int i=s; i<=e; i++){
        if (path[i]==x){
            belongs=1;
        }
    }
    return belongs;
}
