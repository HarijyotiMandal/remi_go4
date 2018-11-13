#ifndef TREMIWHITELISTCOND_H
#define TREMIWHITELISTCOND_H

#include "TGo4Condition.h"


class TRemiWhitelistCond : public TGo4Condition {
	public:
		TRemiWhitelistCond();
		TRemiWhitelistCond(const char * name, const char * title, const Int_t num, const Int_t * values);
		TRemiWhitelistCond(const char * name, const char * title, const Int_t start, const Int_t stop, const Int_t step = 1);
		virtual ~TRemiWhitelistCond();

		virtual void SetValues() {} //TODO
		virtual Bool_t Test(Int_t value);

		void PrintCondition(Bool_t full = kFALSE);
		void PrintValues();

		Bool_t UpdateFrom(TGo4Condition * cond, Bool_t counts);

	private:
		Int_t num;
		Int_t * values;

	ClassDef(TRemiWhitelistCond, 1);
};

#endif // TREMIWHITELISTCOND_H
