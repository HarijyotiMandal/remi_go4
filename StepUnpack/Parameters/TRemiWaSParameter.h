//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Parameter class for Wedge and Strip detectors
//----------------------------------------------------------------

#ifndef SPARWAS_H
#define SPARWAS_H

#include "TGo4Parameter.h"

/**
 * \brief Parameter class for a wedge and strip detector
 */
class TRemiWaSParameter : public TGo4Parameter 
{
	
	public:
		TRemiWaSParameter() : TGo4Parameter("RemiWasParameter")	{ Init(); }
		TRemiWaSParameter(const char* name) : TGo4Parameter(name)	{ Init(); } 
		virtual ~TRemiWaSParameter() {}
		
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
	
	private:
		/** \brief Setting default values */
		void Init()
		{
			ADCscale[0]=1.3;
			ADCscale[1]=.9;
			ADCscale[2]=2.3;
			scalex=5000;
			scaley=5000;
			xo=53;
			yo=50;
			phi=-145;
			size_mm=40;
			size_raw=1000;
			useCR=0; 
			mw=0;
			ms=0;
			ws=0;
		}
		
	ClassDef(TRemiWaSParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


