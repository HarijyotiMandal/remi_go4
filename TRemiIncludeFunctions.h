//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		Base class for all event processing classes
//		Contains many functions useful in handling of histograms, parameters, conditions and more
//----------------------------------------------------------------

#ifndef __IncludeFunction__
#define __IncludeFunction__

#define DEFAULT_NBINS 100
#define DEFAULT_LOWER 0.
#define DEFAULT_UPPER 1.

#include "TRemiBasicParameter.h"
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
		TRemiBasicParameter* MakeBasicParam(TString name, TString title, TString folder="") const;
		
		Double_t UseBasicParamValue(TString name, TString title, TString folder="");
		
		TGo4WinCond* MakeWinCon(TString name, TString title, Double_t left, Double_t right, TString histo_name, TString folder = "");
	
		TGo4PolyCond* MakePolyCon(TString name, TString title, Int_t points, Double_t* xvalues, Double_t* yvalues, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakeWinConArray(TString name, Int_t elements, Double_t* lowvalues, Double_t* highvalues, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakeIncWinCondArray(TString name, Int_t elements, Double_t* values, TString histo_name, TString folder = "");
	
		TGo4CondArray* MakePolyConArray(TString name, Int_t elements, TCutG* cut, TString histo_name, TString folder = "");
		
		TGo4Picture* MakePicture(TString name, TString title, TString folder="", Int_t numY=1, Int_t numX=1);
		
		void AddHistToPicture(TH1* hist, TGo4Picture* picture, Int_t posY=0, Int_t posX=0);
		
		void AddCondToPicture(TGo4Condition* cond, TGo4Picture* picture, Int_t posY=0, Int_t posX=0);
		
		void FillTo1DHist (Double_t value, TString name, TString, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "", TString xtitle = "", TString ytitle = "");
		
		void FillTo1DHist (Double_t value, TString name, TString title, TString field_nbinsx, TString field_xlow, TString field_xup, TString folder = "", TString xtitle = "", TString ytitle = "");
		
		void FillToWeighted1DHist (Double_t value, Double_t weight, TString name, TString, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "", TString xtitle = "", TString ytitle = "");
		
		void FillToWeighted1DHist (Double_t value, Double_t weight, TString name, TString title, TString field_nbinsx, TString field_xlow, TString field_xup, TString folder = "", TString xtitle = "", TString ytitle = "");
		
		void FillTo2DHist (Double_t xvalue, Double_t yvalue, TString name, TString, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "");
		
		void FillTo2DHist (Double_t xvalue, Double_t yvalue, TString name, TString title, TString field_nbinsx, TString field_xlow, TString field_xup, TString field_nbinsy, TString field_ylow, TString field_yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "");
		
		void FillToWeighted2DHist (Double_t xvalue, Double_t yvalue, Double_t weight, TString name, TString, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "");
		
		void FillToWeighted2DHist (Double_t xvalue, Double_t yvalue, Double_t weight, TString name, TString title, TString field_nbinsx, TString field_xlow, TString field_xup, TString field_nbinsy, TString field_ylow, TString field_yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "");
		
		
		// Implementation of protected inline functions
		
		/**
		 * \brief Function to make general one-dimensional histograms with equidistant bins
		 * \tparam HistoType has to be extended class of TH1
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
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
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
		* \brief Function to make general one-dimensional histograms with equidistant bins using input from a config file
		* \tparam HistoType has to be extended class of TH1
		* \param name Internal name of the histogram in the object browser
		* \param title Long title for the histogram
		* \param field_nbinsx name of ConfigFile field that contains No. of bins to create 
		* \param field_xlow name of ConfigFile field that contains Lower boundary of first bin (included)
		* \param field_xup name of ConfigFile field that contains Upper boundary of last bin (excluded)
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
		HistoType* MakeH1 (TString name, TString title, TString field_nbinsx, TString field_xlow, TString field_xup, TString folder = "", TString xtitle = "", TString ytitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
			if (histo) 
				return histo;
			Int_t nbinsx;
			Double_t xlow, xup;
			if (fConfigFile)
			{
				nbinsx = fConfigFile->read<Int_t>(field_nbinsx.Data(), DEFAULT_NBINS);
				xlow = fConfigFile->read<Double_t>(field_xlow.Data(), DEFAULT_LOWER);
				xup = fConfigFile->read<Double_t>(field_xup.Data(), DEFAULT_UPPER);
			}
			else
			{
				cout << __FILE__ << ": Not initialised for internal Config file use" << endl;
				nbinsx = DEFAULT_NBINS;
				xlow = DEFAULT_LOWER;
				xup = DEFAULT_UPPER;
			}
			if (title.Length() != 0) 
				histo = new HistoType(name, title, nbinsx, xlow, xup);
			else 
				histo = new HistoType(name, TString(name) + " histogram", nbinsx, xlow, xup);
			AddHistogram (histo, folder, xtitle, ytitle);
			return histo;
		}
		
		/**
		 * \brief Function to make general one-dimensional histograms with variable bin sizes
		 * \tparam HistoType has to be extended class of TH1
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
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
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
		 * \tparam HistoType has to be extended class of TH1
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
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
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
		* \param ztitle (optional) Title for the Z axis
		* \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		* 
		* This function only creates histograms with equidistant bins both in \c x and \c y direction.
		* 
		* This had to be implemented inline, because it is a template function.
		*/
		template <class HistoType>
		HistoType* MakeH2 (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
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
		* \brief Function to make general two-dimensional histograms with equidistant bins using input from input file
		* \tparam HistoType has to be extended class of TH2
		* \param name Internal name of the histogram in the object browser
		* \param title Long title for the histogram
		* \param field_nbinsx Name of ConfigFile filed that contains No. of bins along \c x axis
		* \param field_xlow Name of ConfigFile filed that contains Lower boundary of first \c x bin (included)
		* \param field_xup Name of ConfigFile filed that contains Upper boundary of last \c x bin (excluded)
		* \param field_nbinsy Name of ConfigFile filed that contains No. of bins along \c y axis
		* \param field_ylow Name of ConfigFile filed that contains Lower boundary of first \c y bin (included)
		* \param field_yup Name of ConfigFile filed that contains Upper boundary of last \c y bin (excluded)
		* \param folder (optional) Internal path in the object browser were to add this histogram
		* \param xtitle (optional) Title for the X axis
		* \param ytitle (optional) Title for the Y axis
		* \param ztitle (optional) Title for the Z axis
		* \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		* 
		* This function only creates histograms with equidistant bins both in \c x and \c y direction.
		* 
		* This had to be implemented inline, because it is a template function.
		*/
		template <class HistoType>
		HistoType* MakeH2 (TString name, TString title, TString field_nbinsx, TString field_xlow, TString field_xup, TString field_nbinsy, TString field_ylow, TString field_yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
			if (histo) 
				return histo;
			Int_t nbinsx, nbinsy;
			Double_t xlow, xup, ylow, yup;
			if (fConfigFile)
			{
				nbinsx = fConfigFile->read<Int_t>(field_nbinsx.Data(), DEFAULT_NBINS);
				xlow = fConfigFile->read<Double_t>(field_xlow.Data(), DEFAULT_LOWER);
				xup = fConfigFile->read<Double_t>(field_xup.Data(), DEFAULT_UPPER);
				nbinsy = fConfigFile->read<Int_t>(field_nbinsy.Data(), DEFAULT_NBINS);
				ylow = fConfigFile->read<Double_t>(field_ylow.Data(), DEFAULT_LOWER);
				yup = fConfigFile->read<Double_t>(field_yup.Data(), DEFAULT_UPPER);
			}
			else
			{
				cout << __FILE__ << ": Not initialised for internal Config file use" << endl;
				nbinsx = DEFAULT_NBINS;
				xlow = DEFAULT_LOWER;
				xup = DEFAULT_UPPER;
				nbinsy = DEFAULT_NBINS;
				ylow = DEFAULT_LOWER;
				yup = DEFAULT_UPPER;
			}
			if (title.Length() != 0) 
				histo = new HistoType (name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
			else 
				histo = new HistoType (name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
			AddHistogram (histo, folder, xtitle, ytitle, ztitle);
			return histo;
		}
		
		/**
		 * \brief Function to make two-dimensional histograms with spherical binning
		 * \tparam HistoType has to be extended class of TH2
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
		 * \param ztitle (optional) Title for the Z axis
		 * \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		 * 
		 * This function was made to create spherical histograms depending on the two angles \f$ \theta \f$ (the x-axis of the histogram) and \f$ \phi \f$ (the y-axis of the histogram). Filling this histogram with isotropically distributed points on the unit sphere will create a uniform distribution.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeSphericalH2 (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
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
		 * \tparam HistoType has to be extended class of TH2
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
		 * \param ztitle (optional) Title for the Z axis
		 * \return Pointer to the desired object. If a histogram satisfying \p HistoType, \p name  and \p folder is found in the object tree, a pointer to this object will be returned. If no matching object is found, a new histogram according to the given parameters is created.
		 * 
		 * This function was made to create spherical histograms depending on the two angles \f$ \theta \f$ (the x-axis of the histogram) and \f$ \phi \f$ (the y-axis of the histogram). Filling this histogram with isotropically distributed points on the unit sphere will create a uniform distribution.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* MakeSphericalH2smooth (TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, Int_t nsmooth=0, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			HistoType* histo = dynamic_cast<HistoType*> (TGo4Analysis::Instance()->GetHistogram(name));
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
		 * \tparam ParameterType has to be extended class of TGo4Parameter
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
			ParameterType* parameter = dynamic_cast<ParameterType*> (TGo4Analysis::Instance()->GetParameter(name));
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
		
		// Implementation of private inline functions
		
		/**
		 * \brief Function to create general one-dimensional histograms with equidistant bins for internal use in the Fill & Go functions
		 * \tparam HistoType has to be extended class of TH1
		 * \param name Internal name of the histogram in the object browser
		 * \param title Long title for the histogram
		 * \param nbinsx No. of bins to create 
		 * \param xlow Lower boundary of first bin (included)
		 * \param xup Upper boundary of last bin (excluded)
		 * \param folder (optional) Internal path in the object browser were to add this histogram
		 * \param xtitle (optional) Title for the X axis
		 * \param ytitle (optional) Title for the Y axis
		 * \return Pointer to the desired object. 
		 * 
		 * NOTE: This function cannot be called directly in any Event processing class. Use FillTo1DHist() or FillToWeighted1DHist() instead.
		 * 
		 * This function only creates histograms with \p nbinsx equidistant bins between \p xlow and \p xup.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* CreateH1(TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, TString folder = "", TString xtitle = "", TString ytitle = "")
		{
			HistoType* histo;
			if (title.Length() != 0) 
				histo = new HistoType(name, title, nbinsx, xlow, xup);
			else 
				histo = new HistoType(name, TString(name) + " histogram", nbinsx, xlow, xup);
			AddHistogram (histo, folder, xtitle, ytitle);
			fHistoStore.push_back(histo);
			return histo;
		}
		
		/**
		 * \brief Function to create general two-dimensional histograms with equidistant bins for internal use in the Fill & Go functions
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
		 * \param ztitle (optional) Title for the Z axis
		 * \return Pointer to the desired object. 
		 * 
		 * NOTE: This function cannot be called directly in any Event processing class. Use FillTo2DHist() or FillToWeighted2DHist() instead.
		 * 
		 * This function only creates histograms with equidistant bins both in \c x and \c y direction.
		 * 
		 * This had to be implemented inline, because it is a template function.
		 */
		template <class HistoType>
				HistoType* CreateH2(TString name, TString title, Int_t nbinsx, Double_t xlow, Double_t xup, Int_t nbinsy, Double_t ylow, Double_t yup, TString folder = "", TString xtitle = "", TString ytitle = "", TString ztitle = "")
		{
			HistoType* histo;
			if (title.Length() != 0) 
				histo = new HistoType(name, title, nbinsx, xlow, xup, nbinsy, ylow, yup);
			else 
				histo = new HistoType(name, TString(name) + " histogram", nbinsx, xlow, xup, nbinsy, ylow, yup);
			AddHistogram (histo, folder, xtitle, ytitle);
			fHistoStore.push_back(histo);
			return histo;
		}
		
		
		// ClassMembers
		
		std::vector<TH1*> fHistoStore; ///< Dynamic array to store histograms created with Fill & Go functions
		std::vector<TRemiBasicParameter*> fBasicParameterStore;	///< Dynamic array to store histograms created with UseBasicParamValue()
		ConfigFile* fConfigFile;	///< Config file object for this object
		
		

	ClassDef(TRemiIncludeFunctions, 1);
};
	
	

#endif
