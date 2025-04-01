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

#ifndef TRemiUnpackEventSourceSQS_H
#define TRemiUnpackEventSourceSQS_H

#include "TGo4EventSource.h"
#include <fstream>

class TSQSRemiRawEvent;
class TGo4UserSourceParameter;
class TRemiDetectorHit;

class TRemiUnpackEventSourceSQS : public TGo4EventSource {
   public:

      TRemiUnpackEventSourceSQS();

      /** Create source specifying values directly */
      TRemiUnpackEventSourceSQS(const char *name, Int_t timeout, Int_t buffer_size);

      /** Create source from setup within usersource parameter object */
      TRemiUnpackEventSourceSQS(TGo4UserSourceParameter *par);

      virtual ~TRemiUnpackEventSourceSQS();

      /** Open the file or connection. */
      virtual Int_t Open();

      /** Close the file or connection. */
      virtual Int_t Close();

      /** This method checks if event class is suited for the source */
      Bool_t CheckEventClass(TClass *cl) override;

      /** This methods actually fills the target event class which is passed as pointer.
        * Uses the latest event which is referenced
        * by fxEvent or fxBuffer. Does _not_ fetch a new event
        * from source, therefore one source event may be used
        * to fill several TSQSRemiEvent classes. To get a new
        * event call NextEvent() before this method.*/
      Bool_t BuildEvent(TGo4EventElement *dest) override;

      // const char *GetArgs() const { return fxArgs.Data(); }

      // void SetArgs(const char *arg) { fxArgs = arg; }

      // Int_t GetPort() const { return fiPort; }

      // void SetPort(Int_t val) { fiPort = val; }
      void SetTimeout(Int_t val) { timeout = val; }
      void SetBufferSize(Int_t val) { buffer_size = val; }

   private:

      // Bool_t fbIsOpen{kFALSE};

      /** Optional argument string */
      // TString fxArgs;

      /** Optional port number  */
      // Int_t fiPort{0};


      Int_t timeout{0};
      Int_t buffer_size{0};

   ClassDefOverride(TRemiUnpackEventSourceSQS, 1)
};

#endif
