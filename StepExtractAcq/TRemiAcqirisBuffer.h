#ifndef __TRemiAcqirisBuffer_H_
#define __TRemiAcqirisBuffer_H_

#include "TRemiAcqirisIO.h"

#include "TMath.h"
#include "Riostream.h"
#include "Rtypes.h"

class TRemiAcqirisBuffer : public TRemiAcqirisIO
{
	public:
		TRemiAcqirisBuffer():
			buffer(0),bufferCurser(0),
			posAtEndOfBuffer(0),
			isWriting(true),bufferSize(0)		{expand(4*1024);}
		
		TRemiAcqirisBuffer(Char_t* buf, Long_t length):
			buffer(buf),bufferCurser(buf),
			posAtEndOfBuffer(buffer+length),
			isWriting(false),bufferSize(length)		{}

		virtual ~TRemiAcqirisBuffer()			{if(isWriting) delete [] buffer;}

	protected:
		TRemiAcqirisBuffer& operator=(const TRemiAcqirisBuffer& in)	{return *this;}
		TRemiAcqirisBuffer(const TRemiAcqirisBuffer& in)			{}

	public:
		Long_t length()		{return static_cast<Long_t>(bufferCurser - buffer);}
		Bool_t eob()			{return bufferCurser == posAtEndOfBuffer;}
		Char_t* getBuffer()	{writeSize();return buffer;}
		void writeSize()	{Long_t l=length(); memcpy(buffer,&l,sizeof(Long_t));}
		void clear()		{bufferCurser = buffer + sizeof(Long_t);}

		virtual TRemiAcqirisBuffer& operator<<(Char_t c);
		virtual TRemiAcqirisBuffer& operator<<(Short_t s);
		virtual TRemiAcqirisBuffer& operator<<(Int_t s);
		virtual TRemiAcqirisBuffer& operator<<(Long_t l);
		virtual TRemiAcqirisBuffer& operator<<(Long64_t l);
		virtual TRemiAcqirisBuffer& operator<<(UShort_t l);
		virtual TRemiAcqirisBuffer& operator<<(Float_t f);
		virtual TRemiAcqirisBuffer& operator<<(Double_t d);
		virtual TRemiAcqirisBuffer& operator>>(Char_t &c);
		virtual TRemiAcqirisBuffer& operator>>(Short_t &s);
		virtual TRemiAcqirisBuffer& operator>>(Int_t &s);
		virtual TRemiAcqirisBuffer& operator>>(Long_t &l);
		virtual TRemiAcqirisBuffer& operator>>(Long64_t &l);
		virtual TRemiAcqirisBuffer& operator>>(UShort_t &l);
		virtual TRemiAcqirisBuffer& operator>>(Float_t &f);
		virtual TRemiAcqirisBuffer& operator>>(Double_t &d);
		virtual void writeArray(void* data, const Long_t lengthInBytes);
		virtual Bool_t readArray(void* data, const Long_t lengthInBytes);

	private:
		void expand(const Long_t newsize);

		Char_t* buffer;
		Char_t* bufferCurser;
		Char_t* posAtEndOfBuffer;
		Bool_t isWriting;
		Long_t bufferSize;
		
	ClassDef(TRemiAcqirisBuffer, 1);
};

//------------------add things to buffer functions------------------
inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator<<(Char_t c)
{
	if(bufferCurser + sizeof(Char_t) > posAtEndOfBuffer) 
		expand(2*bufferSize);
	memcpy(bufferCurser,&c,sizeof(Char_t));
	bufferCurser += sizeof(Char_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator<<(Short_t s)
{
	if(bufferCurser + sizeof(Short_t) > posAtEndOfBuffer) 
		expand(2*bufferSize);
	memcpy(bufferCurser,&s,sizeof(Short_t));
	bufferCurser += sizeof(Short_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator<<(Int_t s)
{
	if(bufferCurser + sizeof(Int_t) > posAtEndOfBuffer) 
		expand(2*bufferSize);
	memcpy(bufferCurser,&s,sizeof(Int_t));
	bufferCurser += sizeof(Int_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator<<(Long_t l)
{
	if(bufferCurser + sizeof(Long_t) > posAtEndOfBuffer) 
		expand(2*bufferSize);
	memcpy(bufferCurser,&l,sizeof(Long_t));
	bufferCurser += sizeof(Long_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator<<(Long64_t l)
{
	if(bufferCurser + sizeof(Long64_t) > posAtEndOfBuffer) 
		expand(2*bufferSize);
	memcpy(bufferCurser,&l,sizeof(Long64_t));
	bufferCurser += sizeof(Long64_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator<<(UShort_t l)
{
	if(bufferCurser + sizeof(UShort_t) > posAtEndOfBuffer) 
		expand(2*bufferSize);
	memcpy(bufferCurser,&l,sizeof(UShort_t));
	bufferCurser += sizeof(UShort_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator<<(Float_t f)
{
	if(bufferCurser + sizeof(Float_t) > posAtEndOfBuffer) 
		expand(2*bufferSize);
	memcpy(bufferCurser,&f,sizeof(Float_t));
	bufferCurser += sizeof(Float_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator<<(Double_t d)
{
	if(bufferCurser + sizeof(Double_t) > posAtEndOfBuffer) 
		expand(2*bufferSize);
	memcpy(bufferCurser,&d,sizeof(Double_t));
	bufferCurser += sizeof(Double_t);
	return *this;
}

inline
void TRemiAcqirisBuffer::writeArray(void* data, const Long_t len)
{
	if (bufferCurser+len > posAtEndOfBuffer)
		expand(TMath::Max(bufferSize+len,2*bufferSize));
	memcpy(bufferCurser,data,len);
	bufferCurser += len;
}


//-------------------read from Buffer functions--------------------------------
inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator>>(Char_t& c)
{
	if(bufferCurser + sizeof(Char_t) > posAtEndOfBuffer) 
	{
		std::cerr<< "Buffer not Long_t enough to read CHAR"<<std::endl;
		return *this;
	}
	memcpy(&c,bufferCurser,sizeof(Char_t));
	bufferCurser += sizeof(Char_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator>>(Short_t& s)
{
	if(bufferCurser + sizeof(Short_t) > posAtEndOfBuffer) 
	{
		std::cerr<< "Buffer not Long_t enough to read SHORT"<<std::endl;
		return *this;
	}
	memcpy(&s,bufferCurser,sizeof(Short_t));
	bufferCurser += sizeof(Short_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator>>(Int_t& s)
{
	if(bufferCurser + sizeof(Int_t) > posAtEndOfBuffer) 
	{
		std::cerr<< "Buffer not Long_t enough to read SHORT"<<std::endl;
		return *this;
	}
	memcpy(&s,bufferCurser,sizeof(Int_t));
	bufferCurser += sizeof(Int_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator>>(UShort_t& l)
{
	if(bufferCurser + sizeof(UShort_t) > posAtEndOfBuffer) 
	{
		std::cerr<< "Buffer not UShort_t enough to read LONG"<<std::endl;
		return *this;
	}
	memcpy(&l,bufferCurser,sizeof(UShort_t));
	bufferCurser += sizeof(UShort_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator>>(Long_t& l)
{
	if(bufferCurser + sizeof(Long_t) > posAtEndOfBuffer) 
	{
		std::cerr<< "Buffer not Long_t enough to read LONG"<<std::endl;
		return *this;
	}
	memcpy(&l,bufferCurser,sizeof(Long_t));
	bufferCurser += sizeof(Long_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator>>(Long64_t& l)
{
	if(bufferCurser + sizeof(Long64_t) > posAtEndOfBuffer) 
	{
		std::cerr<< "Buffer not Long64_t enough to read LONG"<<std::endl;
		return *this;
	}
	memcpy(&l,bufferCurser,sizeof(Long64_t));
	bufferCurser += sizeof(Long64_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator>>(Float_t& f)
{
	if(bufferCurser + sizeof(Float_t) > posAtEndOfBuffer) 
	{
		std::cerr<< "Buffer not Long_t enough to read DOUBLE"<<std::endl;
		return *this;
	}
	memcpy(&f,bufferCurser,sizeof(Float_t));
	bufferCurser += sizeof(Float_t);
	return *this;
}

inline
TRemiAcqirisBuffer& TRemiAcqirisBuffer::operator>>(Double_t& d)
{
	if(bufferCurser + sizeof(Double_t) > posAtEndOfBuffer) 
	{
		std::cerr<< "Buffer not Long_t enough to read DOUBLE"<<std::endl;
		return *this;
	}
	memcpy(&d,bufferCurser,sizeof(Double_t));
	bufferCurser += sizeof(Double_t);
	return *this;
}

inline
Bool_t TRemiAcqirisBuffer::readArray(void* data, const Long_t len)
{
	if (bufferCurser+len > posAtEndOfBuffer)
	{
		std::cerr<< "trying to read to much from Buffer"<<std::endl;
		return true;
	}
	memcpy(data,bufferCurser,len);
	bufferCurser += len;
	return false;
}

#endif 