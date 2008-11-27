#include "TRemiUnpackProcPos.h"

/**
 * \brief Default constructor. Not to be used!
 */
TRemiUnpackProcPos::TRemiUnpackProcPos()
{
}

/**
 * \brief Principal constructor. Uses a configuration file
 */
TRemiUnpackProcPos::TRemiUnpackProcPos(ConfigFile* UnpackConf, TString particle): TRemiUnpackProcTof(UnpackConf, particle)
{
}

TRemiUnpackProcPos::~TRemiUnpackProcPos()
{
}

/**
 * \brief Returns positions of current event
 */
vector<TRemiXY*> TRemiUnpackProcPos::GetPosition()
{ return mPos; }

/**
 * \brief Returns flags of current event
 */
vector<Bool_t> TRemiUnpackProcPos::GetFlag()
{ return mFlag; }


ClassImp(TRemiUnpackProcPos);
