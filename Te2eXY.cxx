#include "Te2eXY.h"
#include "Te2ePoint.h"

/**
 * \brief Default constructor
 */
Te2eXY::Te2eXY ()
	: Te2ePoint<Double_t, 2> ()
{
} 

/**
 * \brief Creates new 2d object with flag
 */
Te2eXY::Te2eXY (Bool_t flag)
	: Te2ePoint<Double_t, 2> (flag)
{
}

/**
 * \brief Create new 2D object with coordinates xvalue and yvalue 
 */
Te2eXY::Te2eXY (Double_t xvalue, Double_t yvalue, Bool_t flag) 
	: Te2ePoint<Double_t, 2> (flag, xvalue, yvalue)
{
} 

/**
 * \brief Assigment operator for downwards compability
 */
Te2eXY& Te2eXY::operator= (const Te2ePoint<Double_t, 2> &point2)
{
	mData[0] = point2[0];
	mData[1] = point2[1];
	mEnabled = point2.Enabled();
	return *(dynamic_cast<Te2eXY*> (this));
}

/**
 * \brief Returns X position 
 */
Double_t Te2eXY::X () const
{ 
	return mData[0]; 
} 

/**
 * \brief Returns Y position 
 */
Double_t Te2eXY::Y () const
{ 
	return mData[1]; 
} 

/**
 * \brief Rotate in XY plane
 */
void Te2eXY::Rotate(Double_t angle)
{
	angle *= TMath::DegToRad();
	Double_t tempx = mData[0];
	mData[0] = tempx * TMath::Cos(angle) - mData[1] * TMath::Sin(angle); // x'= x*cos(a) - y*sin(a)
	mData[1] = tempx * TMath::Sin(angle) + mData[1] * TMath::Cos(angle); // y'= x*sin(a) + y*cos(a)
}

/**
 * \brief Sets X position
 */
void Te2eXY::SetX (Double_t xvalue) 
{ 
	mData[0] = xvalue; 
} 

/**
 * \brief Sets Y position
 */
void Te2eXY::SetY (Double_t yvalue)
{ 
	mData[1] = yvalue; 
}  

/**
 * \brief Returns azimuthal angle
 */
Double_t Te2eXY::Phi () const
{ 
	return atan (mData[1]/mData[0]); 
} 

/**
 * \brief Returns radius
 */
Double_t Te2eXY::R () const
{ 
	return Length(); 
} 
