/**********************************************************************
 *
 * This code is part of the OOML project
 * Authors: Juan Gonzalez-Gomez, Alberto Valero-Gomez, Rafael Treviño
 *
 * OOML is licenced under the Common Creative License,
 * Attribution-ShareAlike 3.0
 *
 * You are free:
 *   - to Share - to copy, distribute and transmit the work
 *   - to Remix - to adapt the work
 *
 * Under the following conditions:
 *   - Attribution. You must attribute the work in the manner specified
 *     by the author or licensor (but not in any way that suggests that
 *     they endorse you or your use of the work).
 *   - Share Alike. If you alter, transform, or build upon this work,
 *     you may distribute the resulting work only under the same or
 *     similar license to this one.
 *
 * Any of the above conditions can be waived if you get permission
 * from the copyright holder.  Nothing in this license impairs or
 * restricts the author's moral rights.
 *
 * It is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied
 * warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR
 * PURPOSE.
 **********************************************************************/

#ifndef POINT3D_H_INCLUDED
#define POINT3D_H_INCLUDED

#ifdef WIN32
#ifdef OOMLCore_EXPORTS
#define OOMLCore_EXP_DEC __declspec(dllexport)
#else
#define OOMLCore_EXP_DEC __declspec(dllimport)
#endif
#else
#define OOMLCore_EXP_DEC
#endif

#include <core/AbstractObject.h>
#include <core/IndentWriter.h>

#include <utility>

/**
 * \brief 3D point primitive object
 *
 * This class provides a 3D point.
 */
class OOMLCore_EXP_DEC Point3D : public AbstractObject
{
public:
	/**
	 * \brief Default constructor.
	 */
	Point3D() :
		AbstractObject(),
		_x(0.0),
		_y(0.0),
		_z(0.0)
	{}
	/**
	 * \brief Default parametrized constructor.
	 *
	 * \param x Point position in the x axis.
	 * \param y Point position in the y axis.
	 * \param z Point position in the z axis.
	 */
	Point3D(double x, double y, double z) :
		AbstractObject(),
		_x(x),
		_y(y),
		_z(z)
	{}
	/**
	 * \brief Default copy constructor.
	 *
	 * \param other Other object to copy from.
	 */
	Point3D(Point3D const& other) :
		AbstractObject(),
		_x(other._x),
		_y(other._y),
		_z(other._z)
	{}
	/**
	 * \brief Default assignment operator.
	 *
	 * \param other Other object to assign from.
	 */
	Point3D & operator=(Point3D const& other)
	{
		_x = other._x;
		_y = other._y;
		_z = other._z;

		return *this;
	}
	/**
	 * \brief Default destructor.
	 */
	virtual ~Point3D() {}

	/**
	 * \brief Get the x component.
	 *
	 * \return the x component.
	 */
	inline double getX() const { return _x; }

	/**
	 * \brief Get the y component.
	 *
	 * \return the y component.
	 */
	inline double getY() const { return _y; }

	/**
	 * \brief Get the z component.
	 *
	 * \return the z component.
	 */
	inline double getZ() const { return _z; }
	
	/**
	 * \brief Get a negated copy of the point.
	 *
	 * \return a negated copy.
	 */
	Point3D negatedCopy() const { return Point3D(-_x, -_y, -_z); }
	
	/**
	 * \brief Compare function.
	 *
	 * This method determine the order criterion.
	 *
	 * \param rhs Right hand side object to compare.
	 *
	 * \return 0 on equal objects, >0 if this is greater and <0
	 * if it's less.
	 */
	int compare(Point3D const& rhs) const
	{
		double tmp;

		tmp = _x - rhs._x;
		if (tmp)
			return (int)tmp;

		tmp = _y - rhs._y;
		if (tmp)
			return (int)tmp;

		tmp = _z - rhs._z;
		if (tmp)
			return (int)tmp;

		return 0;
	}

  /**
   * \brief Default equal operator.
   *
   * Compares if the points are equal.
   *
   * \param rhs Right hand side object.
   */
  inline bool operator==(Point3D const& rhs) const
  {
    return compare(rhs) == 0;
  }
  /**
   * \brief Default less operator.
   *
   * Compares if one point is less than another.
   *
   * \param rhs Right hand side object.
   */
  inline bool operator<(Point3D const& rhs) const
  {
    return compare(rhs) < 0;
  }
  /**
   * \brief Default plus operator.
   *
   * Sum up this point and another one.
   *
   * \param rhs Right hand side object.
   */
  inline Point3D operator+(Point3D const& rhs) const
  {
    return Point3D(getX() + rhs.getX()
        , getY() + rhs.getY()
        , getZ() + rhs.getZ());
  }
  /**
   * \brief Default minus operator.
   *
   * Substracts another point from this one.
   *
   * \param rhs Right hand side object.
   */
  inline Point3D operator-(Point3D const& rhs) const
  {
    return Point3D(getX() - rhs.getX()
        , getY() - rhs.getY()
        , getZ() - rhs.getZ());
  }

  /**
   * \brief Check if the point is empty.
   *
   * Check if all the components of the point are 0.
   *
   * \return if the point is empty.
   */
  inline bool empty() const
  {
    return (getX() == 0.0)
      && (getY() == 0.0)
      && (getZ() == 0.0);
  }

	/**
	 * \brief Generate SCAD output for this object.
	 *
	 * This method allow the object to write the SCAD code
	 * to the indent writer provided. The writer must be at the
	 * beggining of a line when leaving the method.
	 *
	 * \param writer An instance of indent writer to write to.
	 */
	virtual void genScad(IndentWriter& writer) const;
	/**
	 * \brief Generate AST output for this object.
	 *
	 * This method allow the object to write the AST code
	 * to the indent writer provided. The writer must be at the
	 * beggining of a line when leaving the method.
	 *
	 * \param writer An instance of indent writer to write to.
	 */
	virtual void printAst(IndentWriter& writer) const;

private:
	double _x; /** Point position in the x axis. */
	double _y; /** Point position in the y axis. */
	double _z; /** Point position in the z axis. */
};

#endif // POINT3D_H_INCLUDED
