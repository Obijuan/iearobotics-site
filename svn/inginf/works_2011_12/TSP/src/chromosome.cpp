#include "chromosome.h"
#include "path.h"
#include <iostream>
#include <algorithm>
#include <time.h>
#include <cstdlib> //contains rand()
#include <cmath>

Chromosome::Chromosome(int n, int p, int pm){
    set_n(n);
    set_p(p);
    set_pm(pm);
    myList.create();
    myList.calc_distances();
    myPath.createRef();
}

void Chromosome::set_p(int p){
    this->p=p;
}

void Chromosome::set_n(int n){
    this->n=n;
    myPath.set_n(n);
    myList.set_n(n);
}

void Chromosome::set_pm(int pm){
    this->pm=pm;
}

int Chromosome::get_n(){
    return n;
}

int Chromosome::get_p(){
    return p;
}

int Chromosome::get_pm(){
    return pm;
}

void Chromosome::print(int x){  //0 prints new_chrom, 1 prints old_chrom.
    if(x==0){
        cout<<"NEW CHROM"<<endl;
        int i=0;
        while(i<p){
            cout<<i<<": ";
            cout <<"fit: "<<new_chrom[i].get_fitness()<<endl;
            i++;
        }
        cout<<"------------------------------"<<endl<<endl;
    }

    else if (x==1){
        cout<<"OLD CHROM"<<endl;
        int i=0;
        while(i<p){
            cout<<i<<": ";
            cout <<"fit: "<<old_chrom[i].get_fitness()<<endl;
            i++;
        }
        cout<<"------------------------------"<<endl<<endl;
    }
}

void Chromosome::create(){

    for (int i=0; i<p; i++){
        new_chrom.push_back(myPath);
    }

    for (int i=0; i<p; i++){
        new_chrom[i].create();
    }

    Path emptyPath (0, get_n());

    for (int i=0; i<p; i++){
        old_chrom.push_back(emptyPath);
    }

    for (int i=0; i<p; i++){
        old_chrom[i].create();
    }
}

void Chromosome::evaluate(){
    for (int k=0; k<p; k++){
        double fitness=0;
        for(int i=0; i<(n-1); i++){
            fitness=fitness+myList.get_distance(new_chrom[k].path[i],new_chrom[k].path[i+1]);
        }
        fitness=fitness+myList.get_distance(new_chrom[k].path[n-1],new_chrom[k].path[0]);
        new_chrom[k].set_fitness(fitness);
    }
}

void Chromosome::sort(){
    int change=1;
    while (change!=0){
        change=0;
        for (int i=0; i<new_chrom.size()-1; i++){
            if (new_chrom[i].get_fitness()>new_chrom[i+1].get_fitness()){
                swap(new_chrom[i],new_chrom[i+1]);
                change=1;
            }
        }
    }
}

void Chromosome::update(){
    for (int i=0; i<old_chrom.size(); i++){
        old_chrom[i]=new_chrom[i];
    }
}

void Chromosome::cross(){
    new_chrom[0]=old_chrom[0];  //Mantain the two paths with the best fitness
    new_chrom[1]=old_chrom[1];

    for (int i=2; i<113; i++){
        int start, end;

        start=(int)rand()% ((n-1)+1);

        if (start==n){end=n;}
        else {
            end=(int)(rand()% (n-start)+start);
        }


        pickMates();    //generates mate1 and mate2

        for (int k=start; k<=end; k++){ //copy a random section of the vector
            new_chrom[i].path[k]=old_chrom[mate1].path[k];
        }

       int it=0;

        for (int j=0; j<n; j++){    //Now fill it with the remaining elements

            if ((it<start) || (it>end)){
                if ((new_chrom[i].isInPath(old_chrom[mate2].path[j], start, end)==0)){ //if the number is not already in the section we copied...
                    new_chrom[i].path[it]=old_chrom[mate2].path[j];                        //copy it!
                    it++;
                }
            }

            else if (it==start){
                if ((new_chrom[i].isInPath(old_chrom[mate2].path[j], start, end)==0)){
                    it=end+1;
                    new_chrom[i].path[it]=old_chrom[mate2].path[j];
                    it++;
                }
            }
        }
    }
}

void Chromosome::pickMates(){

    float x=(rand()%100+1)/(float)100;          //x for first mate
    mate1=(int)floor(pow((-log(x)+10),2)-100);  //picker function (shorter paths have a higher chance of being picked)
                                                //the highest number that this function will generate is 113.
                                                //That is why we use population size=113

    x=(rand()%100+1)/(float)100;                //repeat for second mate
    mate2=(int)floor(pow((-log(x)+10),2)-100);

    while (mate1==mate2){                       //always have different mates!
        x=(rand()%100+1)/(float)100;
        mate2=(int)floor(pow((-log(x)+10),2)-100);
    }
}

void Chromosome::mutate(){                      //Invert a random section of the vector
    for (int i=0; i<p; i++){                    //This opens loops in the path.
        if (rand()%100<pm){
            int start, end;
            start=(int)rand()% ((n-1)+1);
            if (start==n){end=n;}
            else {
                end=(int)(rand()% (n-start)+start);
            }

            for (int k=0; k<((end-start)/2); k++){
                swap (new_chrom[i].path[start+k], new_chrom[i].path[end-k]);
            }
        }
    }
}
