#include "Riostream.h"
using namespace std;


#include <math.h>
#include "UserFunction.h"
#include "TH1.h"
#include "TH2.h"
#include "TGo4WinCond.h"

#include "TMath.h"






UserFunction::UserFunction()
	{
	}

UserFunction::~UserFunction()
{
		cout << "User functions: Delete" << endl;
}


TH1I* UserFunction::MakeH1I( const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, const char* folder)
{
	if ((folder!=0) && (strlen(folder)==0)) folder = 0;
	TString fullname;
	if (folder) {
		fullname=folder;
		fullname+="/";
	}
	fullname+=name;
	TH1I* histo = dynamic_cast<TH1I*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH1I(name, title, nbinsx, xlow, xup);
	else histo = new TH1I(name, TString(name) + " histogram", nbinsx, xlow, xup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}


TH1D* UserFunction::MakeH1D(const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, const char* folder)
{
	if ((folder!=0) && (strlen(folder)==0)) folder = 0;
	TString fullname;
	if (folder) {
		fullname=folder;
		fullname+="/";
	}
	fullname+=name;
	TH1D* histo = dynamic_cast<TH1D*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH1D(name, title, nbinsx, xlow, xup);
	else histo = new TH1D(name, TString(name) + " histogram", nbinsx, xlow, xup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

//***********************************************************
TH2I* UserFunction::MakeH2I(const char* name, const char* title, Int_t nbinsx,Double_t xlow,Double_t xup,
		Int_t nbinsy,Double_t ylow,Double_t yup, const char* folder)
{ 
	if ((folder!=0) && (strlen(folder)==0)) folder = 0;
	TString fullname;
	if (folder) {
		fullname=folder;
		fullname+="/";
	}
	fullname+=name;
	TH2I* histo = dynamic_cast<TH2I*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH2I(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
	else histo = new TH2I(name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}
//***********************************************************
TH2D* UserFunction::MakeH2D(const char* name, const char* title, Int_t nbinsx,Double_t xlow,Double_t xup,
			    Int_t nbinsy,Double_t ylow,Double_t yup, const char* folder)
{ 
	if ((folder!=0) && (strlen(folder)==0)) folder = 0;
	TString fullname;
	if (folder) {
		fullname=folder;
		fullname+="/";
	}
	fullname+=name;
	TH2D* histo = dynamic_cast<TH2D*> (TGo4Analysis::Instance()->GetHistogram(fullname));
	if (histo) return histo;
	if (title!=0) histo = new TH2D(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
	else histo = new TH2D(name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
	TGo4Analysis::Instance()->AddHistogram(histo, folder);
	return histo;
}

				
TGo4WinCond* UserFunction::MakeWinCond(const char* name, const char* title, Double_t left, Double_t right,const char* folder) 
{
	if ((folder!=0) && (strlen(folder)==0)) folder = 0;
  	TString fullname;
  	if (folder) {
    		fullname=folder;
    		fullname+="/";
  	}
  	fullname+=name;
  	TGo4WinCond* wincond = dynamic_cast<TGo4WinCond*> (TGo4Analysis::Instance()->GetAnalysisCondition(fullname));
  	if (wincond) return wincond;
  	if (title!=0) wincond = new TGo4WinCond((Text_t*)name, (Text_t*)title); 
  	else { 
    		TString stitle(name);
    		stitle += " window condition";
    		wincond = new TGo4WinCond((Text_t*)name, (Text_t*) stitle.Data());
  	}
  	wincond->SetValues(left, right);
  	wincond->Enable();
  	TGo4Analysis::Instance()->AddAnalysisCondition(wincond, folder);
  	return wincond;
}


void UserFunction::RotateXY(Double_t xc, Double_t yc, Double_t angle,Double_t& x, Double_t& y)
{
	Float_t fXc= (Float_t)xc;
	Float_t fYc= (Float_t)yc;
	Float_t fAngle= (Float_t)angle * TMath::Pi()/180.0;
	Float_t temp=x;
	x=cos(fAngle)*(temp-fXc) - sin(fAngle)*(y-fYc) + fXc;
	y=sin(fAngle)*(temp-fXc) + cos(fAngle)*(y-fYc) + fYc;
}

void UserFunction::cart2pol(Double_t x, Double_t y, Double_t& r, Double_t& phi)
{
	r=sqrt(pow(x,2)+pow(y,2));
	phi=atan2( y, x); // phi is out of [-pi,pi] and 0 in x-direction
}

void UserFunction::cart2sphere(Double_t x, Double_t y, Double_t z, Double_t& r, Double_t& theta, Double_t& phi)
{
	r=sqrt(pow(x,2)+pow(y,2)+pow(z,2));
	theta=atan(z/sqrt(pow(x,2)+pow(y,2)));// polar angle out of [-pi/2,pi/2] (0 for the direction perpendicular to z axis)
	phi=atan2( y, x);// azimuthal angle out of [-pi,pi] (0 for x-direction)
}

Bool_t UserFunction::Combinadic(Int_t n, Int_t k, Int_t i, Int_t* combi)
{
	Int_t c[k];
	Int_t dual=BinCoeff(n, k)-i-1;
	Int_t l, m;
	
	if(i>(BinCoeff(n,k)-1) || i<0 || k>n ) return kFALSE;
	m=n;
	for(l=0; l<k; l++)
	{
		c[l]=-1;
		do
		{
			m--;
			if( BinCoeff(m, k-l) <= dual )
			{
				c[l]=m;
				dual=dual-BinCoeff(m, k-l);
			}
		}
		while(m>=0 && c[l]==-1 && dual>=0);
			
		if( l==k-1 && dual!=0){
			return kFALSE;
		}
		combi[l]=n-1-c[l];
	}

	return kTRUE;
}

Int_t UserFunction::BinCoeff(Int_t n, Int_t k)
{
	if (n < 0 || k < 0)
		return -1; 
	if (n < k)
		return 0;  // special case
	if (n == k)
		return 1;

	Int_t delta, iMax;

	if (k < n-k) // ex: Choose(100,3)
	{
		delta = n-k;
		iMax = k;
	}
	else         // ex: Choose(100,97)
	{
		delta = k;
		iMax = n-k;
	}

	Int_t ans = delta + 1;

	for (Int_t i = 2; i <= iMax; ++i)
	{
		ans = (ans * (delta + i)) / i; 
	}

	return ans;
}
