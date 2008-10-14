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
// 		template <class Type>
				Te2ePoint (Int_t dims)
		{
			dim=dims;
			data = vector<Type>(dim);
		}
		
	protected :
		Int_t dim; ///< No. Dimensions
		vector<Type> data; ///< stores the components of the point vector
};

#endif
