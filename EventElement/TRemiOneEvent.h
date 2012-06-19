//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		Describes Object to contain extracted Raw data
//----------------------------------------------------------------
#ifndef TREMIEXTRACTEVENT_H
#define TREMIEXTRACTEVENT_H

#include "../Core/TRemiEventElement.h"
#include "../Core/TRemiIncludeFunctions.h"

#include "TArrayS.h"
#include "TArrayF.h"

/**
 * \brief Object class for TDC/ADC raw data
 */
class TRemiOneEvent : public TRemiEventElement
{
	public:
		TRemiOneEvent();
		TRemiOneEvent(const char* name);
	
		~TRemiOneEvent();
		
		void Clear();
		
		
	private:
		
	ClassDef(TRemiOneEvent, 1);
};


#endif
