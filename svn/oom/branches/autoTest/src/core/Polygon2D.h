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

#ifndef POLYGON2D_H_INCLUDED
#define POLYGON2D_H_INCLUDED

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
#include <core/Component2D.h>
#include <core/IndentWriter.h>
#include <core/Point2D.h>
#include <core/PointIndexMap.h>
#include <core/Polygon.h>
#include <core/SharedPtr.h>

#include <algorithm>
#include <vector>

/**
 * \brief Polygon 2D primitive object
 *
 * This class provides a polygon 2D.
 */
class OOMLCore_EXP_DEC Polygon2D : public AbstractObject
{
public:
	/**
	 * \brief Static factory method.
	 *
	 * Creates a polygon 2D to use in other components.
	 *
	 * \return A polygon 2D component.
	 */
	static Component2D create()
	{
		return Component2D(SharedPtr<AbstractObject>(new Polygon2D()));
	}

	/**
	 * \brief Adds a new point in the polygon 2D.
	 *
	 * Adds the point only if it's not yet present.
	 *
	 * \param point Point2D to insert in the polygon 2D.
	 */
	virtual void addPoint(Point2D const& point)
	{
		_point2DIndexMap.addPoint(point);
	}

  /** Vector of indexes. */
  typedef std::vector<unsigned int> IndexVector;

	/**
	 * \brief Adds a new path to the polygon after the last.
	 *
	 * \param path Path indexes to be added to the polygon.
	 */
	virtual void addPath(IndexVector const& path)
	{
		_paths.push_back(IndexedPath::create(path));
	}
	/*
	 * \brief Adds a new path to the polygon 2D after the last.
	 *
	 * \param path Polygon 2D to be added to the polygon.
	 */
	/* \note Disabled until new order
	virtual void addPath(Polygon<Point2D> const& path)
	{
		addPath(IndexedPath::create(path, _point2DIndexMap));
	}
	 */
	/*
	 * \brief Removes a path from the polygon 2D.
	 *
	 * This method removes a path from the polygon 2D.
	 *
	 * \param path Polygon to be removed.
	 */
	/* \note Disabled until new order.
	virtual void removePath(Polygon<Point2D> const& path)
	{
		_paths.erase(std::remove(_paths.begin(), _paths.end(), path), _paths.end());
	}
	 */

	/**
	 * \brief Adds a point with insertor syntax.
	 *
	 * This methods adds a point through the insertor interface only if it's not
	 * yet present.
	 *
	 * \param point Point2D to insert in the polygon 2D.
	 */
	virtual Polygon2D & operator<<(Point2D const& point)
	{
		_point2DIndexMap << point;
		return *this;
	}
	/*
	 * \brief Adds a path with insertor syntax.
	 *
	 * This methods adds a path through the insertor interface.
	 *
	 * \param path Polygon to be added to the polygon.
	 */
  /* \note Disabled until new order
	virtual Polygon2D & operator<<(Polygon<Point2D> const& path)
	{
		addPath(path);
		return *this;
	}
   */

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
	class OOMLCore_EXP_DEC IndexedPath : public AbstractObject
	{
		public:
			/**
			 * \brief Default factory method.
			 *
			 * \param path Polygon 2D to be converted.
			 * \param point2DIndexMap point2DIndexMap used for the conversion.
			 *
			 * \return an IndexedPath indexed by the indexMap of the path.
			 */
			static IndexedPath create(Polygon<Point2D> const& path, PointIndexMap<Point2D> & point2DIndexMap)
			{
				IndexVector v;
				for (Polygon<Point2D>::PointVector::const_iterator it = path.getPoints().begin(); it != path.getPoints().end(); ++it)
				{
					point2DIndexMap.addPoint(*it);
					v.push_back(point2DIndexMap.getIndex(*it));
				}
				return IndexedPath(v);
			}

			/**
			 * \brief Default referenced constructor.
			 *
			 * \param path Path indexes to be converted.
			 *
			 * \return an IndexedPath indexed by the indexMap of the path.
			 */
			static IndexedPath create(IndexVector const& path)
			{
				return IndexedPath(path);
			}

			/**
			 * \brief Default copy constructor.
			 *
			 * \param other Other object to copy from.
			 */
			IndexedPath(IndexedPath const& other) :
				AbstractObject(),
        _v(other._v)
			{}
			/**
			 * \brief Default assignment operator.
			 *
			 * \param other Other object to assign from.
			 */
			IndexedPath & operator=(IndexedPath const& other)
			{
        _v = other._v;
				return *this;
			}
			/**
			 * \brief Default destructor.
			 */
			virtual ~IndexedPath() {}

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
		
		protected:
			/**
			 * \brief Default vector constructor
			 *
			 * \param v Index vector of the path.
			 */
			IndexedPath(IndexVector const& v) :
				AbstractObject(),
        _v(v)
			{}

		private:
      IndexVector _v; /** Path indexes. */
	};

	/**
	 * \brief Default constructor.
	 */
	Polygon2D() :
		AbstractObject(),
		_point2DIndexMap(),
		_paths()
	{}
	/**
	 * \brief Default copy constructor.
	 *
	 * \param other Other object to copy from.
	 */
	Polygon2D(Polygon2D const& other) :
		AbstractObject(),
		_point2DIndexMap(other.getPoint2DIndexMap()),
		_paths(other.getPaths())
	{}
	/**
	 * \brief Default assignment operator.
	 *
	 * \param other Other object to assign from.
	 */
	Polygon2D & operator=(Polygon2D const& other)
	{
		_point2DIndexMap = other.getPoint2DIndexMap();
		_paths = other.getPaths();

		return *this;
	}
	/**
	 * \brief Default destructor.
	 */
	virtual ~Polygon2D() {}

	/**
	 * \brief Get the point index map.
	 *
	 * \return the point to index map.
	 */
	PointIndexMap<Point2D> const& getPoint2DIndexMap() const { return _point2DIndexMap; }

	typedef std::vector<IndexedPath> PathVector; /** A vector of paths. */

	/**
	 * \brief Get the polygon paths.
	 *
	 * \return the paths the polygon is made of.
	 */
	PathVector const& getPaths() const { return _paths; }

	PointIndexMap<Point2D> _point2DIndexMap; /** Points to indexes map. */
	PathVector _paths; /** Paths of the polygon. */
};

#endif // POLYGON2D_H_INCLUDED
