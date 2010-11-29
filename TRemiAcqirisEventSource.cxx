//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.3
//
//		This class provides TDC and ADC raw data arrays from Acquiris data file
//----------------------------------------------------------------

#include "TRemiAcqirisEventSource.h"



TRemiAcqirisEventSource::TRemiAcqirisEventSource(const char* name, const char* args, Int_t port) :
	TGo4EventSource(name),
	TRemiIncludeFunctions("Acquiris.conf"),
	fbIsOpen(kFALSE),
	fxFile(0)
{
   Open();
}


TRemiAcqirisEventSource::TRemiAcqirisEventSource() :
	TGo4EventSource("default YYY source"),
	fbIsOpen(kFALSE),
	fxFile(0)
{
}

TRemiAcqirisEventSource::~TRemiAcqirisEventSource()
{
	Close();
}

Bool_t TRemiAcqirisEventSource::CheckEventClass(TClass* cl)
{
   return cl->InheritsFrom(TRemiExtractEvent::Class());
}

Bool_t TRemiAcqirisEventSource::BuildEvent(TGo4EventElement* dest)
{
   fOutput = dynamic_cast<TRemiExtractEvent*> (dest);
   if (fOutput==0) return kFALSE;
   fOutput->CheckSizes(mNumAdcChan, mNumTdcChan, mNumTdcHits);

   char sbuf[1024], buffer[1024];

   // read another event from open file into our buffer
   do {
      fxFile->getline(sbuf, sizeof(sbuf), '\n' ); // read whole line
      if(fxFile->eof() || !fxFile->good()) {
         // reached last line or read error?
         SetCreateStatus(1);
         SetErrMess(Form("End of input file %s", GetName()));
         SetEventStatus(1);
      }
   } while(strstr(sbuf,"#") || strstr(sbuf,"!") ); // skip any comments

   Int_t status=1;
   // process on event information in our buffer
   // scan the last input line for values:
   Int_t scanresult=0;
   Int_t numval=0;
   const char* cursor = sbuf;
   do {
//       fOutput->ReAllocate(numval+1); // check if realloc necessary
      scanresult = sscanf(cursor,"%s",buffer);
      //cout <<"BuildYYYEvent got buffer:"<<buffer<<", scanresult:";
      //cout << scanresult << endl;
      if(scanresult!=0 && scanresult!=-1) {
//          fOutput->fdData[numval] = atof(buffer);
         status=0; // only ok if at least one value scanned
      }
      numval++;
      cursor+=strlen(buffer)+1;
      //cout <<"cursor set to:"<<cursor << endl;
   } while( scanresult!=0 && scanresult!=-1);

   // test here for error in input event


   return kTRUE;
}

Int_t TRemiAcqirisEventSource::Open()
{
   if(fbIsOpen) return -1;
   cout << "Open of TRemiAcqirisEventSource"<< endl;
   // open connection/file
   fxFile = new std::ifstream("analyze.txt");
   if((fxFile==0) || !fxFile->good()) {
      delete fxFile; fxFile = 0;
      SetCreateStatus(1);
      SetErrMess(Form("Eror opening user file:%s",GetName()));
   }
   fbIsOpen=kTRUE;
   return 0;
}

Int_t TRemiAcqirisEventSource::Close()
{
   if(!fbIsOpen) return -1;
   cout << "Close of TRemiAcqirisEventSource"<< endl;
   Int_t status=0; // closestatus of source
   delete fxFile;
   fbIsOpen=kFALSE;
   return status;
}
