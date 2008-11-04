#include "Te2eEventElement.h"

#include "TGo4EventElement.h"
#include "TGo4FileSource.h"
#include "TString.h"
#include "Riostream.h"
#include "TROOT.h"

/**
 * \brief Default constructor
 */
Te2eEventElement::Te2eEventElement() : TGo4EventElement()
{
}

/**
 * \brief Constructor with a name
 * 
 * Just puts through the name to the corresponding constructor of TGo4EventElement
 */
Te2eEventElement::Te2eEventElement(const char* name) : TGo4EventElement(name)
{
}


Te2eEventElement::~Te2eEventElement()
{
}

/**
 * \brief Runs a macro belonging to current root file event source
 */
void Te2eEventElement::RunMacro(TGo4FileSource *rootfile) const
{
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
			cout << "*** Te2eUnpackEvent: Found macro " << filename << endl;
			TString command = ".x " + filename;
			gROOT->ProcessLine(command);
		}
		
	}
}

ClassImp(Te2eEventElement);

