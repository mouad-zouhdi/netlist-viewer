#include "Term.h"
#include "Net.h"
#include "Cell.h"
#include "Instance.h"

namespace Netlist {

// Convertit un type de terme en chaîne de caractères
std::string  Term::toString    (Term::Type type)
{
        switch (type) {
        case Internal: return "Internal"; break;
        case External: return "External"; break;
        default: return "Unknown"; break;
        }
}

// Convertit une direction de terme en chaîne de caractères.
std::string  Term::toString    (Term::Direction direction)
{
        switch (direction) {
        case In: return "In"; break;
        case Out: return "Out"; break;
        case Inout: return "Inout"; break;
        case Tristate: return "Tristate"; break;
        case Transcv: return "Transcv"; break;
        case Unknown: return "Unknown"; break;
        default: return "Unknown"; break;
        }
}

// Convertit une chaîne de caractères en Type de terme
 Term::Type    Term::toType ( std::string totype)
{
    if (totype == "Internal") {return Internal;}
    else{return External;}
}

// Convertit une chaîne de caractères en direction de terme
Term::Direction Term::toDirection(const std::string todir)
{
    if (todir == "In") {return In;}
    else if (todir == "Out") {return Out;}
    else if (todir == "Inout") {return Inout;}
    else if (todir == "Tristate") {return Tristate;}
    else if (todir == "Transcv") {return Transcv;}
    else {return Unknown;}
}

// Constructeur pour un terme associé à une cellule (External) 
Term::Term (Cell* temp, const std::string& name, Term::Direction dir):
    owner_(temp),
    name_(name),
    direction_(dir),
    type_(External),
    net_(NULL),
    node_(this)
{
    // Ajoute le terme à la cellule
    static_cast<Cell*> (owner_)->add(this);
}

// Constructeur pour un terme associé à une instance (Internal) 
Term::Term ( Instance* temp, const Term* modelTerm ):

    owner_(temp),
    name_(modelTerm->getName()),
    direction_(modelTerm->getDirection()),
    type_(Internal),
    net_(NULL),
    node_(this)
{
    // Ajoute le terme à l'instance
    static_cast<Instance*> (owner_)->add(this);
}

// Destructeur pour le terme.
Term::~Term ()
{
    // Supprime le nœud du terme s'il existe.
    if(net_!=NULL){
        net_->remove(&node_);
    }
    
    if (isInternal ())
        // Supprime le terme associé à une instance
        static_cast<Instance*> (owner_)->remove(this);

        
    else
        // Supprime le terme associé à une cellule
        static_cast<Cell*> (owner_)->remove(this);
}

// Renvoie un pointeur vers la cellule propriétaire 
Cell*              Term::getOwnerCell () const
{
    if (isExternal())
        return static_cast<Cell*>(owner_);
    // Renvoie la cellule propriétaire associée à l'instance.
    return static_cast<Instance*>(owner_)->Instance::getCell();
}

// Définit le net associé au terme.
void  Term::setNet       ( Net* net)
{
    if(not net){
        net_->remove(&node_);
        net_ = NULL;
        return;
    }

    net_ = net;// Associe le Net
    net_->add(&node_); // Ajoute le nœud au Net
}

// Crée un nouveau net avec le nom précisé en paramètre et l'associe au terme. Associe ensuite le node du terme à ce net.
void  Term::setNet       ( const std::string& name)
{
    setNet(getOwnerCell()->getNet(name));
}

// Définit la position du terme à l'aide de l'objet Point.
void  Term::setPosition  ( const Point& new_P)
{
    node_.setPosition(new_P);
}

// Définit la position du terme en utilisant des coordonnées x et y
void  Term::setPosition  ( int x, int y )
{
    node_.setPosition(Point(x,y));
}

// Génère un flux XML associé aux informations d'un terme au format XML 
void  Term::toXml ( ostream& stream ) const
{    
    stream <<indent<<"<term name=\""<< name_ <<"\" direction=\""<< toString(direction_)<<"\" x=\""<< node_.getPosition().getX() << "\" y=\""<< node_.getPosition().getY() <<"\"/>"<<endl;
}

//Génère Term en fonction de la ligne associée d'un fichier XML
Term* Term::fromXml(Cell* cell, xmlTextReaderPtr textread){

    // Lecture des attributs
    const xmlChar* name = xmlTextReaderConstString(textread, (const xmlChar*)"name" );
    const xmlChar* direction = xmlTextReaderConstString(textread, (const xmlChar*)"direction" );
    string termName = xmlCharToString(xmlTextReaderGetAttribute (textread, name));
    string termDirection = xmlCharToString(xmlTextReaderGetAttribute (textread, direction));
    int x = 0;
    int y = 0;
    xmlGetIntAttribute (textread,"x",x);
    xmlGetIntAttribute (textread,"y",y);

    // Si les attributs sont présents, on retourne la classe Term associée à la ligne, sinon on retourne NULL  
    if (!termName.empty() || !termDirection.empty())
    {
        Term* term = new Term(cell, termName,toDirection(termDirection));
        term->setPosition(x,y);
        return term;
    }
    else
    {
        return NULL;
    }
}

}
