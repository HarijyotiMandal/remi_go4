#ifndef __IncludeFunction__
#define __IncludeFunction__

#define DEFAULT_NBINS 100
#define DEFAULT_LOWER 0.
#define DEFAULT_UPPER 1.

#include "ConfigFile.h"

#include "TGo4PolyCond.h"
#include "TGo4CondArray.h"
#include "TGo4WinCond.h"
#include "TGo4Parameter.h"
#include "TGo4Picture.h"

#include "TGo4Analysis.h"

#include "TH1.h"
#include "TH2.h"
#include "TString.h"
#include "TObject.h"
#include "TMath.h"
#include "Riostream.h"

#include <vector>

//using namespace std;

/**
 * \brief Provides a set of useful functions for the analysis. 
 * 
 * Should be extended by other classes to use the functions
 * 
 * For use as a initialised object use UserFunction
 */
class TRemiIncludeFunctions 
{
	public:
		TRemiIncludeFunctions();
		TRemiIncludeFunctions(const char* config_name);
		~TRemiIncludeFunctions();
	
	protected:
		TGo4WinCond* MakeWinCon(TString name, TString title, Double_t left, Double_t right, TString histo_name, TString folder = "");
	
		TGo4PolyCond* MakePolyCon(TString name, TString title, Int_t points, Double_t* xvalues, Double_t* yvalues, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakeWinConArray(TString name, Int_t elements, Double_t* lowvalues, Double_t* highvalues, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakeIncWinCondArray(TString name, Int_t elements, Double_t* values, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakePolyConArray(TString name, Int_t elements, TCutG* cut, TString histo_name, TString folder = "");
		
		TGo4Picture* MakePicture(TString name, TString title, TString folder="", Int_t numY=1, Int_t numX=1);
		
		void AddHistToPicture(TH1* hist, TGo4Picture* picture, Int_t posY=0, Int_t posX=0);
		
		void AddCondToPicture(TGo4Condition* cond, TGo4Picture* picture, Int_t posY=0, Int_t posX=0);
		
		/**
		 * \brief Fill & Go function to easily make and fill general one-dimensional histograms with equidistant bins
		 * \tparam HistoType has to be extended class of TH1
		 * \param value Value to fill into the histogram
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins to create 
		 * \param xlow Lower boundary of first bin (included)
		 * \param xup Upper boundary of last bin (excluded)
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 *
		 * Can be used to fill data into a histogram without building an object for it. Uses the internal name to check if a histogram exists or not. If the histogram is not existing (Usually the case if you call this function for a histogram the first time), a new histogram object will be created and safed internally.
		 * 
		 * This function only creates histograms with \p nbinsx equidistant bins between \p xlow and \p xup.
		 * 
		 * Example how to create a pointer to a histogram of class \c TH1I using this function:
		 * \code
		 * FillToHist<TH1I> (myvalue, "myname", "mytitle", 10, 0, 10, "myfolder", "xaxis");
		 * \endcode
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				void FillToHist (Double_t value, const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "", TString xtitle = "", TString ytitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
			if (!histo) 
			{
				if (title != 0) 
					histo = new HistoType(name, title, nbinsx, xlow, xup);
				else 
					histo = new HistoType(name, TString(name) + " histogram", nbinsx, xlow, xup);
				AddHistogram (histo, folder, xtitle, ytitle);
				fHistoStore.push_back(histo);
			}
			histo->Fill(value);
		}

		
		/**
		 * \brief Fill & Go function to easily make and fill general one-dimensional histograms with equidistant bins using input from config file
		 * \tparam HistoType has to be extended class of TH1
		 * \param value Value to fill into the histogram
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param field_nbinsx name of ConfigFile field that contains No. of bins to create 
		 * \param field_xlow name of ConfigFile field that contains Lower boundary of first bin (included)
		 * \param field_xup name of ConfigFile field that contains Upper boundary of last bin (excluded)
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 *
		 * Can be used to fill data into a histogram without building an object for it. Uses the internal name to check if a histogram exists or not. If the histogram is not existing (Usually the case if you call this function for a histogram the first time), a new histogram object will be created and safed internally.
		 * 
		 * This function only creates histograms with N equidistant bins between XLOW and XUP where the actual values are set in the config file fields defined by \p field_nbinsx , \p field_xlow and \p field_xup , respectively.
		 * 
		 * Example how to create a pointer to a histogram of class \c TH1I using this function:
		 * \code
		 * FillToHist<TH1I> (myvalue, "myname", "mytitle", "hist_bins", "hist_min", "hist_max", "myfolder", "xaxis");
		 * \endcode
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				void FillToHist (Double_t value, const char* name, const char* title, const char* field_nbinsx, const char* field_xlow, const char* field_xup, TString folder = "", TString xtitle = "", TString ytitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
			if (!histo) 
			{
				Int_t nbinsx = fConfigFile->read<Int_t>(field_nbinsx, DEFAULT_NBINS);
				Double_t xlow = fConfigFile->read<Double_t>(field_xlow, DEFAULT_LOWER);
				Double_t xup = fConfigFile->read<Double_t>(field_xup, DEFAULT_UPPER);
				if (title != 0) 
					histo = new HistoType(name, title, nbinsx, xlow, xup);
				else 
					histo = new HistoType(name, TString(name) + " histogram", nbinsx, xlow, xup);
				AddHistogram (histo, folder, xtitle, ytitle);
				fHistoStore.push_back(histo);
			}
			histo->Fill(value);
		}

		
		/**
		 * \brief Fill & Go function to easily fill and make general two-dimensional histograms with equidistant bins
		 * \tparam HistoType has to be extended class of TH2
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins along \c x axis
		 * \param xlow Lower boundary of first \c x bin (included)
		 * \param xup Upper boundary of last \c x bin (excluded)
		 * \param nbinsy No. of bins along \c y axis
		 * \param ylow Lower boundary of first \c y bin (included)
		 * \param yup Upper boundary of last \c y bin (excluded)
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \param ytitle (optional) Title for the Z axis
		 * 
		 * Can be used to fill data into a histogram without building an object for it. Uses the internal name to check if a histogram exists or not. If the histogram is not existing (Usually the case if you call this function for a histogram the first time), a new histogram object will be created and safed internally.
		 * 
		 * This function only creates histograms with equidistant bins both in \c x and \c y direction.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				void FillToHist (Double_t xvalue, Double_t yvalue, const char* name, const char* title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
			if (!histo) 
			{
				if (title != 0) 
					histo = new HistoType (name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
				else 
					histo = new HistoType (name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
				AddHistogram (histo, folder, xtitle, ytitle, ztitle);
				fHistoStore.push_back(histo);
			}
			histo->Fill(xvalue, yvalue);
		}
		
		
		/**
		 * \brief Fill & Go function to easily fill and make general two-dimensional histograms with equidistant bins using input from config file
		 * \tparam HistoType has to be extended class of TH2
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param field_nbinsx name of ConfigFile field that contains No. of bins along \c x axis 
		 * \param field_xlow name of ConfigFile field that contains Lower boundary of first \c x bin (included)
		 * \param field_xup name of ConfigFile field that contains Upper boundary of last \c x bin (excluded)
		 * \param field_nbinsy name of ConfigFile field that contains No. of bins along \c y axis 
		 * \param field_ylow name of ConfigFile field that contains Lower boundary of first \c y bin (included)
		 * \param field_yup name of ConfigFile field that contains Upper boundary of last \c y bin (excluded)
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \param ytitle (optional) Title for the Z axis
		 * 
		 * Can be used to fill data into a histogram without building an object for it. Uses the internal name to check if a histogram exists or not. If the histogram is not existing (Usually the case if you call this function for a histogram the first time), a new histogram object will be created and safed internally.
		 * 
		 * This function only creates histograms with equidistant bins both in \c x and \c y direction.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				void FillToHist (Double_t xvalue, Double_t yvalue, const char* name, const char* title, const char* field_nbinsx, const char* field_xlow, const char* field_xup, const char* field_nbinsy, const char* field_ylow, const char* field_yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
			if (!histo) 
			{
				Int_t nbinsx = fConfigFile->read<Int_t>(field_nbinsx, DEFAULT_NBINS);
				Double_t xlow = fConfigFile->read<Double_t>(field_xlow, DEFAULT_LOWER);
				Double_t xup = fConfigFile->read<Double_t>(field_xup, DEFAULT_UPPER);
				Int_t nbinsy = fConfigFile->read<Int_t>(field_nbinsy, DEFAULT_NBINS);
				Double_t ylow = fConfigFile->read<Double_t>(field_ylow, DEFAULT_LOWER);
				Double_t yup = fConfigFile->read<Double_t>(field_yup, DEFAULT_UPPER);
				if (title != 0) 
					histo = new HistoType (name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
				else 
					histo = new HistoType (name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
				AddHistogram (histo, folder, xtitle, ytitle, ztitle);
				fHistoStore.push_back(histo);
			}
			histo->Fill(xvalue, yvalue);
		}
		
		
		/**
		 * \brief Function to make general one-dimensional histograms with equidistant bins
		 * \param HistoType has to be extended class of TH1
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins to create 
		 * \param xlow Lower boundary of first bin (included)
		 * \param xup Upper boundary of last bin (excluded)
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		 * 
		 * This function only creates histograms with \p nbinsx equidistant bins between \p xlow and \p xup.
		 * 
		 * Example how to create a pointer to a histogram of class \c TH1I using this function:
		 * \code
		 * myHistogram = MakeH1<TH1I> ("myname", "mytitle", 10, 0, 10, "myfolder", "xaxis");
		 * \endcode
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeH1 (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "", TString xtitle = "", TString ytitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			if (title.Length() != 0) 
				histo = new HistoType(name, title, nbinsx, xlow, xup);
			else 
				histo = new HistoType(name, TString(name) + " histogram", nbinsx, xlow, xup);
			AddHistogram (histo, folder, xtitle, ytitle);
			return histo;
		}
		
		/**
		 * \brief Function to make general one-dimensional histograms with variable bin sizes
		 * \param HistoType has to be extended class of TH1
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins to create 
		 * \param borders Array with \p nbinsx <tt>+ 1</tt> elements containing the lower boundaries (included) of all bins and the (excluded) upper boundary of the last bin
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeH1 (TString name, TString title, Int_t nbinsx, Double_t* borders, TString folder = "", TString xtitle = "", TString ytitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			if (title.Length() != 0) 
				histo = new HistoType(name, title, nbinsx, borders);
			else 
				histo = new HistoType(name, TString(name) + " histogram", nbinsx, borders);
			AddHistogram (histo, folder, xtitle, ytitle);
			return histo;
		}
		
		/**
		 * \brief Function to make one-dimensional histograms with sinusodial binning
		 * \param HistoType has to be extended class of TH1
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins to create 
		 * \param xlow Lower boundary of first bin in degrees (included) Minimum: 0
		 * \param xup Upper boundary of last bin in degrees (excluded) Maximum: 180
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		 * 
		 * Filling this histogram with the distribution \f$\sin(x)\f$ will look like a uniform distribution. This is especially useful if you want to plot the \f$\theta\f$-angle of a std::vector in spherical coordinates with collecting equal parts of the solid angle into each bin.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeSinusodialH1 (TString name, TString title, Int_t nbinsx, Float_t xlow, Float_t xup, TString folder = "", TString xtitle = "", TString ytitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			Float_t borders[nbinsx+1];
			Float_t cxlow = TMath::Cos(TMath::DegToRad() * xlow);
			Float_t cxup = TMath::Cos(TMath::DegToRad() * xup);
			for (Int_t i=0; i<nbinsx+1; i++)
				borders[i] = xlow + TMath::RadToDeg() * TMath::ACos( cxlow - i * (cxlow - cxup) / nbinsx );
			if (title.Length() != 0) 
				histo = new HistoType(name, title, nbinsx, borders);
			else 
				histo = new HistoType(name, TString(name) + " histogram", nbinsx, borders);
			AddHistogram (histo, folder, xtitle, ytitle);
			return histo;
		}
		
		/**
		 * \brief Function to make general two-dimensional histograms with equidistant bins
		 * \param HistoType has to be extended class of TH2
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins along \c x axis
		 * \param xlow Lower boundary of first \c x bin (included)
		 * \param xup Upper boundary of last \c x bin (excluded)
		 * \param nbinsy No. of bins along \c y axis
		 * \param ylow Lower boundary of first \c y bin (included)
		 * \param yup Upper boundary of last \c y bin (excluded)
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \param ytitle (optional) Title for the Z axis
		 * \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		 * 
		 * This function only creates histograms with equidistant bins both in \c x and \c y direction.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeH2 (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			if (title.Length() != 0) 
				histo = new HistoType (name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
			else 
				histo = new HistoType (name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
			AddHistogram (histo, folder, xtitle, ytitle, ztitle);
			return histo;
		}
		
		/**
		 * \brief Function to make two-dimensional histograms with spherical binning
		 * \param HistoType has to be extended class of TH2
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins along \c x axis
		 * \param xlow Lower boundary of first bin in degrees (included) Minimum: 0
		 * \param xup Upper boundary of last bin in degrees (excluded) Maximum: 180
		 * \param nbinsy No. of bins along \c y axis
		 * \param ylow Lower boundary of first \c y bin (included)
		 * \param yup Upper boundary of last \c y bin (excluded)
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \param ytitle (optional) Title for the Z axis
		 * \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		 * 
		 * This function was made to create spherical histograms depending on the two angles \f$ \theta \f$ (the x-axis of the histogram) and \f$ \phi \f$ (the y-axis of the histogram). Filling this histogram with isotropically distributed points on the unit sphere will create a uniform distribution.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeSphericalH2 (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			Double_t borders[nbinsx+1];
			Double_t cxlow = TMath::Cos(TMath::DegToRad() * xlow);
			Double_t cxup = TMath::Cos(TMath::DegToRad() * xup);
			for (Int_t i=0; i<nbinsx+1; i++)
				borders[i] = xlow + TMath::RadToDeg() * TMath::ACos( cxlow - i * (cxlow - cxup) / nbinsx );
			if (title.Length() != 0) 
				histo = new HistoType (name, title, nbinsx, borders, nbinsy, ylow, yup);
			else 
				histo = new HistoType (name, TString(name) + " histogram", nbinsx, borders, nbinsy, ylow, yup);
			if (xtitle.Length() == 0)
				xtitle = "Theta";
			if (ytitle.Length() == 0)
				ytitle = "Phi";
			AddHistogram (histo, folder, xtitle, ytitle, ztitle);
			return histo;
		}
		
		/**
		 * \brief Function to make two-dimensional smoothed histograms with spherical binning
		 * \param HistoType has to be extended class of TH2
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins along \c x axis
		 * \param xlow Lower boundary of first bin in degrees (included) Minimum: 0
		 * \param xup Upper boundary of last bin in degrees (excluded) Maximum: 180
		 * \param nbinsy No. of bins along \c y axis
		 * \param ylow Lower boundary of first \c y bin (included)
		 * \param yup Upper boundary of last \c y bin (excluded)
		 * \param nsmooth (optional) Degree of smoothing
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \param ytitle (optional) Title for the Z axis
		 * \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		 * 
		 * This function was made to create spherical histograms depending on the two angles \f$ \theta \f$ (the x-axis of the histogram) and \f$ \phi \f$ (the y-axis of the histogram). Filling this histogram with isotropically distributed points on the unit sphere will create a uniform distribution.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeSphericalH2smooth (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, Int_t nsmooth=0, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			TString fullname = MakeName(name, folder);
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(fullname));
			if (histo) 
				return histo;
			Int_t nbinsxs = nbinsx * (2*nsmooth+1);
			Double_t borders[nbinsxs+1];
			Double_t cxlow = TMath::Cos(TMath::DegToRad() * xlow);
			Double_t cxup = TMath::Cos(TMath::DegToRad() * xup);
			for (Int_t i=0; i<nbinsxs+1; i++)
				borders[i] = xlow + TMath::RadToDeg() * TMath::ACos( cxlow - i * (cxlow - cxup) / nbinsxs );
			if (title.Length() != 0) 
				histo = new HistoType (name, title, nbinsx, borders, nbinsy, ylow, yup, nsmooth, kFALSE, kTRUE);
			else 
				histo = new HistoType (name, TString(name) + " histogram", nbinsx, borders, nbinsy, ylow, yup, nsmooth, kFALSE, kTRUE);
			if (histo)
			{
				if (xtitle.Length() == 0)
					xtitle = "Theta";
				if (ytitle.Length() == 0)
					ytitle = "Phi";
				AddHistogram (dynamic_cast<TH1*>(histo), folder, xtitle, ytitle, ztitle);
				return histo;
			}
			else return 0;
		}
		
		/**
		 * \brief Function to make parameter
		 * \param ParameterType has to be extended class of TGo4Parameter
		 * \param name Internal name of the parameter object in the object browser
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \return Pointer to the desired object. If a parameter object satisfying \p ParameterType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new parameter object is created.
		 * 
		 * Example how to create a pointer to a parameter object of class \c TMyParameter using this function:
		 * \code
		 * myParameter = MakeParam<TMyParameter> ("myname", "myfolder");
		 * \endcode
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class ParameterType> 
				ParameterType* MakeParam(TString name, TString folder = "")
		{
			TString fullname= MakeName(name, folder);
			ParameterType* parameter = dynamic_cast<ParameterType*> (TGo4Analysis::Instance()->GetParameter(fullname));
			if (!parameter)
			{
				parameter = new ParameterType(name);
				if (folder.Length()!=0)
					TGo4Analysis::Instance()->AddParameter(parameter, folder);
				else
					TGo4Analysis::Instance()->AddParameter(parameter);
			}
			return parameter;
		}
	
	private:
		TString MakeName(TString name, TString folder = "");

		void AddHistogram (TH1* histo, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "");
		void AddCondition (TGo4Condition* cond, TString folder);
		
		std::vector<TH1*> fHistoStore; ///< Dynamic array to store histograms created with Fill & Go functions
		ConfigFile* fConfigFile;	///< Config file object for this object
	};
	
	

#endif
