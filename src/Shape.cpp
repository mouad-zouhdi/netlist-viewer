#include "Shape.h"
#include "Symbol.h"
#include "Term.h"
#include "Cell.h"
#include  "XmlUtil.h"


namespace Netlist {

Shape::Shape ( Symbol * owner ) : owner_ ( owner )
{ owner-> add(this);}

Shape::~Shape ()
{ owner_-> remove ( this ); }



LineShape::LineShape ( Symbol * owner , int x1 , int y1 , int x2 , int y2 )
: Shape( owner ) , x1_ ( x1 ) , y1_ ( y1 ) , x2_ ( x2 ) , y2_ ( y2 )
{ }

LineShape::~LineShape()
{ }

Box LineShape:: getBoundingBox () const
{ return Box ( x1_ , y1_ , x2_ , y2_ ); }

void LineShape::toXml  ( std::ostream& stream) const
 {
    stream << indent << "<line x1=\""  << x1_
                     <<    "\" y1=\""  << y1_
                     <<    "\" x2=\""  << x2_
                     <<    "\" y2=\""  << y2_ << "\"/>\n";        
}

Shape* LineShape::fromXml ( Symbol* owner, xmlTextReaderPtr reader )
{
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
    xmlGetIntAttribute (reader,"x1",x1);
    xmlGetIntAttribute (reader,"y1",y1);
    xmlGetIntAttribute (reader,"x2",x2);
    xmlGetIntAttribute (reader,"y2",y2);

    LineShape* lineshape = new LineShape(owner,x1,y1,x2,y2);
    return lineshape;
}

BoxShape::BoxShape ( Symbol * owner , const Box & box )
: Shape (owner) , box_ ( box )
{ }

BoxShape::BoxShape ( Symbol * owner , int x1 , int y1 , int x2 , int y2 )
: Shape( owner ) , box_ ( Box(x1 ,y1 ,x2 ,y2) )
{ }
BoxShape::~BoxShape ()
{ }
Box BoxShape::getBoundingBox () const
{ return box_ ; }

void BoxShape::toXml  ( std::ostream& stream) const
 {
    stream << indent << "<box x1=\""  << box_.getX1()
                     <<    "\" y1=\""  << box_.getY1()
                     <<    "\" x2=\""  << box_.getX2()
                     <<    "\" y2=\""  << box_.getY2() << "\"/>\n";        

}
Shape* BoxShape::fromXml ( Symbol* owner, xmlTextReaderPtr reader )
{
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
    xmlGetIntAttribute (reader,"x1",x1);
    xmlGetIntAttribute (reader,"y1",y1);
    xmlGetIntAttribute (reader,"x2",x2);
    xmlGetIntAttribute (reader,"y2",y2);

    BoxShape* boxshape = new BoxShape(owner,x1,y1,x2,y2);
  return boxshape;
}



EllipseShape::EllipseShape ( Symbol * owner , const Box & box )
: Shape (owner) , box_ ( box )
{ }

EllipseShape::EllipseShape ( Symbol * owner , int x1 , int y1 , int x2 , int y2 )
: Shape( owner ) , box_ ( Box(x1 ,y1 ,x2 ,y2) )
{ }
EllipseShape::~EllipseShape ()
{ }
Box EllipseShape::getBoundingBox () const
{ return box_ ; }

void EllipseShape::toXml  ( std::ostream& stream) const
 {
    stream << indent << "<ellipse x1=\""  << box_.getX1()
                     <<    "\" y1=\""  << box_.getY1()
                     <<    "\" x2=\""  << box_.getX2()
                     <<    "\" y2=\""  << box_.getY2() << "\"/>\n";        

}

Shape* EllipseShape::fromXml ( Symbol* owner, xmlTextReaderPtr reader )
{
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
    xmlGetIntAttribute (reader,"x1",x1);
    xmlGetIntAttribute (reader,"y1",y1);
    xmlGetIntAttribute (reader,"x2",x2);
    xmlGetIntAttribute (reader,"y2",y2);

    EllipseShape* ellipseshape = new EllipseShape(owner,x1,y1,x2,y2);
  return ellipseshape;
}





ArcShape::ArcShape ( Symbol* owner, const Box& box,float start, float span)
: Shape (owner) , box_ ( box ),  start_ ( start ), span_ ( span )
{ }

ArcShape::ArcShape ( Symbol * owner , int x1 , int y1 , int x2 , int y2 ,float start, float span)
: Shape( owner ) , box_ ( Box(x1 ,y1 ,x2 ,y2) ),  start_ ( start ), span_ ( span )
{ }
ArcShape::~ArcShape ()
{ }
Box ArcShape::getBoundingBox () const
{ return box_ ; }

void ArcShape::toXml  ( std::ostream& stream) const
 {
    stream << indent << "<arc x1=\""  << box_.getX1()
                     <<    "\" y1=\""  << box_.getY1()
                     <<    "\" x2=\""  << box_.getX2()
                     <<    "\" y2=\""  << box_.getY2() << "\"/>\n";        

}

Shape* ArcShape::fromXml ( Symbol* owner, xmlTextReaderPtr reader )
{
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
    int start = 0;
    int span = 0;

    xmlGetIntAttribute (reader,"x1",x1);
    xmlGetIntAttribute (reader,"y1",y1);
    xmlGetIntAttribute (reader,"x2",x2);
    xmlGetIntAttribute (reader,"y2",y2);
    xmlGetIntAttribute (reader,"start",start);
    xmlGetIntAttribute (reader,"span",span);
    ArcShape* arcshape = new ArcShape(owner,x1,y1,x2,y2,start,span);
  return arcshape;
}




TermShape::TermShape ( Symbol * owner , string name , int x1 , int y1, NameAlign align)
: Shape (owner) , term_ ( NULL ) , x1_ ( x1 ) , y1_ ( y1 ), align_(align){
Cell * cell = owner->getCell ();
term_ = cell->getTerm ( name );
}

TermShape::~TermShape () { }

Box TermShape::getBoundingBox () const
{ return Box( x1_-4,y1_-4,x1_+4,y1_+4); }



std::string  TermShape::toString    (NameAlign align)
{
        switch (align) {
        case TopLeft: return "top_left"; break;
        case TopRight: return "top_right"; break;
        case BottomLeft: return "bottom_left"; break;
        case BottomRight: return "bottom_right"; break;
        default: return "Unknown"; break;
        }
}

TermShape::NameAlign TermShape::toNameAlign(const std::string todir)
{
    if (todir == "top_left") {return TopLeft;}
    else if (todir == "top_right") {return TopRight;}
    else if (todir == "bottom_left") {return BottomLeft;}
    else {return BottomRight;}
}
void TermShape::toXml  ( std::ostream& stream) const
 {
    stream << indent << "<term name=\""  << term_->getName()
                     <<    "\" x1=\""  << x1_
                     <<    "\" y1=\""  << y1_
                     <<    "\" align=\""  <<  TermShape::toString(align_)<< "\"/>\n";        

}


Shape* TermShape::fromXml ( Symbol* owner, xmlTextReaderPtr reader )
{
    // Lecture des attributs
    const xmlChar* name = xmlTextReaderConstString(reader, (const xmlChar*)"name" );
    const xmlChar* align = xmlTextReaderConstString(reader, (const xmlChar*)"align" );
    string termName = xmlCharToString(xmlTextReaderGetAttribute (reader, name));
    string termAlign = xmlCharToString(xmlTextReaderGetAttribute (reader, align));
    int x1 = 0;
    int y1 = 0;
    xmlGetIntAttribute (reader,"x1",x1);
    xmlGetIntAttribute (reader,"y1",y1);


    // Si les attributs sont présents
    if (!termName.empty() || !termAlign.empty())
    {
        TermShape* termshape = new TermShape(owner, termName,x1,y1,toNameAlign(termAlign));
        return termshape;
    }
    else
    {
        return NULL;
    }
}


Shape* Shape::fromXml(Symbol* owner, xmlTextReaderPtr reader) {
    const xmlChar* boxTag = xmlTextReaderConstString(reader, (const xmlChar*)"box");
    const xmlChar* ellipseTag = xmlTextReaderConstString(reader, (const xmlChar*)"ellipse");
    const xmlChar* arcTag = xmlTextReaderConstString(reader, (const xmlChar*)"arc");
    const xmlChar* lineTag = xmlTextReaderConstString(reader, (const xmlChar*)"line");
    const xmlChar* termTag = xmlTextReaderConstString(reader, (const xmlChar*)"term");
    const xmlChar* nodeName = xmlTextReaderConstLocalName(reader);

    Shape* shape = NULL;
    if (boxTag == nodeName) {
        shape = BoxShape::fromXml(owner, reader);
    } else if (ellipseTag == nodeName) {
        shape = EllipseShape::fromXml(owner, reader);
    } else if (arcTag == nodeName) {
        shape = ArcShape::fromXml(owner, reader);
    } else if (lineTag == nodeName) {
        shape = LineShape::fromXml(owner, reader);
    } else if (termTag == nodeName) {
        shape = TermShape::fromXml(owner, reader);
    }

    if (shape == NULL) {
        cerr << "[ERROR] Unknown or misplaced tag <" << nodeName << "> (line:"
             << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;
    }
    return shape;
}

} // Netlist namespace.