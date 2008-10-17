#include "Te2eXYZ.h"
#include "Te2ePoint.h"
#include "TMath.h"

/**
 * \brief Default constructor
 */
Te2eXYZ::Te2eXYZ ()
	: Te2ePoint<Double_t, 3> ()
{
} 

/**
 * \brief Creates new 3d object with flag
 */
Te2eXYZ::Te2eXYZ (Bool_t flag)
	: Te2ePoint<Double_t, 3> (flag)
{
}

/**
 * \brief Create new 3D object with coordinates xvalue and yvalue 
 */
Te2eXYZ::Te2eXYZ (Double_t xvalue, Double_t yvalue, Double_t zvalue, Bool_t flag) 
	: Te2ePoint<Double_t, 3> (flag, xvalue, yvalue, zvalue)
{
} 

/**
 * \brief Assigment operator for downwards compability
 */
Te2eXYZ& Te2eXYZ::operator= (const Te2ePoint<Double_t, 3> &point2)
{
	mData[0] = point2[0];
	mData[1] = point2[1];
	mData[2] = point2[2];
	mEnabled = point2.Enabled();
	return *(dynamic_cast<Te2eXYZ*> (this));
}

/**
 * \brief Returns X position 
 */
Double_t Te2eXYZ::X () const
{ 
	return mData[0]; 
} 

/**
 * \brief Returns Y position 
 */
Double_t Te2eXYZ::Y () const
{ 
	return mData[1]; 
} 

/**
 * \brief Returns Z position 
 */
Double_t Te2eXYZ::Z () const
{ 
	return mData[2]; 
} 

/**
 * \brief Sets X position
 */
void Te2eXYZ::SetX (Double_t xvalue) 
{ 
	mData[0] = xvalue; 
} 

/**
 * \brief Sets Y position
 */
void Te2eXYZ::SetY (Double_t yvalue)
{ 
	mData[1] = yvalue; 
}  

/**
 * \brief Sets Z position
 */
void Te2eXYZ::SetZ (Double_t zvalue)
{ 
	mData[2] = zvalue; 
}  

/**
 * \brief Returns azimuthal angle
 */
Double_t Te2eXYZ::Phi () const
{ 
	return atan (mData[1]/mData[0]); 
} 

/**
 * \brief Returns polar angle
 */
Double_t Te2eXYZ::Theta () const
{ 
	return atan (Rho()/mData[2]); 
} 

/**
 * \brief Returns polar angle over the hole surface
 */
Double_t Te2eXYZ::Theta2Pi () const
{ 
	return atan (Rho()/mData[2]); 
} 


/**
 * \brief Returns xy-planar radius
 */
Double_t Te2eXYZ::Rho () const
{ 
	return sqrt(mData[0]*mData[0] + mData[1]*mData[1]); 
} 


