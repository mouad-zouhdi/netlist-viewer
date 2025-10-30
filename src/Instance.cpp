#include "Instance.h"
#include "Cell.h"
#include "Term.h"
#include "Net.h"
#include "Shape.h"
#include <algorithm>

namespace Netlist {

// Constructeur qui initialise une instance avec son propriétaire, son modèle et son nom, 
// ajoute l'instance au propriétaire et crée les Term associés au modèle.
Instance::Instance(Cell* owner, Cell* model, const std::string& name) : owner_(owner), masterCell_(model), name_(name), terms_()
{
    for (vector<Term*>::const_iterator it = masterCell_->getTerms().begin(); it != masterCell_->getTerms().end(); ++it)
    {
        new Term(this, *it);
    }
    owner_->add(this);
}

// Destructeur : libère automatiquement la mémoire des termes car ils sont gérés par le vector.
Instance::~Instance() 
{
    for(vector<Term*>::iterator it = terms_.begin(); it != terms_.end(); ++it) delete *it;

    owner_->remove(this);
}

// Retourne le nom de l'instance.
const std::string& Instance::getName() const 
{
    return name_;
}

// Retourne la cellule modèle associée à l'instance.
Cell* Instance::getMasterCell() const 
{
    return masterCell_;
}

// Retourne la cellule propriétaire de l'instance.
Cell* Instance::getCell() const 
{
    return owner_;
}

// Retourne la liste des termes associés à l'instance.
const std::vector<Term*>& Instance::getTerms() const 
{
    return terms_;
}

// Recherche et retourne un terme dont le nom correspond à celui donné.
Term* Instance::getTerm(const std::string& target_name) const 
{
    for (std::vector<Term*>::const_iterator iter = terms_.begin(); iter < terms_.end(); iter++) 
    {
        if (target_name == (*iter)->getName()) {
            return *iter;
        }
    }
    return NULL;
}

// Retourne la position de l'instance.
Point Instance::getPosition() const 
{
    return position_;
}

// Connecte un terme de l'instance à un réseau donné si le nom correspond.
bool Instance::connect(const std::string& name, Net* target_Net) 
{
    for (std::vector<Term*>::iterator iter = terms_.begin(); iter < terms_.end(); iter++) 
    {
        if (name == (*iter)->getName()) 
        {
            (*iter)->setNet(target_Net);
            return true;
        }
    }
    return false;
}

// Ajoute un terme à la liste des termes de l'instance.
void Instance::add(Term* new_term) 
{
    terms_.push_back(new_term);
}

// Retire un terme spécifique de la liste des termes de l'instance.
void Instance::remove(Term* term_to_remove) 
{
    std::vector<Term*>::iterator iter = std::find(terms_.begin(), terms_.end(), term_to_remove);
    if (iter != terms_.end()) 
    {
        terms_.erase(iter);
    }
}

// Définit une nouvelle position pour l'instance à partir d'un Point passé en paramètre et met a jour la position de ses termes.
void Instance::setPosition(const Point& new_position)
{
    int x_Term, y_Term;

    position_ = new_position;
   
    for (std::vector<Term*>::iterator iter = terms_.begin(); iter < terms_.end(); iter++)
    {
        x_Term = masterCell_->getSymbol()->getTermPosition(*iter).getX() + new_position.getX();
        y_Term = masterCell_->getSymbol()->getTermPosition(*iter).getY() + new_position.getY();
        (*iter)->setPosition(x_Term, y_Term);
    }
}

// Définit une nouvelle position pour l'instance à partir de coordonnées x et y passé en paramètre et met a jour la position de ses termes.
void Instance::setPosition(int x, int y)
{
    int x_Term, y_Term;

    position_.setX(x);
    position_.setY(y);
int i = 0;
    for (std::vector<Term*>::iterator iter = terms_.begin(); iter < terms_.end(); iter++)
    {
        i++;
        x_Term = masterCell_->getSymbol()->getTermPosition(*iter).getX() + x;
        y_Term = masterCell_->getSymbol()->getTermPosition(*iter).getY() + y;
        (*iter)->setPosition(x_Term, y_Term);
        //cerr <<"x"<< masterCell_->getSymbol()->getTermPosition(*iter).getX() <<" y"<<masterCell_->getSymbol()->getTermPosition(*iter).getY()<<" " << (*iter)->getName()
        //<<" " << masterCell_->getName()<< endl;

        //cerr <<"x"<< x <<" y"<< y << i << endl;

    }
}
// Génère un flux XML associé aux informations d'une Instance au format XML 
void Instance::toXml(std::ostream& stream) const 
{

    stream << indent << "<instance name=\"" << name_ << "\" mastercell=\"" << masterCell_->getName() 
           << "\" x=\"" << position_.getX() << "\" y=\"" << position_.getY() << "\"/>" << endl;
}

//Génère une Instance en fonction de la ligne associée d'un fichier XML
Instance* Instance::fromXml(Cell* cell, xmlTextReaderPtr reader){

    // Lecture des attributs
    const xmlChar* name = xmlTextReaderConstString(reader, (const xmlChar*)"name" );
    const xmlChar* mastercell = xmlTextReaderConstString(reader, (const xmlChar*)"mastercell" );
    string Instname = xmlCharToString(xmlTextReaderGetAttribute(reader,name));
    string Instmastercell  = xmlCharToString(xmlTextReaderGetAttribute(reader,mastercell));
    int x = 0;
    int y = 0;
    xmlGetIntAttribute (reader,"x",x);
    xmlGetIntAttribute (reader,"y",y);
    
    // Si les attributs sont présents, on retourne la classe Instance associée à la ligne, sinon on retourne NULL  
    if (!Instname.empty() || !Instmastercell.empty()){
        Cell* master = Cell::find(xmlCharToString(xmlTextReaderGetAttribute (reader, mastercell)));
        Instance* instance = new Instance(cell, master,Instname);
        instance->setPosition(x,y);
        return instance;
    }
    else {
        return NULL;
    }
    
}
}

