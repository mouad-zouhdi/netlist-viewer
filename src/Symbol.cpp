// -*- explicit-buffer-name: "Node.cpp<M1-MOBJ/7>" -*-


#include "Symbol.h"
#include "Term.h"
#include "Cell.h"
#include "Shape.h"



namespace Netlist {

  using namespace std;

// Constructeur de Symbol
Symbol::Symbol(Cell* cell) 
: owner_(cell) {}

// Destructeur de Symbol
Symbol::~Symbol() { while ( not shapes_.empty() ) delete *shapes_.begin();}

// Constructeur par copie 
Symbol::Symbol(const Symbol& other)
: owner_(other.owner_), shapes_(other.shapes_) {}
// Surcharge opérateur =
Symbol& Symbol::operator=(const Symbol& other) {
    // supprimer tout les formes
    for (vector<Shape*>::iterator it = shapes_.begin(); it != shapes_.end(); ++it) 
        delete *it;  
    shapes_.clear();  

    // Copier cell
    owner_ = other.owner_;

    // Copier chaque forme
    for (vector<Shape*>::const_iterator it = other.shapes_.begin(); it != other.shapes_.end(); ++it) {
        if (*it) {
            if (dynamic_cast<const LineShape*>(*it)) {
                // Copie un LineShape
                const LineShape* lineShape = dynamic_cast<const LineShape*>(*it);
                shapes_.push_back(new LineShape(*lineShape));  
            } 
            else if (dynamic_cast<const BoxShape*>(*it)) {
                // Copie un BoxShape
                const BoxShape* boxShape = dynamic_cast<const BoxShape*>(*it);
                shapes_.push_back(new BoxShape(*boxShape));  
            } 
            else if (dynamic_cast<const EllipseShape*>(*it)) {
                // Copie un EllipseShape
                const EllipseShape* ellipseShape = dynamic_cast<const EllipseShape*>(*it);
                shapes_.push_back(new EllipseShape(*ellipseShape));  
            } 
            else if (dynamic_cast<const ArcShape*>(*it)) {
                // Copie un ArcShape
                const ArcShape* arcShape = dynamic_cast<const ArcShape*>(*it);
                shapes_.push_back(new ArcShape(*arcShape));  
            } 
            else if (dynamic_cast<const TermShape*>(*it)) {
                // Copie un TermShape
                const TermShape* termShape = dynamic_cast<const TermShape*>(*it);
                shapes_.push_back(new TermShape(*termShape));  
            }
        }
    }
    
    return *this;  
}

Box Symbol::getBoundingBox() const {
  Box bb;
  for(vector<Shape*>::const_iterator it = shapes_.begin(); it != shapes_.end(); ++it){

    bb.merge((*it)->getBoundingBox()); 
  }
  return bb;
} 
TermShape* Symbol::getTermShape(Term* term) const {
    for (vector<Shape*>::const_iterator it = shapes_.begin(); it != shapes_.end(); ++it) {
        TermShape* termShape = dynamic_cast<TermShape*>(*it);

        if (termShape and termShape->getTerm()->getName()==term->getName()) {
            return termShape;
        }
    }
    return NULL;
}
Point Symbol::getTermPosition(Term* term) const {
  TermShape* termShape = getTermShape(term);
    if (termShape ) {
      return Point(termShape->getX(), termShape->getY());
    }
    return Point(0, 0); 
}

// Méthode add
void Symbol::add(Shape* shape) {
  if (shape) // Vérifie que l'objet shape n'est pas NULL
    shapes_.push_back(shape);
}

// Méthode remove
void Symbol::remove(Shape* shape) {
    for ( vector<Shape*>::iterator iterm=shapes_.begin() ; iterm != shapes_.end() ; ++iterm ) {
      if (*iterm == shape) shapes_.erase( iterm );
    }
}

// Génère un flux XML associé aux informations d'un symbol au format XML 
void Symbol::toXml(std::ostream& stream) const {
    stream<<indent<<"<symbol>" << endl;

    // Parcours des Shapes associées aux Symbol 
    for (vector<Shape*>::const_iterator it = shapes_.begin(); it != shapes_.end(); ++it) {
        if (*it){   // Vérifie que l'objet shape n'est pas NULL
            stream<<indent;
            (*it)->toXml(stream);
        }
    }
    stream<<indent<<"</symbol>"<< endl;
}
//Génère les shapes associées aux symbol à partir d'un fichier XML
Symbol* Symbol::fromXml(Cell* cell, xmlTextReaderPtr reader) {

    const xmlChar* symbolTag    = xmlTextReaderConstString( reader, (const xmlChar*)"symbol" );
    // Récupération du symbol de la cell
    Symbol* symbol = cell->getSymbol();

    // Lire les Shapes
    while (true) {
        int status = xmlTextReaderRead(reader);
        if (status != 1) {
            if (status != 0) {
                cerr << "[ERROR] Symbol::fromXml(): Unexpected termination of the XML parser." << endl;
            }
            break;
        }
        // Ignorer les commentaires et espaces blancs
        switch (xmlTextReaderNodeType(reader)) {
            case XML_READER_TYPE_COMMENT:
            case XML_READER_TYPE_WHITESPACE:
            case XML_READER_TYPE_SIGNIFICANT_WHITESPACE:
                continue;
        }
        const xmlChar* nodeName = xmlTextReaderConstLocalName(reader);

        // Vérification de la balise de fin du </symbol>
        if (xmlTextReaderNodeType(reader) == XML_READER_TYPE_END_ELEMENT && nodeName == symbolTag) 
            break; 
        // Lecture des Shapes
        Shape::fromXml(symbol, reader);
    }
 
    
    return symbol;
}

}  // Netlist namespace.
