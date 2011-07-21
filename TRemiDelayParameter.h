
#ifndef SPARDELAY_H
#define SPARDELAY_H

#include "TGo4Parameter.h"

/**
 * \brief Parameters for Delay
 */
class TRemiDelayParameter : public TGo4Parameter 
{
	
	public:
		TRemiDelayParameter() : TGo4Parameter("RemiDelayParameter")	{ Init(); }
		TRemiDelayParameter(const char* name) : TGo4Parameter(name)	{ Init(); }
		virtual ~TRemiDelayParameter() {}
		
		Double_t	Delay;	///< Delay between time filters
		
	private:
		void Init()
		{
			Delay = 0.;
		}
	
	ClassDef(TRemiDelayParameter,1);
};


#endif //SPAR_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


