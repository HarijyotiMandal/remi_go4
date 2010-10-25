//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Parameter class for the automatic export of Histograms to Ascii or Images via Gnuplot
//----------------------------------------------------------------

#include "TRemiHistExportParameter.h"

#include "Riostream.h"


//***********************************************************
TRemiHistExportParameter::TRemiHistExportParameter() 
: TGo4Parameter("TRemiHistExportParameter")
{ 
	useAutoExport=kFALSE;
	SearchString="*";
	AsciiFolder="hist/";
	useGnuplot=kFALSE;
	EpsFolder="hist/";
}
//***********************************************************
TRemiHistExportParameter::TRemiHistExportParameter(const char* name) 
: TGo4Parameter(name)
{ 
	useAutoExport=kFALSE;
	SearchString="*";
	AsciiFolder="hist/";
	useGnuplot=kFALSE;
	EpsFolder="hist/";
}
//***********************************************************
TRemiHistExportParameter::~TRemiHistExportParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t TRemiHistExportParameter::PrintParameter(Text_t * n, Int_t)
{
	cout << "Parameter " << GetName()<<":" <<endl; 
	cout << " useAutoExport="<<useAutoExport<<endl;
	cout << " SearchString="<<SearchString<<endl;
	cout << " AsciiFolder="<<AsciiFolder<<endl;
	cout << " useGnuplot="<<useGnuplot<<endl;
	cout << " EpsFolder="<<EpsFolder<<endl;
	return 0;
}
//-----------------------------------------------------------
Bool_t TRemiHistExportParameter::UpdateFrom(TGo4Parameter *pp)
{
	if(pp->InheritsFrom("TRemiHistExportParameter"))
	{
		TRemiHistExportParameter * from;
		from = (TRemiHistExportParameter *) pp;
		cout << "**** TRemiHistExportParameter " << GetName() << " updated from auto save file" << endl;
		useAutoExport=from->useAutoExport;
		SearchString=from->SearchString;
		AsciiFolder=from->AsciiFolder;
		useGnuplot=from->useGnuplot;
		EpsFolder=from->EpsFolder;
	}
	else
		cout << "Wrong parameter object: " << pp->ClassName() << endl;
	return kTRUE;
}
ClassImp(TRemiHistExportParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


