//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 2.0
//
//		General base class for Event classes defined in GENERiC
//----------------------------------------------------------------
#include "TRemiEventElement.h"

#include "TGo4EventElement.h"
#include "TGo4FileSource.h"
#include "TString.h"
#include "Riostream.h"
#include "TROOT.h"

/**
 * \brief Default constructor
 */
TRemiEventElement::TRemiEventElement() : TGo4EventElement()
{
}

/**
 * \brief Constructor with a name
 * 
 * Just puts through the name to the corresponding constructor of TGo4EventElement
 */
TRemiEventElement::TRemiEventElement(const char* name) : TGo4EventElement(name)
{
}


TRemiEventElement::~TRemiEventElement()
{
}

/**
 * \brief Runs a macro belonging to current root file event source
 */
void TRemiEventElement::RunMacro()
{
	if (CheckEventSource("TGo4FileSource"))
	{
		TGo4FileSource* rootfile = (TGo4FileSource*)GetEventSource();
		if (rootfile)
		{
			cout << "*** " << ClassName() << ": Input file is " << rootfile->GetActiveName() << endl;
			TString filename = rootfile->GetActiveName();
			Int_t a=-1,b;
			do
			{
				b = a; // b gets last value of a
				a = filename.Index(".", b + 1); // start searching for next dot starting from last occurence
			}
			while (a != -1);
			filename.Resize(b); // truncate filename up to the last dot
			filename += ".C";
			ifstream fFile(filename);
			if(fFile) 
			{
				fFile.close();
				cout << "*** TRemiEventElement: Found macro " << filename << endl;
				TString command = ".x " + filename;
				gROOT->ProcessLine(command);
			}
			
		}
	}
}

ClassImp(TRemiEventElement);

