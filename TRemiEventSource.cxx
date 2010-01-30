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
#include "TRemiEventSource.h"

#include "Riostream.h"
#include "snprintf.h"

#include "TGo4EventErrorException.h"
#include "TGo4EventTimeoutException.h"
#include "TGo4EventEndException.h"
#include "TGo4UserSourceParameter.h"
#include "TRemiRawEvent.h"
#include "TMath.h"

TRemiEventSource::TRemiEventSource(const char* name,
                                 const char* args, Int_t port)
: TGo4EventSource(name),
 fbIsOpen(kFALSE), fxArgs(args), fiPort(port), fxFile(0)
{
   Open();
}

TRemiEventSource::TRemiEventSource(TGo4UserSourceParameter* par)
: TGo4EventSource(" "),
fbIsOpen(kFALSE), fxArgs(" "), fiPort(0),fxFile(0)
{
   if(par)
      {
        SetName(par->GetName());
        SetPort(par->GetPort());
        SetArgs(par->GetExpression());
        Open();
      }
   else
      {
        cout <<"TRemiEventSource constructor with zero parameter!" << endl;
      }
}



TRemiEventSource::TRemiEventSource()
: TGo4EventSource("default Remi source"),
   fbIsOpen(kFALSE), fxArgs(" "), fiPort(0),fxFile(0)
{

}

TRemiEventSource::~TRemiEventSource()
{
   Close();
}

void TRemiEventSource::BuildRemiEvent(TRemiRawEvent* target)
{
   Int_t status=1;
   // process on event information in our buffer
   // scan the last input line for values:
   Text_t buffer[TGo4EventSource::fguTXTLEN];
   Int_t scanresult=0;
   Int_t numval=0;
   const char* cursor = fxNextline.Data();
   do{
      target->ReAllocate(numval+1); // check if realloc necessary
      scanresult=sscanf(cursor,"%s",buffer);
//       cout <<"BuildRemiEvent got buffer:"<<buffer<<", scanresult:";
//       cout << scanresult << endl;
      if(scanresult!=0 && scanresult!=-1)
         {
           target->fdData[numval]=std::atof(buffer);
           //cout <<"filled data:"<<target->fdData[numval] << endl;
            status=0; // only ok if at least one value scanned
         }
      numval++;
      cursor+=strlen(buffer)+1;
      //cout <<"cursor set to:"<<cursor << endl;
   } while( scanresult!=0 && scanresult!=-1);



   // test here for error in input event

   if(status==0)
      {
      target->SetValid(kTRUE); // reset target if previously was set to false
      // here build event from source!
      }
   else
      {
         target->SetValid(kFALSE);
         // somethings wrong, display error message from f_evt_error()
            SetErrMess("Remi Event Source --  ERROR !!!");
            throw TGo4EventErrorException(this);
      }
}

Int_t TRemiEventSource::NextEvent()
{
// read another event from open file into our buffer
do{
        fxFile->getline(const_cast<Text_t*>(fxNextline.Data()),
                        TGo4EventSource::fguTXTLEN,
                        '\n' ); // read whole line
        if(fxFile->eof() || !fxFile->good())
          {
              // reached last line or read error?
              SetCreateStatus(1);
              Text_t buffer[TGo4EventSource::fguTXTLEN];
              snprintf(buffer,TGo4EventSource::fguTXTLEN,
                  "End of input file %s", GetName());
              SetErrMess(buffer);
              throw TGo4EventErrorException(this);
          }
      //cout <<"read line:"<<fxNextline.Data() << endl;
}while(strstr(fxNextline.Data(),"#") || strstr(fxNextline.Data(),"!") ); // skip any comments

return 0;
}

Int_t TRemiEventSource::Open()
{
if(fbIsOpen)
   return -1;
cout << "Open of TRemiEventSource"<< endl;
// open connection/file
fxNextline.Capacity(TGo4EventSource::fguTXTLEN);
Int_t status=0; // openstatus of source
fxFile=new std::ifstream(GetName());
if(fxFile==0)
   {
      status=1;
      SetCreateStatus(status);
      Text_t buffer[TGo4EventSource::fguTXTLEN];
      snprintf(buffer,TGo4EventSource::fguTXTLEN,
               "Eror opening user file:%s",GetName());
      SetErrMess(buffer);
      throw TGo4EventErrorException(this);
   }
fbIsOpen=kTRUE;
return status;
}

Int_t TRemiEventSource::Close()
{
if(!fbIsOpen)
   return -1;

cout << "Close of TRemiEventSource"<< endl;
Int_t status=0; // closestatus of source
delete fxFile;
fbIsOpen=kFALSE;
return status;

}

//----------------------------END OF GO4 SOURCE FILE ---------------------
