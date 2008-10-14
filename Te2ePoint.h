#ifndef SPOINT_H
#define SPOINT_H

#include "TMath.h"
#include <vector>

/** 
 * \brief Universal point vector class
 */

template <class Type>
class Te2ePoint
{
	public :
		Te2ePoint (Int_t dims, Bool_t flag=kTRUE);
		Te2ePoint (Int_t dims, Bool_t flag=kTRUE, Type x1 = 0, Type x2 = 0, Type x3 = 0, Type x4 = 0, Type x5 = 0);
		void Disable();
		void Enable();
		Bool_t Enabled();
		
	protected :
		Int_t mDim; ///< No. Dimensions
		vector<Type> mData; ///< stores the components of the point vector
		Bool_t mEnabled; ///< flag to allow enabling/disabling of object
};

#include "Te2ePoint.inline.h"
				 
#endif

