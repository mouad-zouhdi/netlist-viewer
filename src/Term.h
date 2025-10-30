// -*- explicit-buffer-name: "Term.h<M1-MOBJ/4-5>" -*-

#ifndef NETLIST_TERM_H
#define NETLIST_TERM_H

#include <string>
#include <iostream>
#include "Node.h"
#include "Point.h"
#include  <libxml/xmlreader.h>

namespace Netlist {

  using namespace std;

  class Net;
  class Cell;
  class Instance;

  class Term{
      public:
          enum Type      { Internal=1, External=2 };
          enum Direction { In=1, Out=2, Inout=3, Tristate=4, Transcv=5, Unknown=6 };

      public:
          static std::string  toString    ( Type );
          static std::string  toString    ( Direction );
          static Direction    toDirection ( std::string );
          static Type    toType ( std::string );

      public:
          Term ( Cell*    , const std::string& name, Direction );
          Term ( Instance*, const Term* modelTerm );
          ~Term ();

      public:
          inline bool               isInternal   () const;
          inline bool               isExternal   () const;
          inline const std::string& getName      () const;
          inline Node*              getNode      ();
          inline Net*               getNet       () const;
          inline Cell*              getCell      () const;
                 Cell*              getOwnerCell () const;
          inline Instance*          getInstance  () const;
          inline Direction          getDirection () const;
          inline Point              getPosition  () const;
          inline Type               getType      () const;
          void  toXml ( ostream& stream ) const; 

      public:
          void  setNet       ( Net* );
          void  setNet       ( const std::string& );
   inline void  setDirection ( Direction );
          void  setPosition  ( const Point& );
          void  setPosition  ( int x, int y );

           static     Term* fromXml(Cell*, xmlTextReaderPtr);


      private :
          void*         owner_;
          std::string   name_;
          Direction     direction_;
          Type          type_;
          Net*          net_;
          NodeTerm      node_;


    };

// Vérifie si le terme est de type interne.
inline bool               Term::isInternal   () const {return type_==Internal;}
// Vérifie si le terme est de type externe.
inline bool               Term::isExternal   () const {return type_==External;}
// Renvoie le nom du terme.
inline const std::string& Term::getName      () const {return name_ ;}
// Renvoie un pointeur vers le nœud associé au terme
inline Node*              Term::getNode      () {return &node_;}
// Renvoie un pointeur vers le net associé au terme.
inline Net*               Term::getNet       () const {return net_;}
// Renvoie un pointeur vers la cellule associée si le terme est externe, sinon NULL.
inline Cell*              Term::getCell      () const {return (type_==External) ? static_cast<Cell*>(owner_) : NULL ;}
    // Renvoie un pointeur vers l'instance  associée si le terme est interne, sinon NULL.
inline Instance*          Term::getInstance  () const {return (type_==Internal) ? static_cast<Instance*>(owner_): NULL ;}
// Renvoie la direction du terme
inline Term::Direction          Term::getDirection () const {return direction_;}
// Renvoie la position du terme 
inline Point             Term::getPosition  () const {return node_.getPosition();}
// Renvoie le type du terme 
inline Term::Type               Term::getType      () const {return type_;}
// Définit la direction du terme.
inline void  Term::setDirection (Term::Direction set_dir) {direction_ = set_dir;}

}

#endif // NETLIST_TERM_H_INCLUDED
