#ifndef CITY_H
#define CITY_H

/*! \brief Point ("City") that the path must go through.
 */

class City{
public:
    /*! \brief Initializes a city with coordinates (x,y).
      */
    City(double x,double y);

    /*! \brief Writes the x coordinate.
      */
    void set_x(double x);

    /*! \brief Writes the y coordinate.
      */
    void set_y(double y);

    /*! \brief Returns the x coordinate.
      */
    double get_x();

    /*! \brief Returns the y coordinate.
      */
    double get_y();


private:
    /*! \brief x coordinate of the city.
      */
    double x;

    /*! \brief y coordinate of the city.
      */
    double y;
};

#endif // CITY_H
