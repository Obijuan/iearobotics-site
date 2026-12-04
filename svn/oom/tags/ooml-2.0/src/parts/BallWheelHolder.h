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

#ifndef BALLWHEEL_H_INCLUDED
#define BALLWHEEL_H_INCLUDED

#ifdef WIN32
#ifdef OOMLParts_EXPORTS
#define OOMLParts_EXP_DEC __declspec(dllexport)
#else
#define OOMLParts_EXP_DEC __declspec(dllimport)
#endif
#else
#define OOMLParts_EXP_DEC
#endif

#include <core/AbstractPart.h>
#include <components/Sphere.h>

/**
 * \brief Ball Wheel Holder primitive object
 *
 * This class provides a simple wheel.
 */
class OOMLParts_EXP_DEC BallWheelHolder : public AbstractPart
{
public:
	/**
	 * \brief Default constructor.
	 */
	BallWheelHolder() :
		 AbstractPart(),
		 _radius(8),
		 _radius_inc(0.5),
		 _wallThickness(2.5),
		 _gapWidth(5.),
		 _holeSize(3.),
		 _baseThickness(3.),
		 _totalHeight(0)
	{
		 _effectiveRadius = _radius + _radius_inc;
		 _baseHeight = 2.*_radius+_wallThickness*2.;
		 _baseWidth = _wallThickness*4.+2.*_radius;
		 _height= 2.5*_radius;

		 rebuild();
	}
	BallWheelHolder(double totalHeight) :
		 AbstractPart(),
		 _radius(8),
		 _radius_inc(0.5),
		 _wallThickness(2.5),
		 _gapWidth(5.),
		 _holeSize(3.),
		 _baseThickness(3.),
		 _totalHeight(totalHeight)
	{
		 _effectiveRadius = _radius + _radius_inc;
		 _baseHeight = 2.*_radius+_wallThickness*2.;
		 _baseWidth = _wallThickness*4.+2.*_radius;
		 _height= 2.5*_radius;

		 rebuild();
	}
	/**
	 * \brief Default destructor.
	 */
	virtual ~BallWheelHolder() {}

//	Component getBall();

	static Component create(double totalHeight=0){
		 return BallWheelHolder(totalHeight);
	}

protected:
	/**
	 * \brief Build the piece.
	 *
	 * This method build the piece from simpler objects.
	 *
	 * \return The piece built.
	 */
	virtual Component build();

private:
	double _radius; // = 17/2;
	double _wallThickness; // = 2.5;
	double _gapWidth; // = 5;
	double _height; //<! Height from ball to base
	double _holeSize; // = 3
	double _baseHeight;
	double _baseWidth;
	double _baseThickness; // = 3;
	double _effectiveRadius;
	double _totalHeight;

	double _radius_inc; // = 0.5
};

#endif // SIMPLEWHEEL_H_INCLUDED
