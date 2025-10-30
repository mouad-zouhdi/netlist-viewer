// -*- explicit-buffer-name: "Net.h<M1-MOBJ/4-5>" -*-


#ifndef NETLIST_NET_H
#define NETLIST_NET_H

#include <iostream>
#include <string>
#include <vector>
#include "Term.h"
#include  <libxml/xmlreader.h>
#include  "XmlUtil.h"

namespace Netlist {

  using namespace std;

  class Cell;
  class Node;
  class Line;


  class Net{

      public:
          Net     ( Cell*, const std::string&, Term::Type );
          ~Net     ();

      public:
          Cell*                     getCell       () const;
          const std::string&        getName       () const;
          unsigned int              getId         () const;
          Term::Type                getType       () const;
          const std::vector<Node*>& getNodes      () const;
          Node*                     getNode      (int id) const;
          size_t                    getFreeNodeId () const;
          inline const std::vector<Line*>& getLines () const;

          void  toXml ( ostream& stream ) const; 
      public:
          void  add    ( Node* );
          void  add ( Line* line );
          bool  remove ( Node* );
          bool  remove ( Line* line);
       static   Net*  fromXml(Cell*, xmlTextReaderPtr);

      private :
          Cell*               owner_;
          std::string         name_;
          unsigned int        id_;
          Term::Type          type_;
          std::vector<Node*>  nodes_;
          std::vector<Line*> lines_;


    };

inline const std::vector<Line*>& Net::getLines () const{ return lines_; }



}
#endif // NETLIST_NET_H_INCLUDED
