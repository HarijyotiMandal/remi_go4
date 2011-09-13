//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.5
//
//		Class for two-dimensional position vectors
//----------------------------------------------------------------

#include "TRemiXY.h"
#include "TRemiPoint.h"

/**
 * \brief Default constructor
 */
TRemiXY::TRemiXY ()
	: TRemiPoint<Float_t, 2> ()
{
} 

/**
 * \brief Creates new 2d object with flag
 */
TRemiXY::TRemiXY (Bool_t flag)
	: TRemiPoint<Float_t, 2> (flag)
{
}

/**
 * \brief Create new 2D object with coordinates xvalue and yvalue 
 */
TRemiXY::TRemiXY (Float_t xvalue, Float_t yvalue, Bool_t flag) 
	: TRemiPoint<Float_t, 2> (flag, xvalue, yvalue)
{
}

/**
 * \brief Destructor
 */
TRemiXY::~TRemiXY()
{
}


/**
 * \brief Assigment operator for downwards compability
 */
TRemiXY& TRemiXY::operator= (const TRemiPoint<Float_t, 2> &point2)
{
	mData[0] = point2[0];
	mData[1] = point2[1];
	mEnabled = point2.Enabled();
	return *(dynamic_cast<TRemiXY*> (this));
}

/**
 * \brief Returns X position 
 */
Float_t TRemiXY::X () const
{ 
	return mData[0]; 
} 

/**
 * \brief Returns Y position 
 */
Float_t TRemiXY::Y () const
{ 
	return mData[1]; 
} 

/**
 * \brief Rotate in XY plane
 * \param angle in degrees!
 */
void TRemiXY::Rotate(Float_t angle)
{
	angle *= TMath::DegToRad();
	Float_t tempx = mData[0];
	mData[0] = tempx * TMath::Cos(angle) - mData[1] * TMath::Sin(angle); // x'= x*cos(a) - y*sin(a)
	mData[1] = tempx * TMath::Sin(angle) + mData[1] * TMath::Cos(angle); // y'= x*sin(a) + y*cos(a)
}

/**
 * \brief Sets X position
 */
void TRemiXY::SetX (Float_t xvalue) 
{ 
	mData[0] = xvalue; 
} 

/**
 * \brief Sets Y position
 */
void TRemiXY::SetY (Float_t yvalue)
{ 
	mData[1] = yvalue; 
}  

/**
 * \brief Sets both X and y position
 */
void TRemiXY::SetXY (Float_t xvalue, Float_t yvalue)
{
	mData[0] = xvalue;
	mData[1] = yvalue;
}

/**
 * \brief Returns azimuthal angle
 * \return Phi in degrees
 */
Float_t TRemiXY::Phi () const
{ 
	Float_t len = Length();
	if (len)
	{
		Float_t phi = TMath::RadToDeg() * TMath::ACos (mData[0]/Length()); // Phi = acos (x/Rho), now reaches from 0 to 180
		if (mData[1] < 0) // y < 0, accounts for Phi values between 180 and 360
			phi = 360 - phi;
		return phi; 
	}
	else
		return 0;
} 

/**
 * \brief Returns radius
 */
Float_t TRemiXY::R () const
{ 
	return Length(); 
} 

ClassImp(TRemiXY);
