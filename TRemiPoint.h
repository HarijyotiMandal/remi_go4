#ifndef SPOINT_H
#define SPOINT_H

#include "TMath.h"

/** 
 * \brief Universal point std::vector class
 * 
 * In most parts re-implemented the Point std::vector class of Gaspard Petit
 * See http://www-etud.iro.umontreal.ca/~petitg/cpp/point.html
 * 
 * \todo Implement the scalar product between two std::vectors
 */

template <class Type, Int_t DIM>
class TRemiPoint
{
	public :
		TRemiPoint ();
		TRemiPoint (Bool_t flag);
		TRemiPoint (Bool_t flag, Type x1, Type x2 = 0, Type x3 = 0, Type x4 = 0, Type x5 = 0);
		
		const Type& operator [] (Int_t index) const;
		
		TRemiPoint& operator += (const TRemiPoint &point2);
		TRemiPoint& operator -= (const TRemiPoint &point2);
		TRemiPoint operator + (const TRemiPoint &point2) const;
		TRemiPoint operator - (const TRemiPoint &point2) const;
		
		TRemiPoint& operator *= (const Type &scalar);
		TRemiPoint& operator /= (const Type &scalar);
		TRemiPoint operator * (const Type &scalar) const;
		TRemiPoint operator / (const Type &scalar) const;
		
		Type Length2 () const;
		Type Length () const;
		
		Type Distance (const TRemiPoint &point2) const;
		
		void Disable();
		void Enable();
		void SetEnabled(Bool_t flag);
		Bool_t Enabled() const;
		
	protected :
		Bool_t mEnabled; ///< flag to allow enabling/disabling of object
		Type mData[DIM]; ///< stores the components of the point std::vector
};

#include "TRemiPoint.inline.h"
				 
#endif

