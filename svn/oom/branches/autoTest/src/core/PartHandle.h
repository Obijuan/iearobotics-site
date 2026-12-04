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

#ifndef PARTHANDLE_H_INCLUDED
#define PARTHANDLE_H_INCLUDED

#ifdef WIN32
#ifdef OOMLCore_EXPORTS
#define OOMLCore_EXP_DEC __declspec(dllexport)
#else
#define OOMLCore_EXP_DEC __declspec(dllimport)
#endif
#else
#define OOMLCore_EXP_DEC
#endif

#include <core/Point3D.h>

/**
 * \brief Generic position handle object.
 *
 * This class provides a position handle.
 */
class OOMLCore_EXP_DEC PartHandle
{
public:
	/**
	 * \brief Default constructor.
	 */
  PartHandle() :
    _position(),
    _rotation()
  {}
	/**
	 * \brief Default parametrized constructor.
	 *
	 * \param position Handle position point.
	 * \param rotation Handle rotations around X, Y and Z axes (in point form).
	 */
  PartHandle(Point3D const& position, Point3D const& rotation) :
    _position(position),
    _rotation(rotation)
  {}
	/**
	 * \brief Default copy constructor.
	 *
	 * \param other Other object to copy from.
	 */
	PartHandle(PartHandle const& other) :
		_position(other.getPosition()),
		_rotation(other.getRotation())
	{}
	/**
	 * \brief Default assignment operator.
	 *
	 * \param other Other object to assign from.
	 */
	PartHandle & operator=(PartHandle const& other)
	{
		_position = other.getPosition();
		_rotation = other.getRotation();
		return *this;
	}
	/**
	 * \brief Default destructor.
	 */
	virtual ~PartHandle() {}

  /**
   * \brief Gets the position point.
   *
   * \return handle position point.
   */
  Point3D const& getPosition() const
  {
    return _position;
  }
  /**
   * \brief Sets the position point.
   *
   * \param position New handle position point.
   */
  void setPosition(Point3D const& position)
  {
    _position = position;
  }
  /**
   * \brief Gets the rotation angles (in point form).
   *
   * \return handle rotation angles (in point form).
   */
  Point3D const& getRotation() const
  {
    return _rotation;
  }
  /**
   * \brief Sets the rotation angles (in point form).
   *
   * \param normal New handle rotation angles (in point form).
   */
  virtual void setRotation(Point3D const& rotation)
  {
		_rotation = rotation;
  }

private:
	Point3D _position; /** Handle position point. */
	Point3D _rotation; /** Handle rotation angles (in point form). */
};

#endif // PARTHANDLE_H_INCLUDED
