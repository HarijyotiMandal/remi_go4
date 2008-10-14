#ifndef SPOINT_INLINE_H
#define SPOINT_INLINE_H

#include "Te2ePoint.h"
#include <vector>


/**
 * \brief Base constructor without content initialisation
 */
template <class Type>
		Te2ePoint<Type>::Te2ePoint (Int_t dims, Bool_t flag)
{
	mDim = dims;
	mEnabled = flag;
	mData = vector<Type>(mDim);
}

/** 
 * \brief Constructor that allows to initialise up to five elements. 
 */

template <class Type>
		Te2ePoint<Type>::Te2ePoint (Int_t dims, Bool_t flag, Type x1, Type x2, Type x3, Type x4, Type x5)
{
	mDim=dims;
	mEnabled=flag;
	mData = vector<Type>(mDim);
	if (mDim >= 1) mData[0] = x1;
	if (mDim >= 2) mData[1] = x2;
	if (mDim >= 3) mData[2] = x3;
	if (mDim >= 4) mData[2] = x4;
	if (mDim >= 5) mData[3] = x5;
}


/** \brief Sets internal flag to enabled */
template <class Type>
		void Te2ePoint<Type>::Enable()
{
	mEnabled = kTRUE;
} 

/** \brief Sets internal flag to disabeld */
template <class Type>
		void Te2ePoint<Type>::Disable()
{
	mEnabled = kFALSE;
}

/** \brief Returns status of internal flag */
template <class Type>
		Bool_t Te2ePoint<Type>::Enabled()
{
	return mEnabled;
}


#endif
