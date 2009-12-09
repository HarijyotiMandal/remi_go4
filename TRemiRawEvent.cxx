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
#include "TRemiRawEvent.h"

#include "Riostream.h"

#include "TGo4Log.h"

#include "TRemiEventSource.h"
#include "TGo4TreeSource.h"
#include "TGo4FileSource.h"

TRemiRawEvent::TRemiRawEvent()
:TGo4EventElement("RemiRawEvent"), fxUserSource(0), fxTreeSource(0), fxFileSource(0)
{
   fiColumns=0;
   fdData=0; // default ctor is for streamer only, avoid heap objects here!

}

TRemiRawEvent::TRemiRawEvent(const char* name)
:TGo4EventElement(name), fxUserSource(0), fxTreeSource(0), fxFileSource(0)
{
   fiColumns=10;
   fdData=new Double_t[fiColumns];

}

TRemiRawEvent::~TRemiRawEvent()
{

delete [] fdData;

}

Int_t TRemiRawEvent::Fill()
{
Int_t rev=0;
   if(fxUserSource)
      {
         Clear();
         // fill from our source
         rev=fxUserSource->NextEvent();
         if(rev!=0)
            {
               cout<<"Remi Raw Event --  !!! NextEvent() error:";
               cout<<fxUserSource->GetErrMess()<<endl;
               return rev;
            }
         else
            {
               fxUserSource->BuildRemiEvent(this);
               return rev;
            }
      }

   else if(fxTreeSource)
      {
         Clear();
         if(fxTreeSource->BuildEvent(this))
            {
               return 0;
            }
         else
            {
               // error, may be end of tree..
               return 1;
            }

      }
else if(fxFileSource)
      {
         Clear();
         if(fxFileSource->BuildEvent(this))
            {
               return 0;
            }
         else
            {
               // error, may be end of tree..
               return 1;
            }

      }

   else
      {

         TGo4Log::Debug(" !!! RemiEvent: Fill ERROR:  unknown event source !!! ");
         return 1;
      }

   return 0;
}

Int_t TRemiRawEvent::Init()
{
   // Check event sources here and downcast the correct one:
   // will be called once before event processing is done
   if(CheckEventSource("TRemiEventSource"))
      {
         fxUserSource = dynamic_cast<TRemiEventSource*> (GetEventSource());
         fxTreeSource=0;
         fxFileSource=0;
      }
   else if(CheckEventSource("TGo4TreeSource"))
      {
         fxTreeSource = dynamic_cast<TGo4TreeSource*> (GetEventSource());
         fxUserSource=0;
         fxFileSource=0;
      }
   else if(CheckEventSource("TGo4FileSource"))
      {
         fxFileSource = dynamic_cast<TGo4FileSource*> (GetEventSource());
         fxTreeSource=0;
         fxUserSource=0;
      }
   else
      {
         cout<<" !!! RemiEvent: Init ERROR:  unknown event source !!!"<<endl;
         return 1;
      }
   return 0;
}



void TRemiRawEvent::Clear(Option_t *t)
{
for(Int_t t=0; t<fiColumns;++t)
{
   fdData[t]=0;
}

}

void TRemiRawEvent::ReAllocate(Int_t newsize)
{
   if( newsize <= fiColumns )
      {
         // newsize is smaller, we do not reallocate
      }
   else
      {
        cout <<"*** RemiRawEvent reallocating from "<<fiColumns<<" to "<<newsize << endl;
         Double_t* narray=new Double_t[newsize];
         for(Int_t i=0;i<fiColumns;++i)
            {
             narray[i]=fdData[i];
            }
         delete [] fdData;
         fdData=narray;
         fiColumns=newsize;
      }

}

void TRemiRawEvent::PrintEvent()
{
   TGo4EventElement::PrintEvent();
   cout<<" Remi Event printout: "<<endl;
   for(Int_t t=0; t<fiColumns;++t)
   {
      cout <<"\t dat("<<t<<")="<<fdData[t]<<endl;
   }
}

//----------------------------END OF GO4 SOURCE FILE ---------------------
