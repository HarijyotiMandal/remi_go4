//
// C++ Interface: Te2eEventElement
//
// Description: 
//
//
// Author: Arne Senftleben <arne.senftleben@mpi-hd.mpg.de>, (C) 2008
//
// Copyright: See COPYING file that comes with this distribution
//
//
#ifndef TE2EEVENTELEMENT_H
#define TE2EEVENTELEMENT_H

#include "TGo4EventElement.h"
#include "TGo4FileSource.h"

/**
 * \brief User class for analysis event elements. 
 * 
 * Extends Go4's TGo4EventElement by some useful functions. Analysis event elements should extend this class
 */
class Te2eEventElement : public TGo4EventElement
{
	public:
		Te2eEventElement();
		Te2eEventElement(const char* name);
		~Te2eEventElement();
		
	protected:
		void RunMacro(TGo4FileSource *rootfile) const;
	
	ClassDef(Te2eEventElement, 1);
};

#endif
