//----------------------------------------------------------------
//		GENERiC Analysis routine for reaction microscopes
//		v. 1.0
//
//		General base class for Event classes defined in GENERiC
//----------------------------------------------------------------
#ifndef TE2EEVENTELEMENT_H
#define TE2EEVENTELEMENT_H

#include "TGo4EventElement.h"
#include "TGo4FileSource.h"

/**
 * \brief User class for analysis event elements. 
 * 
 * Extends Go4's TGo4EventElement by some useful functions. Analysis event elements should extend this class
 */
class TRemiEventElement : public TGo4EventElement
{
	public:
		TRemiEventElement();
		TRemiEventElement(const char* name);
		~TRemiEventElement();
		
	protected:
		void RunMacro(TGo4FileSource *rootfile) const;
	
	ClassDef(TRemiEventElement, 1);
};

#endif
