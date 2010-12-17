//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		This describes the tof related parameters 
//----------------------------------------------------------------
#ifndef TREMI_TOFRELPARAMETER_H
#define TREMI_TOFRELPARAMETER_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for tof related stuff
 */

class TRemiTofRelatedParameter : public TGo4Parameter 
{

	public:
		
		TRemiTofRelatedParameter();  
		TRemiTofRelatedParameter(const char* name); 
		virtual ~TRemiTofRelatedParameter();
		
		Double_t tof_center[3]; ///< [ns] Defines center of tof for zoom histogram 
		
	private:
		void Init();

	ClassDef(TRemiTofRelatedParameter,1);
};

#endif //TREMI_TOFRELPARAMETER_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


