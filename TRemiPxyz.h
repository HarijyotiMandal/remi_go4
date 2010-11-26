//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Three-component momentum vector class
//----------------------------------------------------------------
#ifndef SPXYZ_H
#define SPXYZ_H

#include "TMath.h"
#include "TRemiPoint.h"

/**
 * \brief Class to store components of the 3d momentum std::vector and their angles
 * 
 * All angles necessary for FDCS are calculated at initialisation of object and re-calculated with each operation that alters them
 */
class TRemiPxyz : public TRemiPoint<Double_t, 3>
{
	public :
		TRemiPxyz ();
		TRemiPxyz (Bool_t flag);
		TRemiPxyz (Double_t xvalue, Double_t yvalue, Double_t zvalue, Bool_t flag=kTRUE);
		
		virtual ~TRemiPxyz();
		
		TRemiPxyz& operator= (const TRemiPoint<Double_t, 3> &xyz2);
		TRemiPxyz operator % (const TRemiPxyz &point2) const;
				
		Double_t X () const;
		Double_t Y () const; 
		Double_t Z () const; 
		
		void SetX (Double_t xvalue);
		void SetY (Double_t yvalue);
		void SetZ (Double_t yvalue);
		
		void SetXYZ (Double_t xvalue, Double_t yvalue, Double_t zvalue);
		void SetRhoPhiZ (Double_t rhovalue, Double_t phivalue, Double_t zvalue);
		void SetPhiThetaR (Double_t phivalue, Double_t thetavalue, Double_t rvalue);
		
		void RotateX (Double_t angle);
		void RotateY (Double_t angle);
		void RotateZ (Double_t angle);
		
		void Rotate (TRemiPoint<Double_t, 3> axis, Double_t angle);
		
		Double_t Angle (const TRemiPoint<Double_t, 3> &point2) const;
		
		Double_t Phi () const;
		Double_t PhiSym () const;
		Double_t Theta () const;
		Double_t Theta2Pi () const;
		Double_t ThetaSym () const;
		Double_t Rho () const;
		Double_t Energy (Double_t mass = 1) const;
		Double_t OutOfScatPlane () const;
		
	private :
		void Calculate ();
		
		Double_t mPhi; ///< Azimuthal angle phi
		Double_t mTheta; ///< Polar angle theta
		Double_t mRho; ///< radius in the xy-plane
//		Double_t mEnergy; ///< "Energy" of the particle. Actually it is \f$E\cdot m = p^2/2\f$

	ClassDef(TRemiPxyz, 1);
};

#endif
