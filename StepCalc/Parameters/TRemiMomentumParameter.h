//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Parameter class for the momentum calculation
//----------------------------------------------------------------

#ifndef SPARMOM_H
#define SPARMOM_H

#include "TGo4Parameter.h"

/**
 * \brief Parameter class for momentum calculation and calibration
 */
class TRemiMomentumParameter : public TGo4Parameter 
{

	public:
		TRemiMomentumParameter() : TGo4Parameter("RemiMomentumParameter")	{ Init(); }
		TRemiMomentumParameter(const char* name) : TGo4Parameter(name)	{ Init(); }
		virtual ~TRemiMomentumParameter()	{}
		
		Float_t scaleX;	///< scaling factor for X-position
		Float_t scaleY;	///< scaling factor for Y-position
		Float_t scaleT;	///< scaling factor for time-of-flight
		Float_t shiftX;	///< [mm] shift in position space in x-direction
		Float_t shiftY;	///< [mm] shift in position space in y-direction
		Float_t shiftT;	///< [ns] allows for fine tuning of the time offset
		Float_t scalePx; ///< scaling factor for x momentum
		Float_t scalePy; ///< scaling factor for y momentum
		Float_t scalePz; ///< scaling factor for z momentum
		Float_t shiftV_x; ///< [a.u.] shift in velocity space in x-direction
		Float_t shiftV_y; ///< [a.u.] shift in velocity space in y-direction
		Float_t scaleEn; ///< scaling factor for the particle energy
		Float_t MagneticField;	///< [Gs] applied magnetic field. Use correct sign! 
		Float_t u; ///< [V] acceleration voltage. Use correct sign! 
		Float_t accel; ///< [m] acceleration length
		Float_t drift; ///< [m] drift length
		Int_t ACCEL_DIRECTION; ///< direction of acceleration: positive for +z, negative for -z
		Int_t MASS; ///< [a.u.] mass of particle
		Int_t CHARGE; ///< [e] charge of particle. Use correct sign! 
		Float_t MinRadius; ///< [mm] minimum radius to be processed
		Float_t NewtonPo; ///< [a.u.] Momentum value to initialise Newton method
		Float_t NewtonEpsilon; ///< accuracy factor, Newton will stop when target function smaller than t*epsilon
		Int_t NewtonMaxI; ///< maximum number of Newton iterations
		
	private:
		/** \brief Setting default values */
		void Init()
		{
			scalePx=1.;
			scalePy=1.;
			scalePz=1.;
			scaleX=1.;
			scaleY=1.;
			scaleT = 1.;
			shiftT = 0.;
			shiftX = 0.;
			shiftY = 0.;
			shiftV_x = 0.;
			shiftV_y = 0.;
			scaleEn = 1.;
			MinRadius = 0.;
			MagneticField = 0.;
			NewtonPo = 2.0;
			NewtonEpsilon = 0.0001;
			NewtonMaxI= 20;
			ACCEL_DIRECTION = 1;
			u=20;
			accel=.11;
			drift=.22;
			MASS=1;
			CHARGE=-1;
		}
		
	ClassDef(TRemiMomentumParameter,1);
};

#endif //SPARPI_H






//----------------------------END OF GO4 SOURCE FILE ---------------------


