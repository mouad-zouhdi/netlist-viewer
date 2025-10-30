#ifndef NETLIST_SHAPE_H
#define NETLIST_SHAPE_H

#include "Box.h"
#include <libxml/xmlreader.h>
#include <string>

namespace Netlist {
using namespace std;
class Symbol;
class Term;
class Shape {
	public :
		Shape ( Symbol * );
		virtual ~ Shape ();
		inline Symbol * getSymbol () const ;
		virtual Box getBoundingBox () const = 0;
      	virtual void toXml         ( std::ostream& ) const= 0;
		static Shape* fromXml ( Symbol* owner, xmlTextReaderPtr reader );
	private :
		Symbol * owner_ ;
};

inline Symbol * Shape :: getSymbol () const { return owner_ ; }


class LineShape : public Shape {
	public :
		LineShape ( Symbol * , int x1 , int y1 , int x2 , int y2 );
		~LineShape ();
		Box getBoundingBox () const ;
		void toXml         ( std::ostream& ) const;
		static Shape* fromXml ( Symbol* owner, xmlTextReaderPtr reader );


	private :
		int x1_ , y1_ , x2_ , y2_ ;
};

class BoxShape : public Shape {
	public :
		BoxShape ( Symbol* , const Box& );
		BoxShape ( Symbol* , int x1 , int y1 , int x2 , int y2 );
		~BoxShape ();
		Box getBoundingBox () const ;
		void toXml         ( std::ostream& ) const;
		static Shape* fromXml ( Symbol* owner, xmlTextReaderPtr reader );

	private :
		Box box_ ;
};

class EllipseShape : public Shape {
	public :
		EllipseShape ( Symbol* , const Box& );
		EllipseShape ( Symbol* , int x1 , int y1 , int x2 , int y2 );
		~EllipseShape ();
		Box getBoundingBox () const ;
		void toXml         ( std::ostream& ) const;
		static Shape* fromXml ( Symbol* owner, xmlTextReaderPtr reader );

	private :
		Box box_ ;
};


class ArcShape : public Shape {
	public :
		ArcShape ( Symbol* , const Box&,float start, float span);
		ArcShape ( Symbol* , int x1 , int y1 , int x2 , int y2 ,float start, float span);
		~ArcShape ();
		Box getBoundingBox () const ;
		void toXml         ( std::ostream& ) const;
		static Shape* fromXml ( Symbol* owner, xmlTextReaderPtr reader );
		inline float getStart()const;
		inline float getSpan()const;

	private :
		Box box_ ;
		float start_;
		float span_;
};
inline float ArcShape::getStart()const{return start_;}
inline float ArcShape::getSpan()const{return span_;}


class TermShape : public Shape {
	public :
		enum NameAlign { TopLeft=1, TopRight=2, BottomLeft=3, BottomRight=4};
		TermShape (Symbol* , string name, int x1 , int y1,NameAlign);
		~TermShape ();
		Box getBoundingBox () const ;
        static std::string  toString    ( NameAlign );
        static NameAlign    toNameAlign ( std::string );

		inline Term * getTerm () const ;
		inline int getX () const ;
		inline int getY () const ;
		inline string getNameAlign () const ;

		void toXml         ( std::ostream& ) const;
		static Shape* fromXml ( Symbol* owner, xmlTextReaderPtr reader );

	private :
		Term* term_ ;
		int x1_ , y1_ ;
		NameAlign align_;

};

inline Term * TermShape::getTerm () const {return term_;}
inline int TermShape::getX () const {return x1_;}
inline int TermShape::getY () const {return y1_;}
inline string TermShape::getNameAlign () const {return toString(align_);}



} // Netlist namespace.

#endif  // NETLIST_SHAPE_H