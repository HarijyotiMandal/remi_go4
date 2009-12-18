#include "TRemiUserSource.h"

#include "Riostream.h"
#include "TClass.h"

#include "TMath.h"
#include "TGo4Log.h"
#include "TGo4UserSourceParameter.h"
#include "TGo4EventErrorException.h"
#include "TGo4EventTimeoutException.h"
#include "TGo4EventEndException.h"

// class required only to use methods, which are available in TGo4MbsSource

TRemiUserSource::TRemiUserSource(TGo4UserSourceParameter* par) :
   TGo4EventSource(),
   fArg()
{
   TGo4Log::Debug(" New DabcSource %s: par: %s", GetName(), par->GetName());

   fArg = par->GetName();

   cout << " !!! ROC !!!   Create New RocSource  arg:" << fArg << endl;

   Open();
}

TRemiUserSource::TRemiUserSource() : TGo4EventSource(), fArg()
{
}


TRemiUserSource::~TRemiUserSource()
{
   Close();
}

Bool_t TRemiUserSource::CheckEventClass(TClass* cl)
{
   return cl->InheritsFrom(TGo4MbsEvent::Class());
}

/**
 * Basically a copy from TRemiEventSource
 */

Bool_t TRemiUserSource::BuildEvent(TGo4EventElement* dest)
{
	Double_t buf;
	Int_t status=1;
	Text_t buffer[TGo4EventSource::fguTXTLEN];
	Int_t scanresult=0;
	Int_t numval=0;
	
	mbs = (TGo4MbsEvent*) dest;
	const char* cursor = fxNextline.Data();
	
	// read next line into buffer
	do{
	  // read whole line
	  fxFile->getline(const_cast<Text_t*>(fxNextline.Data()),TGo4EventSource::fguTXTLEN,'\n' );
	  // reached last line or read error?
	  if(fxFile->eof() || !fxFile->good())
	  {
		SetCreateStatus(1);
		snprintf(buffer,TGo4EventSource::fguTXTLEN,"End of input file %s", GetName());
		SetErrMess(buffer);
		throw TGo4EventErrorException(this);
	  }
	}while(strstr(fxNextline.Data(),"#") || strstr(fxNextline.Data(),"!") );
	
	// process MBS sub event
	do{
	  scanresult=sscanf(cursor,"%s",buffer);
	  if(scanresult!=0 && scanresult!=-1)
	  {
		buf=std::atof(buffer);
		mbs->AddSubEvent(0,(Short_t*) &buf, sizeof(Short_t) + 2);
		status=0; // only ok if at least one value scanned
	  }
	  numval++;
	  cursor+=strlen(buffer)+1;
	} while( scanresult!=0 && scanresult!=-1);
	return kTRUE;
}


Int_t TRemiUserSource::Open()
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


Int_t TRemiUserSource::Close()
{
	if(!fbIsOpen) return -1;

	cout << "Close of TRemiUserSource"<< endl;
	Int_t status=0; // close status of source
	delete fxFile;
	fbIsOpen=kFALSE;
	return status;
}
