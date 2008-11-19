#ifndef SPOINT_H
#define SPOINT_H

#include "TMath.h"

/** 
 * \brief Universal point vector class
 * 
 * In most parts re-implemented the Point vector class of Gaspard Petit
 * See http://www-etud.iro.umontreal.ca/~petitg/cpp/point.html
 * 
 * \todo Implement the scalar product between two vectors
 */

template <class Type, Int_t DIM>
class Te2ePoint
{
	public :
		Te2ePoint ();
		Te2ePoint (Bool_t flag);
		Te2ePoint (Bool_t flag, Type x1, Type x2 = 0, Type x3 = 0, Type x4 = 0, Type x5 = 0);
		
		const Type& operator [] (Int_t index) const;
		
		Te2ePoint& operator += (const Te2ePoint &point2);
		Te2ePoint& operator -= (const Te2ePoint &point2);
		Te2ePoint operator + (const Te2ePoint &point2) const;
		Te2ePoint operator - (const Te2ePoint &point2) const;
		
		Te2ePoint& operator *= (const Type &scalar);
		Te2ePoint& operator /= (const Type &scalar);
		Te2ePoint operator * (const Type &scalar) const;
		Te2ePoint operator / (const Type &scalar) const;
		
		Type Length2 () const;
		Type Length () const;
		
		Type Distance (const Te2ePoint &point2) const;
		
		void Disable();
		void Enable();
		void SetEnabled(Bool_t flag);
		Bool_t Enabled() const;
		
	protected :
		Bool_t mEnabled; ///< flag to allow enabling/disabling of object
		Type mData[DIM]; ///< stores the components of the point vector
};

#include "Te2ePoint.inline.h"
				 
#endif

