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
#ifndef TRemiEVENTSOURCE_H
#define TRemiEVENTSOURCE_H

#include "TGo4EventSource.h"

using namespace std;
#include <fstream>

class TRemiRawEvent;
class TGo4UserSourceParameter;

class TRemiEventSource : public TGo4EventSource {
   public:

      TRemiEventSource();

      /** Create source specifying values directly */
      TRemiEventSource(const char* name, const char* args, Int_t port);

      /** Creat source from setup within usersource parameter object */
      TRemiEventSource(TGo4UserSourceParameter* par);

      virtual ~TRemiEventSource();


      /** Open the file or connection. */
      virtual Int_t Open();

      /** Close the file or connection. */
      virtual Int_t Close();

      /** Requests the next event from user event source. */
      virtual Int_t NextEvent();


      /** This methods actually fills the target event class which is passed as pointer. Uses the latest event which is referenced
        * by fxEvent or fxBuffer. Does _not_ fetch a new event
        * from source, therefore one source event may be used
        * to fill several TRemiEvent classes. To get a new
        * event call NextEvent() before this method.*/
      void BuildRemiEvent(TRemiRawEvent * target);

      const char* GetArgs() const { return fxArgs.Data(); }

      void SetArgs(const char* arg) { fxArgs=arg; }

      Int_t GetPort() const { return fiPort; }

      void SetPort(Int_t val) { fiPort=val; }

   private:

      Bool_t fbIsOpen;

      /** Optional argument string */
      TString fxArgs;

      /** Optional port number  */
      Int_t fiPort;

      /** file that contains the data in ascii format. */
      std::ifstream* fxFile; //!

      /** contains the next line in your file */
      TString fxNextline;

   ClassDef(TRemiEventSource, 1);
};

#endif //TGO4MBSSOURCE_H

//----------------------------END OF GO4 SOURCE FILE ---------------------
