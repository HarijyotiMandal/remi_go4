#include "Riostream.h"
/**
 * \file 
 * \brief Include header for condition and parameter setting macros
 * 
 * File extension .h is avoided to avoid compilation of this file when "make" is called
 */

/**
 * \brief Extracts a Window condition object from the analysis and assigns new values to it if the object is found and correct
 */
void SetWindowCondition(const Text_t* name, Double_t leftvalue, Double_t rightvalue, Bool_t negate=kFALSE)
{
	TGo4Condition* con;
	TGo4WinCond*   win;
	con=dynamic_cast<TGo4Condition *>go4->GetObject(name,"Go4");
	if(!con)
	{
		cout << __FILE__ << ": could not find condition " << name << endl;
		return; 
	}
	if(strcmp(con->ClassName(),"TGo4WinCond"))
	{
		cout << __FILE__ << ": Condition " << name << " has wrong class " << con->ClassName() << endl;
		return; 
	}
// /** * \Todo: Fix condition execution */
	win=dynamic_cast<TGo4WinCond *> con;
	win->ResetCounts();
	win->SetValues(leftvalue, rightvalue);
	win->Enable();
	win->Invert(negate);
	cout << __FILE__ << ": Set window condition " << name << " to new values\n";
}

void SetWindowCondition(const Text_t* name, Double_t leftvalue, Double_t rightvalue, Bool_t negate=kFALSE, Bool_t return_val=kFALSE)
{
	TGo4Condition* con;
	TGo4WinCond*   win;
	con=dynamic_cast<TGo4Condition *>go4->GetObject(name,"Go4");
	if(!con)
	{
		cout << __FILE__ << ": could not find condition " << name << endl;
		return; 
	}
	if(strcmp(con->ClassName(),"TGo4WinCond"))
	{
		cout << __FILE__ << ": Condition " << name << " has wrong class " << con->ClassName() << endl;
		return; 
	}

	win=dynamic_cast<TGo4WinCond *> con;
	win->ResetCounts();
	win->SetValues(leftvalue, rightvalue);
	
	
		win->Disable(return_val);
		win->Invert(negate);
	
	cout << __FILE__ << ": Set window condition " << name << " to new values\n";
}

/**
 * \brief Extracts a Window condition inside a condition array object from the analysis and assigns new values to it if the object is found and correct
 */
void SetWindowConditionInArray(const Text_t* name, Int_t index, Double_t leftvalue, Double_t rightvalue)
{
	TGo4Condition *con;
	TGo4CondArray *conar;
	TGo4WinCond   *win;
	con=dynamic_cast<TGo4Condition *>go4->GetObject(name,"Go4");
	if(!con)
	{
		cout << __FILE__ << ": could not find condition " << name << endl;
		return; 
	}
	if(strcmp(con->ClassName(),"TGo4CondArray"))
	{
		cout << __FILE__ << ": Condition " << name << " has wrong class " << con->ClassName() << endl;
		return; 
	}
	conar=dynamic_cast<TGo4CondArray *>con;
	con=conar->At(index);
	if (!con)
	{
		cout << __FILE__ << ": No element " << i << " in condition " << name << endl;
		return;
	}
	if(strcmp(con->ClassName(),"TGo4WinCond"))
	{
		cout << __FILE__ << ": Element " << index << " in condition " << name << " has wrong class " << con->ClassName() << endl;
		return; 
	}

	win=dynamic_cast<TGo4WinCond *> con;
	win->ResetCounts();
	win->SetValues(leftvalue, rightvalue);
	cout << __FILE__ << ": Set window condition " << index << " in array " << name << " to new values\n";
}

/**
 * \brief Extracts a Polygon condition object from the analysis and assigns new values to it if the object is found and correct
 */
void SetPolyCondition(const Text_t* name, Int_t points, Double_t* xvalues, Double_t* yvalues)
{
	TGo4Condition* con;
	TGo4PolyCond*   pol;
	con=dynamic_cast<TGo4Condition *>go4->GetObject(name,"Go4");
	if(!con)
	{
		cout << __FILE__ << ": could not find condition " << name << endl;
		return; 
	}
	if(strcmp(con->ClassName(),"TGo4PolyCond"))
	{
		cout << __FILE__ << ": Condition " << name << " has wrong class " << con->ClassName() << endl;
		return; 
	}

	pol=dynamic_cast<TGo4PolyCond *> con;
	pol->ResetCounts();
	pol->SetValues(xvalues, yvalues, points);
	cout << __FILE__ << ": Set polygon condition " << name << " to new values\n";
}

/**
 * \brief Extracts a Polygon condition inside a condition array object from the analysis and assigns new values to it if the object is found and correct
 */
void SetPolyConditionInArray(const Text_t* name, Int_t index,  Int_t points, Double_t* xvalues, Double_t* yvalues)
{
	TGo4Condition *con;
	TGo4CondArray *conar;
	TGo4PolyCond   *pol;
	con=dynamic_cast<TGo4Condition *>go4->GetObject(name,"Go4");
	if(!con)
	{
		cout << __FILE__ << ": could not find condition " << name << endl;
		return; 
	}
	if(strcmp(con->ClassName(),"TGo4CondArray"))
	{
		cout << __FILE__ << ": Condition " << name << " has wrong class " << con->ClassName() << endl;
		return; 
	}
	conar=dynamic_cast<TGo4CondArray *>con;
	con=conar->At(index);
	if (!con)
	{
		cout << __FILE__ << ": No element " << i << " in condition " << name << endl;
		return;
	}
	if(strcmp(con->ClassName(),"TGo4PolyCond"))
	{
		cout << __FILE__ << ": Condition " << name << " has wrong class " << con->ClassName() << endl;
		return; 
	}

	pol=dynamic_cast<TGo4PolyCond *> con;
	pol->ResetCounts();
	pol->SetValues(xvalues, yvalues, points);
	cout << __FILE__ << ": Set polygon condition " << index << " in array " << name << " to new values\n";
}

/**
 * \brief Extracts a parameter object from the analysis and checks if it exists and has the correct type
 */
template <class ParameterType> 
		ParameterType* GetParameter(TString name, TString classname)
{
	TGo4Parameter* par;
	par = dynamic_cast<TGo4Parameter*> go4->GetObject(name, "Go4");
	if(!par)
	{
		cout << __FILE__ << ": could not find parameter " << name << endl;
		return;
	}
	if (!par->InheritsFrom(classname))
	{
		cout << __FILE__ << ": Parameter " << name << " has wrong class " << par->ClassName() << endl;
		return;
	}
	ParameterType* thispar = dynamic_cast<ParameterType*> par;
	if (thispar)
	{
		cout << __FILE__ << ": Got parameter " << name << endl;
		return thispar;
	}
	else
		cout << __FILE__ << ": Could not assign parameter " << name << ". Maybe the Classname " << classname << " doesn't match the desired type\n";
}
