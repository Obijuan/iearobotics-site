#ifndef FUTABAS3003_H_INCLUDED
#define FUTABAS3003_H_INCLUDED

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
 * \brief Futaba S3003 Bounding Box
 *
 * This class provides a Futaba S3003 Bounding Box.
 */
class OOMLParts_EXP_DEC FutabaS3003 : public AbstractPart
{
public:
  /**
   * \brief Default constructor.
   */
  FutabaS3003(bool fill = false) :
         AbstractPart(), _fill(fill)
  {
    rebuild();
  }
  /**
   * \brief Default destructor.
   */
  virtual ~FutabaS3003() {}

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
  bool _fill;
};

#endif // FUTABAS3003_H_INCLUDED
