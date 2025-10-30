// -*- explicit-buffer-name: "Instance.h<M1-MOBJ/4-5>" -*-


#ifndef NETLIST_INSTANCE_H
#define NETLIST_INSTANCE_H

#include <string>
#include <vector>
#include "Point.h"
#include <iostream>
#include  <libxml/xmlreader.h>
#include  "XmlUtil.h"
namespace Netlist {

  using namespace std;

  class Cell;
  class Term;
  class Net;

  class Instance {
    public:
        Instance      ( Cell* owner, Cell* model, const std::string& );
        ~Instance      ();
    public:
        const std::string&        getName       () const;
        Cell*                     getMasterCell () const;
        Cell*                     getCell       () const;
        const std::vector<Term*>& getTerms      () const;
        Term*                     getTerm       ( const std::string& ) const;
        Point                     getPosition   () const;
    public:
        bool  connect       ( const std::string& name, Net* );
        void  add           ( Term* );
        void  remove        ( Term* );
        void  setPosition   ( const Point& );
        void  setPosition   ( int x, int y );
        void  toXml ( ostream& stream ) const; 

     static   Instance* fromXml(Cell*, xmlTextReaderPtr);
    private:
      Cell*               owner_;
      Cell*               masterCell_;
      std::string         name_;
      std::vector<Term*>  terms_;
      Point               position_;
  };



}  // Netlist namespace.

#endif // NETLIST_INSTANCE_H_INCLUDED
