#ifndef SPXYZ_H
#define SPXYZ_H

#include "TMath.h"
#include "Te2ePoint.h"

/**
 * \brief Class to store components of the 3d momentum vector and their angles
 * 
 * All angles necessary for FDCS are calculated at initialisation of object
 * \todo implement Rotate-function
 */
class Te2ePxyz : public Te2ePoint<Double_t, 3>
{
	public :
		Te2ePxyz ();
		Te2ePxyz (Bool_t flag);
		Te2ePxyz (Double_t xvalue, Double_t yvalue, Double_t zvalue, Bool_t flag=kTRUE);
		
		Te2ePxyz& operator= (const Te2ePoint<Double_t, 3> &xyz2);
				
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
		
		Double_t Phi () const;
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
		Double_t mThetaSym; ///< Polar angle where the system should be symmetric with respect to the z-Axis
		Double_t mTheta2Pi; ///< Polar angle over the full surface
		Double_t mRho; ///< radius in the xy-plane
		Double_t mEnergy; ///< "Energy" of the particle. Actually it is \f$E\cdot m = p^2/2\f$
};

#endif
