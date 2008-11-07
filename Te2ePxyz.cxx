#include "Te2ePxyz.h"
#include "Te2ePoint.h"
#include "TMath.h"

/**
 * \brief Default constructor
 */
Te2ePxyz::Te2ePxyz ()
	: Te2ePoint<Double_t, 3> ()
{
	Calculate();
} 

/**
 * \brief Creates new 3d object with flag
 */
Te2ePxyz::Te2ePxyz (Bool_t flag)
	: Te2ePoint<Double_t, 3> (flag)
{
	Calculate();
}

/**
 * \brief Create new 3D object with coordinates xvalue and yvalue 
 */
Te2ePxyz::Te2ePxyz (Double_t xvalue, Double_t yvalue, Double_t zvalue, Bool_t flag) 
	: Te2ePoint<Double_t, 3> (flag, xvalue, yvalue, zvalue)
{
	Calculate();
} 

/**
 * \brief Assigment operator for downwards compability
 */
Te2ePxyz& Te2ePxyz::operator= (const Te2ePoint<Double_t, 3> &point2)
{
	mData[0] = point2[0];
	mData[1] = point2[1];
	mData[2] = point2[2];
	mEnabled = point2.Enabled();
	Calculate();
	return *(dynamic_cast<Te2ePxyz*> (this));
}

/**
 * \brief Returns X position 
 */
Double_t Te2ePxyz::X () const
{ 
	return mData[0]; 
} 

/**
 * \brief Returns Y position 
 */
Double_t Te2ePxyz::Y () const
{ 
	return mData[1]; 
} 

/**
 * \brief Returns Z position 
 */
Double_t Te2ePxyz::Z () const
{ 
	return mData[2]; 
} 

/**
 * \brief Sets X position
 */
void Te2ePxyz::SetX (Double_t xvalue) 
{ 
	mData[0] = xvalue; 
	Calculate();
} 

/**
 * \brief Sets Y position
 */
void Te2ePxyz::SetY (Double_t yvalue)
{ 
	mData[1] = yvalue; 
	Calculate();
}  

/**
 * \brief Sets Z position
 */
void Te2ePxyz::SetZ (Double_t zvalue)
{ 
	mData[2] = zvalue; 
	Calculate();
}  

/**
 * \brief Simultaneously sets X, Y and Z values
 */
void Te2ePxyz::SetXYZ (Double_t xvalue, Double_t yvalue, Double_t zvalue)
{
	mData[0] = xvalue;
	mData[1] = yvalue;
	mData[2] = zvalue;
	Calculate();
}

/**
 * \brief Rotate around x axis
 */
void Te2ePxyz::RotateX(Double_t angle)
{
	angle *= TMath::DegToRad();
	
}

/**
 * \brief Returns azimuthal angle
 */
Double_t Te2ePxyz::Phi () const
{ 
	return mPhi; 
} 

/**
 * \brief Returns polar angle
 */
Double_t Te2ePxyz::Theta () const
{ 
	return mTheta; 
} 

/**
 * \brief Returns polar angle over the hole surface
 */
Double_t Te2ePxyz::Theta2Pi () const
{ 
	return mTheta2Pi; 
} 

/**
 * \brief Returns polar angle when assuming system to be symmetric with respect to the xy-plane
 */
Double_t Te2ePxyz::ThetaSym () const
{ 
	return mThetaSym; 
} 


/**
 * \brief Returns xy-planar radius
 */
Double_t Te2ePxyz::Rho () const
{ 
	return mRho; 
} 

/**
 * \brief Returns energy of the particle in eV
 * \param mass (optional) Mass of the particle in a.u. To be used to get the energy for any particle other than electron/positron
 */
Double_t Te2ePxyz::Energy(Double_t mass) const
{
	return (mEnergy/mass);
}

/**
 * \brief Returns the modulus of the angle (in degrees) to the xz-plane (scattering plane)
 */
Double_t Te2ePxyz::OutOfScatPlane() const
{
	Double_t help = TMath::Sqrt(mData[0]*mData[0] + mData[2]*mData[2]); // sqrt (x^2 + z^2)
	help = TMath::ATan ( mData[1]/help) * TMath::RadToDeg(); // atan (y/help)
	return TMath::Abs (help);
}

/**
 * \brief Calculate all angles and the xy-planar radius rho
 */
void Te2ePxyz::Calculate()
{
	// if any of the three co-ordinates is zero, set it close to zero to prevent division by zero
	for (Int_t i=0; i<3; i++)
		if (mData[i] == 0 )
			mData[i] = 0.00001; 
	// calculate Rho
	mRho = TMath::Sqrt (mData[0]*mData[0] + mData[1]*mData[1]); // Rho = sqrt(x^2 + y^2)
	// calculate Phi
	mPhi = TMath::RadToDeg() * TMath::ACos (mData[0]/mRho); // Phi = acos (x/Rho), now reaches from 0 to 180
	if (mData[1] < 0) // y < 0, accounts for Phi values between 180 and 360
		mPhi = 360 - mPhi;
	// calculate Theta and ThetaSym
	mTheta = TMath::RadToDeg() * TMath::ATan (mRho/mData[2]); // Theta = atan (Rho/z), now reaches from -90 to 90
	mThetaSym = TMath::Abs(mTheta); // ThetaSym reaches from 0 to 90
	if (mData[2] < 0) // if z < 0, accounts for Theta values between 90 and 180
		mTheta += 180;
	// calculate Theta2Pi
	if (mPhi >= 180)
		mTheta2Pi = 360 - mTheta;
	else
		mTheta2Pi = mTheta;
	// calculate Energy (in eV)
	mEnergy = Length2() * 13.6; 
}



