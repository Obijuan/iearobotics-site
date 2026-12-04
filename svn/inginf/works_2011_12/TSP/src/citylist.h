#ifndef CITYLIST_H
#define CITYLIST_H

#include "city.h"
#include <iostream>
#include <vector>

using namespace std;

/*! \brief Cointains a vector with the cities in their order of creation and a triangular matrix
    with the distance between any two cities.
  */

class CityList{
public:

    /*! \brief Initializes a CityList object.
        \note create() and calc_distances() must be called subsequently.
      */
    CityList();

    /*! \brief Fills the vector "list" with randomly generated cities.
      */
    void create();

    /*! \brief Prints the list vector.
      */
    void printlist();

    /*! \brief Prints the distances matrix.
      */
    void printdistances();

    /*! \brief Calculates the distance between every city and saves the result in the matrix "distances".
      */
    void calc_distances();

    /*! \brief Returns the distance between cities a and b.
      */
    double get_distance(int a, int b);

    /*! \brief Writes the number of cities.
      */
    void set_n(int);

    /*! \brief Vector containing the cities in their order of creation.
      */
    vector <City> list;

    /*! \brief Matrix containing the distances between cities.
      */
    vector <vector <double> > distances;


private:

    /*! \brief Number of cities.
      */
    int n;
};

#endif // CITYLIST_H
