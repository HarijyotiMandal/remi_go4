#include <iostream.h>
#include <stdlib.h>
#include <string.h>
#include <fstream>
#include "math.h"
#include "UserFunction.h"

#include "TH1.h"
#include "TH2.h"
#include "TCutG.h"
#include "TGo4PolyCond.h"
#include "TString.h"


UserFunction::UserFunction()
	{
	}

UserFunction::~UserFunction()
	{
		cout << "deleting UserFunction Member" << endl;
	}

// Initialize Histogram save-file
TString UserFunction::InitHistograms(TString name)
{
	TString filename=name + "hist.dat";
	ofstream file_out(filename);
	file_out.close();
	return filename;
}

// Save Histogram name to save-file
void UserFunction::SaveHistogram(TString filename, TString histname)
{
	ofstream file_out (filename, ios::app);
	file_out << histname << endl;
	file_out.close();
}

// Functions to make 1-dimensional histograms
TH1I* UserFunction::MakeH1I( const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, const char* folder)
{
	TString fullname = MakeName(name, folder);
	TH1I* histo = dynamic_cast<TH1I*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH1I(name, title, nbinsx, xlow, xup);
	else histo = new TH1I(name, TString(name) + " histogram", nbinsx, xlow, xup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}


TH1F* UserFunction::MakeH1F(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, const char* folder)
{
	TString fullname = MakeName(name, folder);
	TH1F* histo = dynamic_cast<TH1F*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH1F(name, title, nbinsx, xlow, xup);
	else histo = new TH1F(name, TString(name) + " histogram", nbinsx, xlow, xup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

TH1F* UserFunction::MakeH1F2(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder, TString savefile)
{
	TString fullname = MakeName(name, folder);
	TH1F* histo = dynamic_cast<TH1F*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	SaveHistogram(savefile, fullname);
	if (histo) return histo;
	if (title!=0) histo = new TH1F(name, title, nbinsx, xlow, xup);
	else histo = new TH1F(name, TString(name) + " histogram", nbinsx, xlow, xup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

TH1F* UserFunction::MakeH1F3(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, vector<TString> SavedHistograms, TString folder)
{
	TString fullname = MakeName(name, folder);
	SavedHistograms.push_back(fullname);
	TH1F* histo = dynamic_cast<TH1F*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH1F(name, title, nbinsx, xlow, xup);
	else histo = new TH1F(name, TString(name) + " histogram", nbinsx, xlow, xup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}


// Functions to make 2-dimensional histograms
TH2I* UserFunction::MakeH2I(const char* name, const char* title, Int_t nbinsx,Double_t xlow,Double_t xup,
		Int_t nbinsy,Double_t ylow,Double_t yup, const char* folder)
{ 
	TString fullname = MakeName(name, folder);
	TH2I* histo = dynamic_cast<TH2I*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH2I(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
	else histo = new TH2I(name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

TH2F* UserFunction::MakeH2F(const char* name, const char* title, Int_t nbinsx,Double_t xlow,Double_t xup,
			    Int_t nbinsy,Double_t ylow,Double_t yup, const char* folder)
{ 
	TString fullname = MakeName(name, folder);
	TH2F* histo = dynamic_cast<TH2F*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH2F(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
	else histo = new TH2F(name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

// Function to make Window condition				
TGo4WinCond* UserFunction::MakeWinCond(const char* name, const char* title, Double_t left, Double_t right, const char* folder, const char* histo_name) 
{
	TString fullname = MakeName(name, folder);
  	TGo4WinCond* wincond = dynamic_cast<TGo4WinCond*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
  	if (wincond) 
  		wincond->ResetCounts();
  	else
  	{
  		if (title!=0) 
  			wincond = new TGo4WinCond((Text_t*)name, (Text_t*)title); 
  		else { 
    			TString stitle(name);
    			stitle += " window condition";
    			wincond = new TGo4WinCond((Text_t*)name, (Text_t*) stitle.Data());
  		}
  		wincond->SetValues(left, right);
  		wincond->Enable();
  		TGo4Analysis::Instance()->AddAnalysisCondition(wincond, folder);
  	}
  	wincond->SetHistogram(histo_name); // link with histogram
  	return wincond;
}

// Function to make Polygon condition				
TGo4PolyCond* UserFunction::MakePolyCond(const char* name, const char* title, Int_t points, Double_t* xvalues, Double_t* yvalues, const char* folder, const char* histo_name)
{
	TString fullname = MakeName(name, folder);
  	TGo4PolyCond* polycond = dynamic_cast<TGo4PolyCond*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
  	if (polycond) 
  		polycond->ResetCounts();
  	else
  	{
  		if (title!=0) 
  			polycond = new TGo4PolyCond((Text_t*)name, (Text_t*)title); 
  		else { 
    			TString stitle(name);
    			stitle += " Polygon condition";
    			polycond = new TGo4PolyCond((Text_t*)name, (Text_t*) stitle.Data());
  		}
  		TCutG* mycut= new TCutG("initialcut", points, xvalues, yvalues); // Create cut of xvalue and yvalue array
  		polycond->SetValues(mycut);
  		polycond->Enable();
  		TGo4Analysis::Instance()->AddAnalysisCondition(polycond, folder);
  	}
  	polycond->SetHistogram(histo_name); // link with histogram
  	return polycond;
}

// Function to make standard window condition array with separated low and high values for each condition
TGo4CondArray* UserFunction::MakeWinCondArray(const char* name, Int_t elements, Double_t* lowvalues, Double_t* highvalues, const char* folder, const char* histo_name)
{
	TString fullname = MakeName(name, folder);
  	TGo4CondArray* condarray = dynamic_cast<TGo4CondArray*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
  	if (condarray) 
  		condarray->ResetCounts();
  	else
  	{
  		condarray = new TGo4CondArray(name, elements, kWINDOW);
  		condarray->SetValues(lowvalues[0], highvalues[elements-1]);
  		for (Int_t i=0; i<elements; i++) 
  			(condarray->At(i))->SetValues(lowvalues[i],highvalues[i]);
  		condarray->Enable();
  		TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
  	}
	condarray->SetHistogram(histo_name); // link with histogram
  	return condarray;
}

// Function to make incremental window condition array where the high value of cond. i is the low value of cond. i+1
TGo4CondArray* UserFunction::MakeIncWinCondArray(const char* name, Int_t elements, Double_t* values, const char* folder, const char* histo_name)
{
	TString fullname = MakeName(name, folder);
  	TGo4CondArray* condarray = dynamic_cast<TGo4CondArray*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
  	if (condarray) 
  		condarray->ResetCounts();
  	else
  	{
  		condarray = new TGo4CondArray(name, elements, kWINDOW);
  		condarray->SetValues(values[0], values[elements]);
  		for (Int_t i=0; i<elements; i++) 
  			(condarray->At(i))->SetValues(values[i],values[i+1]);
  		condarray->Enable();
  		TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
  	}
	condarray->SetHistogram(histo_name); // link with histogram
  	return condarray;
}

// Function to make polygon condition array where all conditions are initialized with the same cut
TGo4CondArray* UserFunction::MakePolyCondArray(const char* name, Int_t elements, TCutG* cut, const char* folder, const char* histo_name)
{
	TString fullname = MakeName(name, folder);
  	TGo4CondArray* condarray = dynamic_cast<TGo4CondArray*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
  	if (condarray) 
  		condarray->ResetCounts();
  	else
  	{
  		condarray = new TGo4CondArray(name, elements, kPOLYGON);
  		condarray->SetValues(cut);
  		condarray->Enable();
  		TGo4Analysis::Instance()->AddAnalysisCondition(condarray, folder);
  	}
	condarray->SetHistogram(histo_name); // link with histogram
  	return condarray;
}

void UserFunction::RotateXY(Float_t fXc, Float_t fYc, Float_t angle,Float_t& x, Float_t& y)
	{
		Float_t fAngle= (Float_t)angle * 3.1415926/180.0;
		Float_t temp=x;
		x=cos(fAngle)*(temp-fXc) - sin(fAngle)*(y-fYc) + fXc;
		y=sin(fAngle)*(temp-fXc) + cos(fAngle)*(y-fYc) + fYc;
	}
	
float UserFunction::AzimuthalAngle(Float_t x, Float_t y, Float_t xc, Float_t yc)
	{
		Float_t fX=x-xc;
		Float_t fY=y-yc;
		Float_t fAngle;
		if(x == 0) fX=0.001;
		if(y == 0) fY=0.001;
		fAngle = atan(fY/fX);
		if (fX < 0) fAngle=fAngle+3.1414927;
		if(fAngle < 0) return fAngle+2*3.1415927;
		else return fAngle;
	}
	
void UserFunction::Swap(Int_t& x, Int_t& y)
        {
	    Int_t temp;
	    temp=x;
	    x=y;
	    y=temp;
	}
float UserFunction::Modulo(Float_t x, Float_t y)
        {
	    if(x < 0) return 2*3.14-fmod(-x,y);
	    else return fmod(x,y);
        }

string UserFunction::Stripper(string inname)
	{
		string outname;
		int i=0;
		//cout << "inname\t\t" << name << endl;
      		i=inname.find("]");
		outname=inname.erase(0,i+1);
		i=inname.find(".");
		outname=inname.erase(i)+".C";
		return outname;
	}

int UserFunction::CheckMakro(string filename)
	{
		const char *name=filename.c_str();
		
		ifstream fFile(name);
		if(!fFile) return 0;
		else return 1;		
	}

void UserFunction::ReconstructXYuv(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Float_t sum12_const, Float_t sum12width_fwhm, 
			   Float_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly)
        {
	  Bool_t bt1, bt2, bt3, bt4, btMCP;
	  Float_t u, v;
	  Float_t isum12, isum34, iw, iweight,iweightsum;

	  if(tdc1>test_tdc_min && tdc1<test_tdc_max)bt1=kTRUE;
	  else bt1=kFALSE;

	  if(tdc2>test_tdc_min && tdc2<test_tdc_max)bt2=kTRUE;
	  else bt2=kFALSE;

	  if(tdc3>test_tdc_min && tdc3<test_tdc_max)bt3=kTRUE;
	  else bt3=kFALSE;

	  if(tdc4>test_tdc_min && tdc4<test_tdc_max)bt4=kTRUE;
	  else bt4=kFALSE;

	  if(tdcMCP>test_tdcMCP_min && tdcMCP<test_tdcMCP_max)btMCP=kTRUE;
	  else btMCP=kFALSE;
	  
	  if(tdcMCP)
	    {
	      if((bt1 || bt2) && (bt3 || bt4))
		{
		  ////////////////////Method 1 ///////////////////////////
		  //		  if(!bt1)tdc1=sum12_const-tdc2+2*tdcMCP;
		  //		  if(!bt2)tdc2=sum12_const-tdc1+2*tdcMCP;			
		  //		  u=lscalex*((Float_t)(tdc1-tdc2));
		  //		  
		  //		  if(bt3)tdc3=sum34_const-tdc4+2*tdcMCP;		   
		  //		  if(!bt4) tdc4=sum34_const-tdc3+2*tdcMCP;    
		  //		  v=lscaley*((Float_t)(tdc3-tdc4));
		  ////////////////////Method 1 END ///////////////////////////

		  ////////////////////Method 2 ///////////////////////////
		  //		  if(!bt1 && bt2)u=lscalex*(Float_t)(2.0*tdcMCP-2.0*tdc2+sum12_const);
		  //		  else if(bt1 && !bt2)u=lscalex*(Float_t)(2.0*tdc1-2.0*tdcMCP-sum12_const);
		  //		  else if(bt1 && bt2)u=lscalex*(Float_t)(tdc1-tdc2);
		  //		  else u=0;
		  //
		  //		  if(!bt3 && bt4)v=lscaley*(Float_t)(2.0*tdcMCP-2.0*tdc4-sum34_const);
		  //		  else if(bt3 && !bt4)v=lscaley*(Float_t)(2.0*tdc3-2.0*tdcMCP-sum34_const);
		  //		  else if(bt3 && bt4)v=lscaley*(Float_t)(tdc3-tdc4);
		  //		  else v=0;
		  ////////////////////Method 2 END ///////////////////////////


		  ////////////////////Method 3 ///////////////////////////
		  iw=0.5*sum12width_fwhm/1.17741;
		  isum12=(Float_t)(sum12_const-sum12width_fwhm);	
		  iweightsum=0.0;
		  u=0.0;
		  do
		    {
		      iweight=exp(-pow((Float_t)(isum12-sum12_const),2)/(2.0*iw*iw));

		      if(!bt1 && bt2)u=u+iweight*lscalex*(Float_t)(2.0*tdcMCP-2.0*tdc2+isum12);
		      else if(bt1 && !bt2)u=u+iweight*lscalex*(Float_t)(2.0*tdc1-2.0*tdcMCP-isum12);
		      else if(bt1 && bt2)u=u+iweight*lscalex*(Float_t)(tdc1-tdc2);
		      else u=u+0.0;
		      iweightsum=iweightsum+iweight;
		      isum12=isum12+0.1*sum12width_fwhm;
		    }
		  while(isum12<=(sum12_const+sum12width_fwhm));
		  u=u/iweightsum;

		  iw=0.5*sum34width_fwhm/1.17741;
		  isum34=Float_t(sum34_const-sum34width_fwhm);	
		  iweightsum=0.0;
		  v=0.0;
		  do
		    {
		      iweight=exp(-pow((Float_t)(isum34-sum34_const),2)/(2.0*iw*iw));

		      if(!bt3 && bt4)v=v+iweight*lscaley*(Float_t)(2.0*tdcMCP-2.0*tdc4+isum34);
		      else if(bt3 && !bt4)v=v+iweight*lscaley*(Float_t)(2.0*tdc3-2.0*tdcMCP-isum34);
		      else if(bt3 && bt4)v=v+iweight*lscaley*(Float_t)(tdc3-tdc4);
		      else v=v+0.0;
		      iweightsum=iweightsum+iweight;
		      isum34=isum34+0.1*sum34width_fwhm;
		    }
		  while(isum34<=(sum34_const+sum34width_fwhm));
		  v=v/iweightsum;
		  ////////////////////Method 3 END ///////////////////////////


		  lx=u;
		  ly=(0.57735*u+1.1547*v);
		}
	      else {lx=0; ly=0;}
	    }
	  else {lx=0; ly=0;}
	}


void UserFunction::ReconstructXYuw(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Float_t sum12_const, Float_t sum12width_fwhm, 
			   Float_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly)
        {
	  Bool_t bt1, bt2, bt3, bt4, btMCP;
	  Float_t u, w;
	  Float_t isum12, isum34, iw, iweight,iweightsum;

	  if(tdc1>test_tdc_min && tdc1<test_tdc_max)bt1=kTRUE;
	  else bt1=kFALSE;

	  if(tdc2>test_tdc_min && tdc2<test_tdc_max)bt2=kTRUE;
	  else bt2=kFALSE;

	  if(tdc3>test_tdc_min && tdc3<test_tdc_max)bt3=kTRUE;
	  else bt3=kFALSE;

	  if(tdc4>test_tdc_min && tdc4<test_tdc_max)bt4=kTRUE;
	  else bt4=kFALSE;

	  if(tdcMCP>test_tdcMCP_min && tdcMCP<test_tdcMCP_max)btMCP=kTRUE;
	  else btMCP=kFALSE;
	  
	  if(tdcMCP)
	    {
	      if((bt1 || bt2) && (bt3 || bt4))
		{

		  ////////////////////Method 3 ///////////////////////////
		  iw=0.5*sum12width_fwhm/1.17741;
		  isum12=(Float_t)(sum12_const-sum12width_fwhm);	
		  iweightsum=0.0;
		  u=0.0;
		  do
		    {
		      iweight=exp(-pow((Float_t)(isum12-sum12_const),2)/(2.0*iw*iw));

		      if(!bt1 && bt2)u=u+iweight*lscalex*(Float_t)(2.0*tdcMCP-2.0*tdc2+isum12);
		      else if(bt1 && !bt2)u=u+iweight*lscalex*(Float_t)(2.0*tdc1-2.0*tdcMCP-isum12);
		      else if(bt1 && bt2)u=u+iweight*lscalex*(Float_t)(tdc1-tdc2);
		      else u=u+0.0;
		      iweightsum=iweightsum+iweight;
		      isum12=isum12+0.1*sum12width_fwhm;
		    }
		  while(isum12<=(sum12_const+sum12width_fwhm));
		  u=u/iweightsum;

		  iw=0.5*sum34width_fwhm/1.17741;
		  isum34=Float_t(sum34_const-sum34width_fwhm);	
		  iweightsum=0.0;
		  w=0.0;
		  do
		    {
		      iweight=exp(-pow((Float_t)(isum34-sum34_const),2)/(2.0*iw*iw));

		      if(!bt3 && bt4)w=w+iweight*lscaley*(Float_t)(2.0*tdcMCP-2.0*tdc4+isum34);
		      else if(bt3 && !bt4)w=w+iweight*lscaley*(Float_t)(2.0*tdc3-2.0*tdcMCP-isum34);
		      else if(bt3 && bt4)w=w+iweight*lscaley*(Float_t)(tdc3-tdc4);
		      else w=w+0.0;
		      iweightsum=iweightsum+iweight;
		      isum34=isum34+0.1*sum34width_fwhm;
		    }
		  while(isum34<=(sum34_const+sum34width_fwhm));
		  w=w/iweightsum+lshift;
		  ////////////////////Method 3 END ///////////////////////////


		  lx=u;
		  ly=(-0.57735*u+1.1547*w);
		}
	      else {lx=0; ly=0;}
	    }
	  else {lx=0; ly=0;}
	}


void UserFunction::ReconstructXYvw(Int_t tdc1, Int_t tdc2, Int_t tdc3, Int_t tdc4, 
			   Int_t tdcMCP, Float_t sum12_const, Float_t sum12width_fwhm, 
			   Float_t sum34_const, Float_t sum34width_fwhm, 
			   Int_t test_tdc_min, Int_t test_tdc_max, Int_t test_tdcMCP_min, 
			   Int_t test_tdcMCP_max, Float_t lscalex, Float_t lscaley, 
			   Float_t lshift, Float_t& lx, Float_t& ly)
        {
	  Bool_t bt1, bt2, bt3, bt4, btMCP;
	  Float_t v, w;
	  Float_t isum12, isum34, iw, iweight,iweightsum;

	  if(tdc1>test_tdc_min && tdc1<test_tdc_max)bt1=kTRUE;
	  else bt1=kFALSE;

	  if(tdc2>test_tdc_min && tdc2<test_tdc_max)bt2=kTRUE;
	  else bt2=kFALSE;

	  if(tdc3>test_tdc_min && tdc3<test_tdc_max)bt3=kTRUE;
	  else bt3=kFALSE;

	  if(tdc4>test_tdc_min && tdc4<test_tdc_max)bt4=kTRUE;
	  else bt4=kFALSE;

	  if(tdcMCP>test_tdcMCP_min && tdcMCP<test_tdcMCP_max)btMCP=kTRUE;
	  else btMCP=kFALSE;
	  
	  if(tdcMCP)
	    {
	      if((bt1 || bt2) && (bt3 || bt4))
		{

		  ////////////////////Method 3 ///////////////////////////
		  iw=0.5*sum12width_fwhm/1.17741;
		  isum12=(Float_t)(sum12_const-sum12width_fwhm);	
		  iweightsum=0.0;
		  v=0.0;
		  do
		    {
		      iweight=exp(-pow((Float_t)(isum12-sum12_const),2)/(2.0*iw*iw));

		      if(!bt1 && bt2)v=v+iweight*lscalex*(Float_t)(2.0*tdcMCP-2.0*tdc2+isum12);
		      else if(bt1 && !bt2)v=v+iweight*lscalex*(Float_t)(2.0*tdc1-2.0*tdcMCP-isum12);
		      else if(bt1 && bt2)v=v+iweight*lscalex*(Float_t)(tdc1-tdc2);
		      else v=v+0.0;
		      iweightsum=iweightsum+iweight;
		      isum12=isum12+0.1*sum12width_fwhm;
		    }
		  while(isum12<=(sum12_const+sum12width_fwhm));
		  v=v/iweightsum;

		  iw=0.5*sum34width_fwhm/1.17741;
		  isum34=Float_t(sum34_const-sum34width_fwhm);	
		  iweightsum=0.0;
		  w=0.0;
		  do
		    {
		      iweight=exp(-pow((Float_t)(isum34-sum34_const),2)/(2.0*iw*iw));

		      if(!bt3 && bt4)w=w+iweight*lscaley*(Float_t)(2.0*tdcMCP-2.0*tdc4+isum34);
		      else if(bt3 && !bt4)w=w+iweight*lscaley*(Float_t)(2.0*tdc3-2.0*tdcMCP-isum34);
		      else if(bt3 && bt4)w=w+iweight*lscaley*(Float_t)(tdc3-tdc4);
		      else w=w+0.0;
		      iweightsum=iweightsum+iweight;
		      isum34=isum34+0.1*sum34width_fwhm;
		    }
		  while(isum34<=(sum34_const+sum34width_fwhm));
		  w=w/iweightsum+lshift;
		  ////////////////////Method 3 END ///////////////////////////


		  lx=-v+w;
		  ly=(0.57735*v+0.57735*w);
		}
	      else {lx=0; ly=0;}
	    }
	  else {lx=0; ly=0;}
	}


void UserFunction::GetXYwithUVWlayer(Float_t xuv, Float_t yuv, Float_t xuw, Float_t yuw,
				     Float_t xvw, Float_t yvw, Float_t& x, Float_t& y,
				     Float_t distancemax)
                   {
		     Bool_t btuv, btuw, btvw;
		     Float_t d12, d13, d23;
		     Float_t x12, y12, x13, y13, x23, y23;
		     Bool_t b12, b13, b23;
		     if(fabs(xuv)>0 || fabs(yuv)>0)btuv=kTRUE;
		     else btuv=kFALSE;
		     if(fabs(xuw)>0 || fabs(yuw)>0)btuw=kTRUE;
		     else btuw=kFALSE;
     		     if(fabs(xvw)>0 || fabs(yvw)>0)btvw=kTRUE;
		     else btvw=kFALSE;

		     if(btuv && btuw && btvw)
		       {
			 d12=sqrt(pow(xuv-xuw,2)+pow(yuv-yuw,2));
			 if(d12<distancemax){x=x12=0.5*(xuv+xuw);y=y12=0.5*(yuv+yuw);b12=kTRUE;}
			 else {b12=kFALSE;}

			 d13=sqrt(pow(xuv-xvw,2)+pow(yuv-yvw,2));
			 if(d13<distancemax)
			   {
			     x13=0.5*(xuv+xvw);y13=0.5*(yuv+yvw);b13=kTRUE;
			     if(b12)
			       {
				 x=0.5*(x12+x13);
				 y=0.5*(y12+y13);
			       }
			     else {x=x13; y=y13;}
			   }
			 else {b13=kFALSE;}

			 d23=sqrt(pow(xuw-xvw,2)+pow(yuw-yvw,2));
			 if(d23<distancemax)
			   {
			     x23=0.5*(xuw+xvw);y23=0.5*(yuw+yvw);b23=kTRUE;
			     if(b12 || b13)
			       {
				 x=0.5*(x+x23);
				 y=0.5*(y+y23);
			       }
			     else {x=x23;y=y23;}
			   }
			 else {b23=kFALSE;}		 
			 
			 if(!b12 && !b13 && !b23)
			   {
			     x=xuv;
			     y=yuv;
			   }

		       }
		     else {x=0; y=0;}
		   }
		   

TString UserFunction::MakeName(const char* name, const char* folder)
{
	if ((folder!=0) && (strlen(folder)==0)) folder = 0;
  	TString fullname;
  	if (folder) {
    		fullname=folder;
    		fullname+="/";
  	}
  	return (fullname+name);
}

