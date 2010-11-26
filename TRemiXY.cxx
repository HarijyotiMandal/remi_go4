//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		Class for two-dimensional position vectors
//----------------------------------------------------------------

#include "TRemiXY.h"
#include "TRemiPoint.h"

/**
 * \brief Default constructor
 */
TRemiXY::TRemiXY ()
	: TRemiPoint<Double_t, 2> ()
{
} 

/**
 * \brief Creates new 2d object with flag
 */
TRemiXY::TRemiXY (Bool_t flag)
	: TRemiPoint<Double_t, 2> (flag)
{
}

/**
 * \brief Create new 2D object with coordinates xvalue and yvalue 
 */
TRemiXY::TRemiXY (Double_t xvalue, Double_t yvalue, Bool_t flag) 
	: TRemiPoint<Double_t, 2> (flag, xvalue, yvalue)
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
TRemiXY& TRemiXY::operator= (const TRemiPoint<Double_t, 2> &point2)
{
	mData[0] = point2[0];
	mData[1] = point2[1];
	mEnabled = point2.Enabled();
	return *(dynamic_cast<TRemiXY*> (this));
}

/**
 * \brief Returns X position 
 */
Double_t TRemiXY::X () const
{ 
	return mData[0]; 
} 

/**
 * \brief Returns Y position 
 */
Double_t TRemiXY::Y () const
{ 
	return mData[1]; 
} 

/**
 * \brief Rotate in XY plane
 * \param angle in degrees!
 */
void TRemiXY::Rotate(Double_t angle)
{
	angle *= TMath::DegToRad();
	Double_t tempx = mData[0];
	mData[0] = tempx * TMath::Cos(angle) - mData[1] * TMath::Sin(angle); // x'= x*cos(a) - y*sin(a)
	mData[1] = tempx * TMath::Sin(angle) + mData[1] * TMath::Cos(angle); // y'= x*sin(a) + y*cos(a)
}

/**
 * \brief Sets X position
 */
void TRemiXY::SetX (Double_t xvalue) 
{ 
	mData[0] = xvalue; 
} 

/**
 * \brief Sets Y position
 */
void TRemiXY::SetY (Double_t yvalue)
{ 
	mData[1] = yvalue; 
}  

/**
 * \brief Sets both X and y position
 */
void TRemiXY::SetXY (Double_t xvalue, Double_t yvalue)
{
	mData[0] = xvalue;
	mData[1] = yvalue;
}

/**
 * \brief Returns azimuthal angle
 * \return Phi in degrees
 */
Double_t TRemiXY::Phi () const
{ 
	Double_t phi = TMath::RadToDeg() * TMath::ACos (mData[0]/Length()); // Phi = acos (x/Rho), now reaches from 0 to 180
	if (mData[1] < 0) // y < 0, accounts for Phi values between 180 and 360
		phi = 360 - phi;
	return phi; 
} 

/**
 * \brief Returns radius
 */
Double_t TRemiXY::R () const
{ 
	return Length(); 
} 

ClassImp(TRemiXY);
