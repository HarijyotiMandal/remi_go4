//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Three-component momentum vector class
//----------------------------------------------------------------
#include "TRemiPxyz.h"
#include "TRemiPoint.h"
#include "TMath.h"

/**
 * \brief Default constructor
 */
TRemiPxyz::TRemiPxyz ()
	: TRemiPoint<Float_t, 3> ()
{
	Calculate();
} 

/**
 * \brief Creates new 3d object with flag
 */
TRemiPxyz::TRemiPxyz (Bool_t flag)
	: TRemiPoint<Float_t, 3> (flag)
{
	Calculate();
}

/**
 * \brief Create new 3D object with coordinates xvalue, yvalue and zvalue
 */
TRemiPxyz::TRemiPxyz (Float_t xvalue, Float_t yvalue, Float_t zvalue, Bool_t flag) 
	: TRemiPoint<Float_t, 3> (flag, xvalue, yvalue, zvalue)
{
	Calculate();
} 

/**
* \brief Copy constructor
*/
TRemiPxyz::TRemiPxyz(const TRemiPxyz& point2): TRemiPoint< Float_t, 3 >(point2)
{
}

/**
* \brief Copy constructor for upwards compability
*/
TRemiPxyz::TRemiPxyz(const TRemiPoint<Float_t, 3 >& point2): TRemiPoint< Float_t, 3 >(point2)
{
}

/**
 * \brief Destructor
 */
TRemiPxyz::~TRemiPxyz()
{
}


/**
 * \brief Assigment operator for upcast compability
 */
TRemiPxyz& TRemiPxyz::operator= (const TRemiPoint<Float_t, 3> &point2)
{
	mData[0] = point2[0];
	mData[1] = point2[1];
	mData[2] = point2[2];
	mEnabled = point2.Enabled();
	Calculate();
	return *(dynamic_cast<TRemiPxyz*> (this));
}

/**
 * \brief Vector product of two point vectors
 * 
 * The internal "enabled" flag of the resultant vector is given by an AND conjunction of the two vector's flags.
 */
TRemiPxyz TRemiPxyz::operator % (const TRemiPxyz &point2) const
{
	TRemiPxyz newpt;
	newpt.mData[0] = mData[1] * point2.mData[2] - mData[2] * point2.mData[1];
	newpt.mData[1] = mData[2] * point2.mData[0] - mData[0] * point2.mData[2];
	newpt.mData[2] = mData[0] * point2.mData[1] - mData[1] * point2.mData[0];
	newpt.mEnabled = (mEnabled && point2.mEnabled);
	newpt.Calculate();
	return newpt;
}

/**
 * \brief Returns X position 
 */
Float_t TRemiPxyz::X () const
{ 
	return mData[0]; 
} 

/**
 * \brief Returns Y position 
 */
Float_t TRemiPxyz::Y () const
{ 
	return mData[1]; 
} 

/**
 * \brief Returns Z position 
 */
Float_t TRemiPxyz::Z () const
{ 
	return mData[2]; 
} 

/**
 * \brief Sets X position
 */
void TRemiPxyz::SetX (Float_t xvalue) 
{ 
	mData[0] = xvalue; 
	Calculate();
} 

/**
 * \brief Sets Y position
 */
void TRemiPxyz::SetY (Float_t yvalue)
{ 
	mData[1] = yvalue; 
	Calculate();
}  

/**
 * \brief Sets Z position
 */
void TRemiPxyz::SetZ (Float_t zvalue)
{ 
	mData[2] = zvalue; 
	Calculate();
}  

/**
 * \brief Simultaneously sets X, Y and Z values
 */
void TRemiPxyz::SetXYZ (Float_t xvalue, Float_t yvalue, Float_t zvalue)
{
	mData[0] = xvalue;
	mData[1] = yvalue;
	mData[2] = zvalue;
	Calculate();
}

/**
 * \brief Sets the vector values from cylindric coordinate input
 * \param rhovalue radial component in xy plane
 * \param phivalue azimuthal angle in degrees!
 * \param zvalue Z component
 */
void TRemiPxyz::SetRhoPhiZ (Float_t rhovalue, Float_t phivalue, Float_t zvalue)
{
	phivalue *= TMath::DegToRad();
	mData[0] = TMath::Cos(phivalue) * rhovalue;
	mData[1] = TMath::Sin(phivalue) * rhovalue;
	mData[2] = zvalue;
	Calculate();
}

/**
 * \brief Sets the vector values from spherical coordinate input
 * \param phivalue Azimuthal angle of the vector
 * \param thetavalue Polar angle of the vector
 * \param rvalue Radius (Length) of the vector
 */
void TRemiPxyz::SetPhiThetaR (Float_t phivalue, Float_t thetavalue, Float_t rvalue)
{
	phivalue *= TMath::DegToRad();
	thetavalue *= TMath::DegToRad();
	mData[0] = TMath::Sin(thetavalue) * TMath::Cos(phivalue) * rvalue;
	mData[1] = TMath::Sin(thetavalue) * TMath::Sin(phivalue) * rvalue;
	mData[2] = TMath::Cos(thetavalue) * rvalue;
	Calculate();
}

/**
 * \brief Rotate around x axis
 * \param angle in degrees!
 */
void TRemiPxyz::RotateX(Float_t angle)
{
	angle *= TMath::DegToRad();
	Float_t tempy = mData[1];
	mData[1] = tempy * TMath::Cos(angle) - mData[2] * TMath::Sin(angle); // y'= y*cos(a) - z*sin(a)
	mData[2] = tempy * TMath::Sin(angle) + mData[2] * TMath::Cos(angle); // z'= y*sin(a) + z*cos(a)
	Calculate();
}

/**
 * \brief Rotate around y axis
 * \param angle in degrees!
 */
void TRemiPxyz::RotateY(Float_t angle)
{
	angle *= TMath::DegToRad();
	Float_t tempz = mData[2];
	mData[2] = tempz * TMath::Cos(angle) - mData[0] * TMath::Sin(angle); // z'= z*cos(a) - x*sin(a)
	mData[0] = tempz * TMath::Sin(angle) + mData[0] * TMath::Cos(angle); // x'= z*sin(a) + x*cos(a)
	Calculate();
}

/**
 * \brief Rotate around z axis
 * \param angle in degrees!
 */
void TRemiPxyz::RotateZ(Float_t angle)
{
	angle *= TMath::DegToRad();
	Float_t tempx = mData[0];
	mData[0] = tempx * TMath::Cos(angle) - mData[1] * TMath::Sin(angle); // x'= x*cos(a) - y*sin(a)
	mData[1] = tempx * TMath::Sin(angle) + mData[1] * TMath::Cos(angle); // y'= x*sin(a) + y*cos(a)
	Calculate();
}

/**
 * \brief Rotates around arbitrary axis
 * \param axis 3-dimensional TRemiPoint vector that points in the direction of the rotation axis. This can be a TRemiPxyz momentum object
 * \param angle in degrees!
 */
void TRemiPxyz::Rotate(TRemiPoint<Float_t, 3> axis, Float_t angle)
{
	angle *= TMath::DegToRad();
	axis.Normalize();
	Float_t tempx = mData[0];
	Float_t tempy = mData[1];
	Float_t tempz = mData[2];
	
	Float_t cosa = TMath::Cos(angle);
	Float_t sina = TMath::Sin(angle);
	
	mData[0] = tempx * ( cosa + axis[0]*axis[0]*(1.-cosa) ) + tempy * ( axis[0]*axis[1]*(1.-cosa) - axis[2]*sina ) + tempz * ( axis[0]*axis[2]*(1.-cosa) + axis[1]*sina);
	mData[1] = tempx * ( axis[1]*axis[0]*(1.-cosa) + axis[2]*sina ) + tempy * ( cosa + axis[1]*axis[1]*(1.-cosa) ) + tempz * ( axis[1]*axis[2]*(1.-cosa) - axis[0]*sina);
	mData[2] = tempx * ( axis[2]*axis[0]*(1.-cosa) - axis[1]*sina ) + tempy * ( axis[2]*axis[1]*(1.-cosa) + axis[0]*sina ) + tempz * ( cosa + axis[2]*axis[2]*(1.-cosa) );
	Calculate();
}

/**
 * \brief Returns angle with another object
 */
Float_t TRemiPxyz::Angle(const TRemiPoint<Float_t, 3> &point2) const
{
	if ( (Length2()!=0) && (point2.Length2()!=0) )
	{
		Float_t scalar = (point2 ^ *this) / (Length() * point2.Length());
		return (TMath::RadToDeg() * TMath::ACos(scalar));
	}
	else
		return 0;
}

/**
 * \brief Returns azimuthal angle
 * \return Phi in degrees ranging from 0 to 360
 */
Float_t TRemiPxyz::Phi () const
{ 
	return mPhi; 
} 

/**
 * \brief Returns azimuthal angle for a system symmetric to the xz and yz plane
 * \return Angle ranges from 0 to 90 deg
 */
Float_t TRemiPxyz::PhiSym() const
{
	Float_t phi_sym = (mPhi<180) ? mPhi : mPhi-180;
	return  (phi_sym < 90) ? phi_sym : (180 - phi_sym);
}

/**
 * \brief Returns polar angle
 * \return Theta in degrees ranging from 0 to 180
 */
Float_t TRemiPxyz::Theta () const
{ 
	return mTheta; 
} 

/**
 * \brief Returns polar angle over the hole surface
 * \return Angle ranges from 0 to 360 deg
 */
Float_t TRemiPxyz::Theta2Pi () const
{ 
	return (mData[0] > 0) ? mTheta : 360-mTheta; // theta becomes > 180 for negative x
} 

/**
 * \brief Returns polar angle when assuming system to be symmetric with respect to the xy-plane
 * \return Angle ranges from 0 to 90 deg
 */
Float_t TRemiPxyz::ThetaSym () const
{ 
	return (mTheta < 90) ? mTheta : 180 - mTheta; 
} 


/**
 * \brief Returns xy-planar radius
 */
Float_t TRemiPxyz::Rho () const
{ 
	return mRho; 
} 

/**
 * \brief Returns energy of the particle in eV
 * \param mass (optional) Mass of the particle in a.u. To be used to get the energy for any particle with mass unequal 1
 */
Float_t TRemiPxyz::Energy(Float_t mass) const
{
/*	return (mEnergy/mass);*/
	return (Length2() * 13.606 / mass);
}

/**
 * \brief Returns the modulus of the angle (in degrees) to the xz-plane (scattering plane)
 */
Float_t TRemiPxyz::OutOfScatPlane() const
{
	Float_t help = TMath::Sqrt(mData[0]*mData[0] + mData[2]*mData[2]); // sqrt (x^2 + z^2)
	help = TMath::ATan ( mData[1]/help) * TMath::RadToDeg(); // atan (y/help)
	return TMath::Abs (help);
}

/**
 * \brief Calculate all angles and the xy-planar radius rho
 */
void TRemiPxyz::Calculate()
{
	// if any of the three co-ordinates is zero, set it close to zero to prevent division by zero
	for (Int_t i=0; i<3; i++)
		if (mData[i] == 0 )
			mData[i] = 1e-7; 
	// calculate Rho
	mRho = TMath::Sqrt (mData[0]*mData[0] + mData[1]*mData[1]); // Rho = sqrt(x^2 + y^2)
	// calculate Phi
	mPhi = TMath::RadToDeg() * TMath::ACos (mData[0]/mRho); // Phi = acos (x/Rho), now reaches from 0 to 180
	if (mData[1] < 0) // y < 0, accounts for Phi values between 180 and 360
		mPhi = 360 - mPhi;
	// calculate Theta
	mTheta = TMath::RadToDeg() * TMath::ATan (mRho/mData[2]); // Theta = atan (Rho/z), now reaches from -90 to 90
	if (mData[2] < 0) // if z < 0, accounts for Theta values between 90 and 180
		mTheta += 180;
	// calculate Energy (in eV)
// 	mEnergy = Length2() * 13.606; 
}

ClassImp(TRemiPxyz);


