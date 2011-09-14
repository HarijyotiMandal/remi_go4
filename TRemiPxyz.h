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
class TRemiPxyz : public TRemiPoint<Float_t, 3>
{
	public :
		TRemiPxyz ();
		TRemiPxyz (Bool_t flag);
		TRemiPxyz (Float_t xvalue, Float_t yvalue, Float_t zvalue, Bool_t flag=kTRUE);
		TRemiPxyz (const TRemiPxyz &point2);
		TRemiPxyz (const TRemiPoint<Float_t, 3> & point2);
		
		virtual ~TRemiPxyz();
		
		TRemiPxyz& operator= (const TRemiPoint<Float_t, 3> &xyz2);
		TRemiPxyz operator % (const TRemiPxyz &point2) const;
				
		Float_t X () const;
		Float_t Y () const; 
		Float_t Z () const; 
		
		void SetX (Float_t xvalue);
		void SetY (Float_t yvalue);
		void SetZ (Float_t yvalue);
		
		void SetXYZ (Float_t xvalue, Float_t yvalue, Float_t zvalue);
		void SetRhoPhiZ (Float_t rhovalue, Float_t phivalue, Float_t zvalue);
		void SetPhiThetaR (Float_t phivalue, Float_t thetavalue, Float_t rvalue);
		
		void RotateX (Float_t angle);
		void RotateY (Float_t angle);
		void RotateZ (Float_t angle);
		
		void Rotate (TRemiPoint<Float_t, 3> axis, Float_t angle);
		
		Float_t Angle (const TRemiPoint<Float_t, 3> &point2) const;
		
		Float_t Phi () const;
		Float_t PhiSym () const;
		Float_t Theta () const;
		Float_t Theta2Pi () const;
		Float_t ThetaSym () const;
		Float_t Rho () const;
		Float_t Energy (Float_t mass = 1) const;
		Float_t OutOfScatPlane () const;
		
	private :
		void Calculate ();
		
		Float_t mPhi; ///< Azimuthal angle phi
		Float_t mTheta; ///< Polar angle theta
		Float_t mRho; ///< radius in the xy-plane
//		Float_t mEnergy; ///< "Energy" of the particle. Actually it is \f$E\cdot m = p^2/2\f$

	ClassDef(TRemiPxyz, 1);
};

#endif
