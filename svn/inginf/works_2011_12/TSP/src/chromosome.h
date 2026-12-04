#ifndef CHROMOSOME_H
#define CHROMOSOME_H

#include "path.h"
#include "citylist.h"
#include <vector>

/*! \brief Mimmicks genetic evolution to create better (shorter) paths from previous paths.
  */

class Chromosome
{
public:

    /*! \brief Initializes a chromosome object with the desired parameters.
        \param n Number of cities
        \param p Population size (number of paths)
        \param pm Probability of mutation.
      */
    Chromosome(int n, int p, int pm);

    /*! \brief Fills the vectors new_chrom and old_chrom with paths.
      */
    void create();

    /*! \brief Calculates and writes the fitness of each path.
      */
    void evaluate();

    /*! \brief Simple bubble sort. Orders the paths according to their fitness (from shortest to longest).
      */
    void sort();

    /*! \brief Copies new_chrom into old_chrom so that new paths may be saved in new_chrom.
      */
    void update();

    /*! \brief Mixes the elements from two different paths to create a new path.
      */
    void cross();

    /*! \brief Alters some of the elements in the vector to open possible loops that formed in the path.
      */
    void mutate();

    /*! \brief Prints the paths in new_chrom if x==0. Prints old_chrom if x==1.
      */
    void print(int x);

    /*! \brief Writes the number of paths (population size).
      */
    void set_p(int p);

    /*! \brief Writes the number of cities.
      */
    void set_n(int n);

    /*! \brief Writes the probablity of mutation.
      */
    void set_pm(int pm);

    /*! \brief Returns the number of cities.
      */
    int get_n();

    /*! \brief Returns the number of paths (population size).
      */
    int get_p();

    /*! \brief Returns the probablity of mutation.
      */
    int get_pm();

    /*! \brief Randomly chooses which paths will be crossed.
      */
    void pickMates();

    Path myPath;
    CityList myList;

    /*! \brief Vector containing the paths of the current generation.
      */
    vector <Path> new_chrom;

    /*! \brief Vector containing the paths of the previous generation.
      */
    vector <Path> old_chrom;

    /*! \brief One of the paths to be crossed.
      */
    int mate1;

    /*! \brief The other path to cross.
      */
    int mate2;

private:
    int p;  //number of paths
    int n;  //number of cities in each path
    int pm; //probability of mutation
};

#endif // CHROMOSOME_H
