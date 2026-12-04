#include "citylist.h"
#include <time.h>
#include <cstdlib> //contains rand()
#include <cmath>
#include <fstream>

CityList::CityList(){}

void CityList::create(){
    srand(time(NULL)); //Generates a seed from the system clock for rand() to work with

    ofstream outfile ("points.data");
    outfile<<"#X   Y"<<endl;

    for (int i=0; i<n; i++){    //generate random coordinates for the cities and save them on the list vector
        double x=rand()%100;
        double y=rand()%100;

        list.push_back(City(x,y));
        outfile<<x<<"   "<<y<<endl;
    }
    outfile.close();
}

void CityList::printlist(){
    cout<<"CityList Vector"<<endl;
    for (int i=0; i<n; i++){
        cout<<"("<<list[i].get_x()<<","<<list[i].get_y()<<")"<<endl;

    }
}

void CityList::calc_distances(){
   //First create the matrix with the correct dimensions
    distances.resize(n);
    for(int i=0; i<n; i++){
        distances[i].resize(n);
    }
    //And fill it with the distance between corresponding cities
    for (int j=0; j<n; j++){
        for (int k=0; k<n; k++){
            if (k<=j){              //Since the matrix is diagonal, we fill half of it with 0s
                distances[j][k]=0;
            }
            else{
                distances[j][k]=abs(sqrt(pow((list[j].get_x()-list[k].get_x()),2)+pow((list[j].get_y()-list[k].get_y()),2)));
            }
        }
    }
}

void CityList::printdistances(){
    cout<<"Distances vector"<<endl;
    for (int j=0; j<n; j++){
        for (int k=0; k<n; k++){
            cout<< distances[k][j];
            cout<<" ";
        }
        cout<<endl;
    }
}

void CityList::set_n(int n){
    this->n=n;
}

double CityList::get_distance(int a, int b){
    if (a<b){ return distances[a][b];}  //the lower number must be first, otherwise we get 0.
    else return distances [b][a];
}
