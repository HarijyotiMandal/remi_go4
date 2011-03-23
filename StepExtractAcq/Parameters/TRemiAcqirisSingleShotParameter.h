//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This describes the parameter object for the extraction of a single shot event
//----------------------------------------------------------------
#ifndef SPARACQIRISSINGLESHOT_H
#define SPARACQIRISSINGLESHOT_H

#include "TGo4Parameter.h"

#include "Rtypes.h"

/**
 * \brief Parameter class for a CFD channel
 */
class TRemiAcqirisSingleShotParameter : public TGo4Parameter 
{
	
	public:
		TRemiAcqirisSingleShotParameter();  
		TRemiAcqirisSingleShotParameter(const char* name); 
		virtual ~TRemiAcqirisSingleShotParameter();
		
		Int_t	NumMinibunches;	///< Number of minibunches in the puls train
		Float_t	MinibunchDistance;	///< [ns] Time between two mininbunches
		Float_t	Offset;	///< [ns] Offset of the first minibunch with respect to the start of acqisition window
		Float_t	Overlap;	///< [ns] Range to include from the following minibunch window
		
	private:
		void Init();
	
	ClassDef(TRemiAcqirisSingleShotParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


