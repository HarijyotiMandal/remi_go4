//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Parameter class for Wedge and Strip detectors
//----------------------------------------------------------------

#ifndef SPARWAS_H
#define SPARWAS_H

#include "TGo4Parameter.h"

#define __ARRAYSIZE__ 100
#define __MEVX__ 5
#define __MEVY__ 10

#include "Go4StatusBase/TGo4Parameter.h"

/**
 * \brief Parameter class for a wedge and strip detector
 */
class TRemiWaSParameter : public TGo4Parameter 
{
	
	public:
		TRemiWaSParameter();  
		TRemiWaSParameter(const char* name); 
		virtual ~TRemiWaSParameter();
		void Init();
		
		Float_t ADCscale[3]; ///< Scaling factors for the electrodes Wedge, Strip and Meander
		Float_t scalex; ///< Scales X coordinate
		Float_t scaley; ///< Scales Y coordinate
		Float_t phi; ///< Angle to rotate image
		Float_t xo; ///< X origin
		Float_t yo; ///< Y origin
		Float_t size_mm; ///< [mm] real detector size
		Float_t size_raw; ///< pixel size
		Bool_t useCR; ///< Wether to use cross-talk reconstruction
		Float_t mw; ///< cross-talk strength factor meander-wedge 
		Float_t ms; ///< cross-talk strength factor meander-strip
		Float_t ws; ///< cross-talk strength factor wedge-strip
	
	ClassDef(TRemiWaSParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


