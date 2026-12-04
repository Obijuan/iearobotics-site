#ifndef ARDUINOUNO_H_INCLUDED
#define ARDUINOUNO_H_INCLUDED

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

/**
 * \brief Arduino UNO Bounding Box
 *
 * This class provides a Arduino UNO Bounding Box.
 */
class OOMLParts_EXP_DEC ArduinoUNO : public AbstractPart
{
public:
  /**
   * \brief Default constructor.
   */
  ArduinoUNO(bool fill_holes = true, double holes_height=5) :
		AbstractPart(), _fill_holes(fill_holes), _holes_height(holes_height)
  {
    rebuild();
  }
  /**
   * \brief Default destructor.
   */
  virtual ~ArduinoUNO() {}

  /**
	 * \brief returns a component only with the board
	 * \param height Height of the board
	 * \return board bounding box
	 *
	 * \note Create another component for the board only and then use it in this one.
	 */
  static Component getBoard(double height=2, double holes_height=5, bool fill_holes=true);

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
  bool _fill_holes;
  double _holes_height;
};

#endif // ARDUINOUNO_H_INCLUDED
