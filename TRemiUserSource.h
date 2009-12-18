#ifndef TRocSource_H
#define TRocSource_H

#include "TGo4EventSource.h"
#include "TGo4MbsEvent.h"

/**
 * Interface to convert Ascii data into an MBS sub event
 * @since 12/2009
 */

class TGo4UserSourceParameter;

class TRemiUserSource : public TGo4EventSource {
  public:

    TRemiUserSource();

    TRemiUserSource(TGo4UserSourceParameter* par);

    virtual ~TRemiUserSource();

    /** Close the file or connection. */
    Int_t Close();

    /** Open the file or connection. */
    Int_t Open();

    virtual Bool_t CheckEventClass(TClass* cl);

    /** Builds next event */
    virtual Bool_t BuildEvent(TGo4EventElement* dest);

  private:
	
	TGo4MbsEvent* mbs;
    TString fArg;
	
	Bool_t fbIsOpen;
	
	/** file that contains the data in ascii format. */
	std::ifstream* fxFile;
	
	/** contains the next line in your file */
      TString fxNextline;

  ClassDef(TRemiUserSource,1)
};

#endif //TGO4MBSRANDOM_H
