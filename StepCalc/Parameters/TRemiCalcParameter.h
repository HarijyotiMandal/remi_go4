//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		This class describes a global parameter class for the Calc step
//----------------------------------------------------------------
#ifndef TREMIANLPARAMETER_H
#define TREMIANLPARAMETER_H

#include "TGo4Parameter.h"

/**
 * \brief Global parameter class for the Calc step
*/
class TRemiCalcParameter : public TGo4Parameter
{
	public:
		TRemiCalcParameter() : TGo4Parameter("RemiCalcParameter")	{ Init(); }
		TRemiCalcParameter(const char* name) : TGo4Parameter(name)	{ Init(); }
		
		~TRemiCalcParameter()	{}
		
		bool momCalib; ///< enable (1)/ disable (0) calibration of Longitudinal Momenta
		bool sumCalib; ///< enable (1)/ disable (0) calibration of PzSum
		bool magnCalib;///< enable (1)/ disable (0) calibration of Magnetic Field
		bool posCalib; ///< enable (1)/ disable (0) calibration of Electron Position
		Int_t momBlockSize; ///< data block size in calibration of Longitudinal Momenta
		Int_t sumBlockSize; ///< data block size in calibration of Longitudinal Momenta
		Int_t magnBlockSize; ///< data block size in calibration of Longitudinal Momenta
		Int_t posBlockSize; ///< data block size in calibration of Longitudinal Momenta
		Double_t ionPosFactor; ///< factor for ion calibration		
		Double_t elePosFactor; ///< factor for electron calibration
		Double_t sumPosFactor; ///< factor for PzSum calibration
		Double_t nodePosFactor;///< factor magnetic field calibration
		Double_t rotXFactor; ///< rotate the X vs ToF histogram
		Double_t rotYFactor; ///< rotate the Y vs ToF histogram
		Double_t imomAccuracy; ///< accuracy parameter in ion calibration
		Double_t emomAccuracy; ///< accuracy parameter in electron calibration
		Double_t smomAccuracy; ///< accuracy parameter in momentum calibration

	
	private:
		/** \brief Setting default values */
		void Init()
		{
			momCalib = false;
			sumCalib = false;
			magnCalib = false;
			posCalib = false;
			momBlockSize = 100000;
			sumBlockSize = 50000;
			magnBlockSize = 75000;
			posBlockSize = 75000;
			sumPosFactor = 0.0005;
			elePosFactor = 0.005;
			ionPosFactor = 0.0005;
			nodePosFactor = 0.01;
			rotXFactor = 0.0008;
			rotYFactor = 0.0008;	
			imomAccuracy = 0.01;
			emomAccuracy = 0.001;
			smomAccuracy = 0.00025;
		}
	
	ClassDef(TRemiCalcParameter, 1);
};

#endif
