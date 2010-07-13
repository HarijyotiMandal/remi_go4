//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800)
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#ifndef TRemiFDCSPROCESSOR_H
#define TRemiFDCSPROCESSOR_H

#include "TRemiIncludeFunctions.h"
#include "TRemiCalcEvent.h"
#include "TRemiFinishParameter.h"
#include "TRemiFinishProcAlign.h"
#include "TH2Fsmooth.h"
#include "TRemiPxyz.h"

#include "TGo4EventProcessor.h"

#include <vector>

class TRemiFinishEvent; // This declaration is unavoidable because of a loop inclusion between TRemiFinishProc and TRemiFinishEvent

/**
 * \brief Main class running the Fin step
 */
class TRemiFinishProc : public TGo4EventProcessor, protected TRemiIncludeFunctions
{
public:
    TRemiFinishProc() ;
    TRemiFinishProc(const char* name);
    virtual ~TRemiFinishProc() ;
		virtual Bool_t BuildEvent(TGo4EventElement* dest);
		/** This method checks if event class is suited for the source */
		virtual Bool_t CheckEventClass(TClass* fl);

private:
    TRemiCalcEvent		*fInput; ///< Input event
    TRemiFinishEvent	*poutevt; ///< Output event

    Int_t mNumElec;	///< No. of electrons
    Int_t mNumIon;	///< No. of ions

    TRemiFinishParameter *fParafdcs; ///< Parameter Object for Fin step

    bool	mUseAligned;	///< Do analysis for aligned molecules
    TRemiFinishProcAlign *fAligned; ///< handles all spectra related to aligned molecules

    std::vector <TRemiPxyz*> Pr; ///< Ion momentum vectors
    std::vector <TRemiPxyz*> Pe; ///< Electron momentum vectors
    std::vector <Double_t> mRadiusE;	///< Electron radius on detector
    TRemiPxyz *Pq; ///< Momentum transfer
    TRemiPxyz *mPkick; ///< Momentum transfer to ionic system
    TRemiPxyz *Po; ///< Initial momentum std::vector of the projectile;
    TRemiPxyz *mNormal;	///< Normal vector of the electron-electron plane
    TRemiPxyz *mNormalScat;	///< Normal vector of the scattering plane


    ClassDef(TRemiFinishProc,1);
};
#endif //TRemiFDCSPROCESSOR_H




//----------------------------END OF GO4 SOURCE FILE ---------------------

