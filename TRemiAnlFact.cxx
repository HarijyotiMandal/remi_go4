//---------------------------------------------------------------
//        Go4 Release Package v4.00-02 (build 40002)
//                      13-May-2008
//---------------------------------------------------------------
//   The GSI Online Offline Object Oriented (Go4) Project
//   Experiment Data Processing at EE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------
#include "TRemiAnlFact.h"

#include "Riostream.h"

#include "TGo4EventSourceParameter.h"
#include "TGo4UserSourceParameter.h"

#include "TRemiRawEvent.h"
#include "TRemiAnlEvent.h"
#include "TRemiAnlProc.h"
#include "TRemiEventSource.h"

//***********************************************************
TRemiAnlFact::TRemiAnlFact(const char* name)
: TGo4EventServerFactory(name)
{
}
//***********************************************************
TRemiAnlFact::TRemiAnlFact()
: TGo4EventServerFactory()
{
}
//***********************************************************
TRemiAnlFact::~TRemiAnlFact()
{
}
//***********************************************************

TGo4EventElement * TRemiAnlFact::CreateInputEvent()
{
   TRemiRawEvent* event = new TRemiRawEvent("RemiRawEvent");
   return event;

}

//-----------------------------------------------------------
TGo4EventProcessor * TRemiAnlFact::CreateEventProcessor(TGo4EventProcessorParameter* par)
{
   TRemiAnlProc* anlproc = new TRemiAnlProc("e2eAnlProc");
   return anlproc;
}

//-----------------------------------------------------------
TGo4EventElement * TRemiAnlFact::CreateOutputEvent()
{ // name is given in TRemiAnlEvent
   TRemiAnlEvent * anlevent = new TRemiAnlEvent("e2eAnlEvent");
   SetOutputEvent(anlevent); // important for some event store implementations!!!
   return anlevent;
}

//-----------------------------------------------------------
TGo4EventSource * TRemiAnlFact::CreateEventSource(TGo4EventSourceParameter * par)
{
TGo4EventSource* rev=0;
if(par)
      {
         if(!strcmp(par->ClassName(),"TGo4UserSourceParameter"))
            {
               rev= new TRemiEventSource(dynamic_cast<TGo4UserSourceParameter* > (par) );
               cout <<"TRemiAnlFact::CreateEventSource with UserSourceParameter" << endl;
            }
         else
            {
               rev=TGo4EventServerFactory::CreateEventSource(par);
               cout <<"TRemiAnlFact::CreateEventSource with parameter "<<par->GetName() << endl;

            }
      }
return rev;
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
