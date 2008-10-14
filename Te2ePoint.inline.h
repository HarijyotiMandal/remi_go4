#ifndef SPOINT_INLINE_H
#define SPOINT_INLINE_H

#include "Te2ePoint.h"
#include <vector>

/**
 * \brief Default constructor
 */
template <class Type, Int_t DIM>
		Te2ePoint<Type, DIM>::Te2ePoint ()
{
	mEnabled = kTRUE;
	mData = vector<Type>(DIM);
	Int_t i;
	for (i=0; i<DIM; i++)
		mData[i] = 0;
}

/**
 * \brief Base constructor without content initialisation
 */
template <class Type, Int_t DIM>
		Te2ePoint<Type, DIM>::Te2ePoint (Bool_t flag)
{
	mEnabled = flag;
	mData = vector<Type>(DIM);
	Int_t i;
	for (i=0; i<DIM; i++)
		mData[i] = 0;
}

/** 
 * \brief Constructor that allows to initialise up to five elements. 
 */
template <class Type, Int_t DIM>
		Te2ePoint<Type, DIM>::Te2ePoint (Bool_t flag, Type x1, Type x2, Type x3, Type x4, Type x5)
{
	mEnabled=flag;
	mData = vector<Type>(DIM);
	if (DIM >= 1) mData[0] = x1;
	if (DIM >= 2) mData[1] = x2;
	if (DIM >= 3) mData[2] = x3;
	if (DIM >= 4) mData[3] = x4;
	if (DIM >= 5) mData[4] = x5;
	if (DIM > 5)
	{
		Int_t i;
		for (i=5; i<DIM; i++)
			mData[i] = 0;
	}
}

/**
 * \brief Standard assigment operator
 */
/*template<class Type, Int_t DIM>
		Te2ePoint<Type, DIM> Te2ePoint<Type, DIM>::operator = (const Te2ePoint<Type, DIM> &point2)
{
	memcpy(DIM, point2.DIM, sizeof(Int_t));
	memcpy(mData, point2.mData, sizeof(vector<Type, DIM>(DIM)));
	memcpy(mEnabled, point2.mEnabled, sizeof(Bool_t));
	return this;
}*/

/** 
 * \brief Addition of two points 
 */
template<class Type, Int_t DIM>
		Te2ePoint<Type, DIM> Te2ePoint<Type, DIM>::operator + (const Te2ePoint<Type, DIM> &point2) const
{
	Te2ePoint<Type, DIM> newpt;
	Int_t i;
	for (i=0; i<DIM; i++)
		newpt.mData[i] = mData[i] + point2.mData[i];
	return newpt;
}

/** 
 * \brief Substraction of two points 
 */
template<class Type, Int_t DIM>
		Te2ePoint<Type, DIM> Te2ePoint<Type, DIM>::operator - (const Te2ePoint<Type, DIM> &point2) const
{
	Te2ePoint<Type, DIM> newpt;
	Int_t i;
	for (i=0; i<DIM; i++)
		newpt.mData[i] = mData[i] - point2.mData[i];
	return newpt;
}

/**
 * \brief Returns squared length of the point vector
 */
template<class Type, Int_t DIM>
		Type Te2ePoint<Type, DIM>::Length2() const
{
	Type length2 = 0;
	Int_t i;
	for (i=0; i<DIM; i++)
		length2 += mData[i]*mData[i];
	return length2;
}

/**
 * \brief Returns length of the point vector (also referred to as 'Radius')
 */
template<class Type, Int_t DIM>
		Type Te2ePoint<Type, DIM>::Length() const
{
	return sqrt (Length2());
}

/**
 * \brief Returns distance to a second point
 */
template<class Type, Int_t DIM>
		Type Te2ePoint<Type, DIM>::Distance( const Te2ePoint<Type, DIM> &point2 ) const
{
	Te2ePoint<Type, DIM> newpt;
// 	newpt = this - point2;
	return newpt.Length();
}

/** \brief Sets internal flag to enabled */
template <class Type, Int_t DIM>
		void Te2ePoint<Type, DIM>::Enable()
{
	mEnabled = kTRUE;
} 

/** \brief Sets internal flag to disabeld */
template <class Type, Int_t DIM>
		void Te2ePoint<Type, DIM>::Disable()
{
	mEnabled = kFALSE;
}

/** \brief Returns status of internal flag */
template <class Type, Int_t DIM>
		Bool_t Te2ePoint<Type, DIM>::Enabled()
{
	return mEnabled;
}


#endif
