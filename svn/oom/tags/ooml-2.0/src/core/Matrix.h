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

#ifndef MATRIX_H_INCLUDED
#define MATRIX_H_INCLUDED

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

#include <algorithm>
#include <vector>

/**
 * \brief Generic matrix primitive object
 *
 * This class provides a generic matrix.
 */
template <typename T, int ROWS, int COLUMNS>
class OOMLCore_EXP_DEC Matrix : public AbstractObject
{
public:
	/** Definition of a vector of elements. row by row. */
	typedef std::vector<T> ElementsVector;

	/**
	 * \brief Default constructor.
	 */
	Matrix() :
		AbstractObject(),
		_elements()
	{
		_elements.reserve(ROWS * COLUMNS);
		for (unsigned int i=0; i < ROWS * COLUMNS; ++i)
			_elements[i] = 0.0;
	}
	/**
	 * \brief Default parametrized constructor.
	 *
	 * \param elements Matrix elements. row by row.
	 */
  Matrix(ElementsVector const& elements) :
    AbstractObject(),
    _elements(elements)
  {}
	/**
	 * \brief Default copy constructor.
	 *
	 * \param other Other object to copy from.
	 */
	Matrix(Matrix const& other) :
		AbstractObject(),
		_elements(other._elements)
	{}
	/**
	 * \brief Default assignment operator.
	 *
	 * \param other Other object to assign from.
	 */
	Matrix & operator=(Matrix const& other)
	{
		_elements = other._elements;
		return *this;
	}
	/**
	 * \brief Default destructor.
	 */
	virtual ~Matrix() {}

	/**
	 * \brief Matrix add operator.
   *
   * This method adds elements in the resulting matrix.
	 *
	 * \param matrix Matrix to be added to the Matrix.
	 */
	virtual Matrix & operator+(Matrix<T, ROWS, COLUMNS> const& matrix)
	{
		for (unsigned int i=0; i < ROWS * COLUMNS; ++i)
			_elements[i] += matrix._elements[i];
		return *this;
	}
	/**
	 * \brief Matrix sub operator.
   *
   * This method subs elements in the resulting matrix.
	 *
	 * \param matrix Matrix to be substracted to the Matrix.
	 */
	virtual Matrix & operator-(Matrix<T, ROWS, COLUMNS> const& matrix)
	{
		for (unsigned int i=0; i < ROWS * COLUMNS; ++i)
			_elements[i] -= matrix._elements[i];
		return *this;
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
	ElementsVector _elements; /** Matrix elements. row by row. */
};

template <typename T, int ROWS, int COLUMNS>
void Matrix<T, ROWS, COLUMNS>::genScad(IndentWriter& writer) const
{
	writer << "[";
	for (unsigned int i=0; ; )
	{
		writer << "[";
		for (unsigned int j=0; ; )
		{
			writer << _elements[i * ROWS + j];
			if (++j == ROWS)
				break;
			writer << ", ";
		}
		if (++i == COLUMNS)
			break;
		writer << ", ";
	}
	writer << "]";
}

template <typename T, int ROWS, int COLUMNS>
void Matrix<T, ROWS, COLUMNS>::printAst(IndentWriter& writer) const
{
	writer << "MATRIX([";
	for (unsigned int i=0; ; )
	{
		writer << "[";
		for (unsigned int j=0; ; )
		{
			writer << _elements[i * ROWS + j];
			if (++j == ROWS)
				break;
			writer << ", ";
		}
		if (++i == COLUMNS)
			break;
		writer << ", ";
	}
	writer << "])";
}

#endif // MATRIX_H_INCLUDED
