// $Id$
//-----------------------------------------------------------------------
//       The GSI Online Offline Object Oriented (Go4) Project
//         Experiment Data Processing at EE department, GSI
//-----------------------------------------------------------------------
// Copyright (C) 2000- GSI Helmholtzzentrum fuer Schwerionenforschung GmbH
//                     Planckstr. 1, 64291 Darmstadt, Germany
// Contact:            http://go4.gsi.de
//-----------------------------------------------------------------------
// This software can be used under the license agreements as stated
// in Go4License.txt file which is part of the distribution.
//-----------------------------------------------------------------------

#include "TRemiUnpackEventSourceSQS.h"

#include "TClass.h"

#include "TGo4Log.h"
#include "TGo4EventErrorException.h"
#include "TGo4EventEndException.h"
#include "TGo4UserSourceParameter.h"
#include "../EventElement/TSQSRemiRawEvent.h"
#include "../Core/Point/TRemiDetectorHit.h"

#include <string.h>
#include <iostream>

TRemiUnpackEventSourceSQS::TRemiUnpackEventSourceSQS(const char *name,
                                 Int_t timeout,
                                 Int_t buffer_size) :
   TGo4EventSource(name),
   timeout(timeout),
   buffer_size(buffer_size)
{
   Open();
}

TRemiUnpackEventSourceSQS::TRemiUnpackEventSourceSQS(TGo4UserSourceParameter* par) :
   TGo4EventSource(" "),
   timeout(0),
   buffer_size(0)
{
   if(par) {
     std::cout << "DEBUG " << par->GetName() << std::endl;
      SetName(par->GetName());
      // SetPort(par->GetPort());
      // SetArgs(par->GetExpression());
      Open();
   } else {
      TGo4Log::Error("TRemiUnpackEventSourceSQS constructor with zero parameter!");
   }
}

TRemiUnpackEventSourceSQS::TRemiUnpackEventSourceSQS() :
   TGo4EventSource("default SQSRemi source"),
   timeout(0),
   buffer_size(0)
{
}

TRemiUnpackEventSourceSQS::~TRemiUnpackEventSourceSQS()
{
   Close();
}

Bool_t TRemiUnpackEventSourceSQS::CheckEventClass(TClass *cl)
{
   return cl->InheritsFrom(TSQSRemiRawEvent::Class());
}

Bool_t TRemiUnpackEventSourceSQS::BuildEvent(TGo4EventElement *dest)
{
   TSQSRemiRawEvent* evnt = (TSQSRemiRawEvent*) dest;
   if (!evnt) return kFALSE;

   TRemiDetectorHit dummy = TRemiDetectorHit(1., 2., 3.);;

   evnt->AddIon(dummy);

   return kTRUE;
}

Int_t TRemiUnpackEventSourceSQS::Open()
{
   // if(fbIsOpen) return -1;
   TGo4Log::Info("Open of TRemiUnpackEventSourceSQS %s", GetName());

   int timeout = 0;
   int buffer = 0;

   // TString_t name = GetName();

   return 0;
}

Int_t TRemiUnpackEventSourceSQS::Close()
{
   TGo4Log::Info("Close of TRemiUnpackEventSourceSQS");
}
