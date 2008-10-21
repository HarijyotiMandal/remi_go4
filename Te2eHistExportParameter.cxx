//---------------------------------------------------------------
//        Go4 Release Package v2.8-0 (build 20800) 
//                      23-Sep-2004
//---------------------------------------------------------------
//	 The GSI Online Offline Object Oriented (Go4) Project
//	 Experiment Data Processing at DVEE department, GSI
//---------------------------------------------------------------
//
//Copyright (C) 2000- Gesellschaft f. Schwerionenforschung, GSI
//                    Planckstr. 1, 64291 Darmstadt, Germany
//Contact:            http://go4.gsi.de
//----------------------------------------------------------------
//This software can be used under the license agreements as stated
//in Go4License.txt file which is part of the distribution.
//----------------------------------------------------------------

// Parameter class for TOF measured with TAC

#include "Te2eHistExportParameter.h"

#include "Riostream.h"


//***********************************************************
Te2eHistExportParameter::Te2eHistExportParameter() 
: TGo4Parameter("Te2eHistExportParameter")
{ 
  useAutoExport=kFALSE;
  SearchString="*";
  AsciiFolder="hist/";
  useGnuplot=kFALSE;
  EpsFolder="hist/";
}
//***********************************************************
Te2eHistExportParameter::Te2eHistExportParameter(const char* name) 
: TGo4Parameter(name)
{ 
  useAutoExport=kFALSE;
  SearchString="*";
  AsciiFolder="hist/";
  useGnuplot=kFALSE;
  EpsFolder="hist/";
}
//***********************************************************
Te2eHistExportParameter::~Te2eHistExportParameter() 
{ 
}
//***********************************************************

//-----------------------------------------------------------
Int_t Te2eHistExportParameter::PrintParameter(Text_t * n, Int_t)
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
Bool_t Te2eHistExportParameter::UpdateFrom(TGo4Parameter *pp)
{
  if(pp->InheritsFrom("Te2eHistExportParameter"))
  {
      Te2eHistExportParameter * from;
      from = (Te2eHistExportParameter *) pp;
      cout << "**** Te2eHistExportParameter " << GetName() << " updated from auto save file" << endl;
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
ClassImp(Te2eHistExportParameter);




//----------------------------END OF GO4 SOURCE FILE ---------------------


