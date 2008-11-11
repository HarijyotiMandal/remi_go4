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
	Double_t tempy = mData[1];
	mData[1] = tempy * TMath::Cos(angle) - mData[2] * TMath::Sin(angle); // y'= y*cos(a) - z*sin(a)
	mData[2] = tempy * TMath::Sin(angle) + mData[2] * TMath::Cos(angle); // z'= y*sin(a) + z*cos(a)
	Calculate();
}

/**
 * \brief Rotate around y axis
 */
void Te2ePxyz::RotateY(Double_t angle)
{
	angle *= TMath::DegToRad();
	Double_t tempz = mData[2];
	mData[2] = tempz * TMath::Cos(angle) - mData[0] * TMath::Sin(angle); // z'= z*cos(a) - x*sin(a)
	mData[0] = tempz * TMath::Sin(angle) + mData[0] * TMath::Cos(angle); // x'= z*sin(a) + x*cos(a)
	Calculate();
}

/**
 * \brief Rotate around z axis
 */
void Te2ePxyz::RotateZ(Double_t angle)
{
	angle *= TMath::DegToRad();
	Double_t tempx = mData[0];
	mData[0] = tempx * TMath::Cos(angle) - mData[1] * TMath::Sin(angle); // x'= x*cos(a) - y*sin(a)
	mData[1] = tempx * TMath::Sin(angle) + mData[1] * TMath::Cos(angle); // y'= x*sin(a) + y*cos(a)
	Calculate();
}

/**
 * \brief Returns azimuthal angle
 */
Double_t Te2ePxyz::Phi () const
{ 
	return mPhi; 
} 

/**
 * \brief Returns azimuthal angle for a system symmetric to the xz and yz plane
 * 
 * Angle ranges from 0 to 90 deg
 */
Double_t Te2ePxyz::PhiSym() const
{
	return  (mPhi < 90) ? mPhi : 180 - mPhi;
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
 * 
 * Angle ranges from 0 to 360 deg
 */
Double_t Te2ePxyz::Theta2Pi () const
{ 
	return (mData[0] > 0) ? mTheta : 360-mTheta; // theta becomes > 180 for negative x
} 

/**
 * \brief Returns polar angle when assuming system to be symmetric with respect to the xy-plane
 * 
 * Angle ranges from 0 to 90 deg
 */
Double_t Te2ePxyz::ThetaSym () const
{ 
	return (mTheta < 90) ? mTheta : 180 - mTheta; 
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
			mData[i] = 1e-7; 
	// calculate Rho
	mRho = TMath::Sqrt (mData[0]*mData[0] + mData[1]*mData[1]); // Rho = sqrt(x^2 + y^2)
	// calculate Phi and PhySym
	mPhi = TMath::RadToDeg() * TMath::ACos (mData[0]/mRho); // Phi = acos (x/Rho), now reaches from 0 to 180
	if (mData[1] < 0) // y < 0, accounts for Phi values between 180 and 360
		mPhi = 360 - mPhi;
	// calculate Theta and ThetaSym
	mTheta = TMath::RadToDeg() * TMath::ATan (mRho/mData[2]); // Theta = atan (Rho/z), now reaches from -90 to 90
	if (mData[2] < 0) // if z < 0, accounts for Theta values between 90 and 180
		mTheta += 180;
	// calculate Energy (in eV)
	mEnergy = Length2() * 13.6; 
}



