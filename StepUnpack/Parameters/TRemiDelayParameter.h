//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.1
//
//		Parameter class for delay stage settings
//----------------------------------------------------------------

#ifndef GUARD_TREMI_DELAY_PARAMETER_H
#define GUARD_TREMI_DELAY_PARAMETER_H

#include "TGo4Parameter.h"


/**
 * \brief Parameter class for Delay stage settings
 */
class TRemiDelayParameter : public TGo4Parameter 
{
	
	public:
		TRemiDelayParameter() : TGo4Parameter ("TRemiDelayParameter")	 { Init(); }  
		TRemiDelayParameter(const char* name) : TGo4Parameter (name)	 { Init(); }
		virtual ~TRemiDelayParameter() {}
		
		Float_t Fullrange_raw;	///< full scan range in raw ADC bins
		Float_t	Offset_raw;	///< Zero point offset in raw ADC bins
		Float_t	Fullrange_fs;	///< [fs] full scan range
		Float_t	Offset_fs;	///< [fs] Zero point offset
		
	private:
		void Init()
		{
			Fullrange_raw = 1000;
			Offset_raw = 0;
			Fullrange_fs = 1000;
			Offset_fs = 0;
		}
	
	ClassDef(TRemiDelayParameter, 1);
};


#endif // GUARD_TREMI_DELAY_PARAMETER_H





//----------------------------END OF GO4 SOURCE FILE ---------------------


