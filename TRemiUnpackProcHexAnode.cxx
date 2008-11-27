#include "TRemiUnpackProcHexAnode.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode()
{
}

/**
 * \brief Constructor to directly build a object of this class using configuration file
 */
TRemiUnpackProcHexAnode::TRemiUnpackProcHexAnode(ConfigFile* UnpackConf, TString particle) : TRemiUnpackProcTof(UnpackConf, particle)
{
}

/**
 * \brief Destructor
 */
TRemiUnpackProcHexAnode::~TRemiUnpackProcHexAnode()
{
}

/**
 * \brief calculate positions of current event
 */
void TRemiUnpackProcHexAnode::CalculatePosition()
{
}

/**
 * \brief Returns positions of current event
 */
vector<TRemiXY*> TRemiUnpackProcHexAnode::GetPosition()
{ return mPos; }

/**
 * \brief Returns flags of current event
 */
vector<Bool_t> TRemiUnpackProcHexAnode::GetFlag()
{ return mFlag; }

