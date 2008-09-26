#ifndef SXY_H
#define SXY_H

#include "TMath.h"

/**
 * \brief Simple class to create objects with X and Y properties
 */
class Te2eXY
{
	public :
		Te2eXY (xvalue, yvalue) { X=xvalue; Y=yvalue; } /**< \brief Create new 2D object with coordinates xvalue and yvalue */
		Double_t X; /**< \brief X position */
		Double_t Y; /**< \brief Y position */
		Double_t Phi () { return atan (Y/X); } /**< \brief returns azimuthal angle */
};

#endif
