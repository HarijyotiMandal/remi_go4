//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This describes the parameters for a two-layer delayline detector
//----------------------------------------------------------------
#ifndef SPARDELAYSORT_H
#define SPARDELAYSORT_H

#include "TGo4Parameter.h"

/**
 * \brief Parameter class for sorting of a single Delay line layer
 */

class TRemiDelaylineSortParameter : public TGo4Parameter 
{

	public:
		
		TRemiDelaylineSortParameter() : TGo4Parameter("RemiDelaylineSortParameter")	{ Init(); }
		TRemiDelaylineSortParameter(const char* name) : TGo4Parameter(name)	{ Init(); }
		virtual ~TRemiDelaylineSortParameter() {}
		
		Int_t Time1Start;	///< [TDC] Maximum time the first delayline signal might be recorded before the MCP signal
		Int_t Time1End;	///< [TDC] Maximum time the first delayline signal might be recorded after the MCP signal
		Int_t Time2Start;	///< [TDC] Maximum time the second delayline signal might be recorded before the MCP signal
		Int_t Time2End;	///< [TDC] Maximum time the second delayline signal might be recorded after the MCP signal
		
	private:
		/** \brief Setting default values */
		void Init()
		{
			Time1Start = 0;
			Time1End = 1000;
			Time2Start = 0;
			Time2End = 1000;
		}

	ClassDef(TRemiDelaylineSortParameter,1);
};

#endif //SPARDELAYSORT_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


