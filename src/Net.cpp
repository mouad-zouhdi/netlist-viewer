#include "Net.h"
#include "Cell.h"
#include "Node.h"
#include "Line.h"

namespace Netlist {
using namespace std;
// Constructeur de la classe Net
Net::Net     ( Cell* temp, const std::string& name,  Term::Type type):
owner_(temp),
name_(name),
id_(temp->newNetId()),
type_(type),
nodes_()
{
  // Ajoute le Net associé à la cellule 
  owner_->add(this);
}

// Déstructeur de la classe Net
Net::~Net     ()
{
  // Supprime le Net associé à la cellule 
    (owner_)->remove(this);
}
// Renvoie la cellule associée au net
Cell*                     Net::getCell       () const {return owner_;}

// Renvoie le nom du Net
const std::string&        Net::getName       () const {return name_;}

// Renvoie l'ID du Net
unsigned int              Net::getId         () const {return id_;}

// Renvoie le type du Net
Term::Type                Net::getType       () const {return type_;}

// Renvoie le vecteur des nœuds associés au réseau.
const std::vector<Node*>& Net::getNodes      () const {return nodes_;}

// Renvoie le vecteur des Lines associés au réseau.

// Renvoie l'id du noeud vide dans le vecteur de noeud
size_t                    Net::getFreeNodeId () const
{
  for( size_t i = 0; i<nodes_.size(); ++i){
    if(nodes_[i]==NULL)
      // Retourne l'index du premier noeud vide
      return i;
  }
  // Retourne la taille du vecteur si aucun noeud vide
  return nodes_.size();
  
}

// Renvoie le Node associé à l'id donné
Node* Net::getNode(int id) const {return nodes_[id];}
// Ajoute un Line au Net
void  Net::add ( Line* line )
{ if (line) lines_.push_back( line ); }

// Ajoute un nœud au Net
void  Net::add    ( Node* node )
{

  if(not node) return;

  size_t id = node->getId();

  if(id == Node::noid){
    id = getFreeNodeId();
    node->setId(id);
  }

  if(id<nodes_.size()){

    if(nodes_[id] != NULL){
      cerr<<"Node::add() overwritting"<<id<<endl;
      nodes_[id]->setId(Node::noid); 
    }

    nodes_[id] = node;
  }
  else{
    for(size_t i = nodes_.size(); i < id; ++i)
      nodes_.push_back(NULL);
    nodes_.push_back(node);  

  }
}
// Supprime un line du Net
bool  Net::remove ( Line* line )
{
  if (line) {
    for ( vector<Line*>::iterator il = lines_.begin(); il != lines_.end() ; ++il ) {
      if (*il == line) {
        lines_.erase( il );
        return true;
      }
    }
  }
  return false;
}

// Supprime un nœud du Net
bool  Net::remove ( Node* node)
{
  // on parcours la table des vecteurs pour trouver le noeud à supprimer
  for(vector<Node*>::iterator it = nodes_.begin(); it != nodes_.end(); ++it)
    if(*it == node){
      // Supprime le nœud en le mettant NULL
      *it = NULL;
      // Retourne vrai si le nœud a bien été supprimé
      return true;

    }
  // Retourne faux si le nœud n'existe pas
  return false;

}

// Génère un flux XML associé aux informations d'un Net au format XML 
void Net::toXml(ostream& stream) const {
  
    stream<<indent<<"<net name=\"" << name_ << "\" type=\"" << Term::toString(type_) << "\">" << endl;
            
    // Parcours des nodes associées au réseau (net)
    for (vector<Node*>::const_iterator it = nodes_.begin(); it != nodes_.end(); ++it) {
        if (*it) {  // Vérifie que l'objet node n'est pas NULL
            stream<<indent; 
            (*it)->toXml(stream);
        }
    }

    // Parcours des lignes associées au réseau (net)
    for (vector<Line*>::const_iterator it = lines_.begin(); it != lines_.end(); ++it) {
        if (*it) {  // Vérifie que l'objet line n'est pas NULL
            stream<<indent; 
            (*it)->toXml(stream);
        }
    }
    stream<<indent<<"</net>"<< endl;
}

//Génère les net et leurs nodes et lignes associées à partir d'un fichier XML
Net* Net::fromXml(Cell* cell, xmlTextReaderPtr reader) {

    const xmlChar* netTag = xmlTextReaderConstString(reader, (const xmlChar*)"net");
    const xmlChar* nodeTag= xmlTextReaderConstString(reader, (const xmlChar*)"node");
    const xmlChar* lineTag= xmlTextReaderConstString(reader, (const xmlChar*)"line");


    // Vérification de la balise du début du <net>
    if (xmlTextReaderNodeType(reader) != XML_READER_TYPE_ELEMENT || xmlTextReaderConstLocalName(reader) != netTag) {
        cerr << "[ERROR] Net::fromXml(): Expected <net> tag, got <" << xmlTextReaderConstLocalName(reader) <<">"<<endl;
        return NULL;
    }

    // Lecture des attributs (nom et type)
    const xmlChar* name = xmlTextReaderConstString(reader, (const xmlChar*)"name");
    const xmlChar* type = xmlTextReaderConstString(reader, (const xmlChar*)"type");
    string netName = xmlCharToString(xmlTextReaderGetAttribute(reader, name));
    string netType = xmlCharToString(xmlTextReaderGetAttribute(reader, type));

    // Création du Net
    Net* net = new Net(cell, netName, Term::toType(netType));

    // Vérifie si les attributs du net sont présents
    if (netName.empty() || netType.empty()) {
        return NULL;
    }

    // Lire les nœuds et les lines du net
    while ( true ) {
      int status = xmlTextReaderRead(reader);
      if (status != 1) {
        if (status != 0) {
          cerr << "[ERROR] Net::fromXml(): Unexpected termination of the XML parser." << endl;
        }
        break;

      }
      
      // Ignorer les commentaires et espaces blancs
      switch ( xmlTextReaderNodeType(reader) ) {
        case XML_READER_TYPE_COMMENT:
        case XML_READER_TYPE_WHITESPACE:
        case XML_READER_TYPE_SIGNIFICANT_WHITESPACE:
          continue;
      }
        const xmlChar* nodename = xmlTextReaderConstLocalName( reader );
        
      // Lecture des nodes
      if(nodename == nodeTag){
          if (!Node::fromXml(net, reader)) {
              cerr << "[ERROR] Failed to parse node element in Net::fromXml." << endl;
              return NULL;
          }
      }

      // Lecture des lines
      if(nodename == lineTag){
          if (!Line::fromXml(net, reader)) {
              cerr << "[ERROR] Failed to parse node element in Net::fromXml." << endl;
              return NULL;
          }
      }

    // Vérification de la balise du début du </net>
      if ((xmlTextReaderNodeType(reader) == XML_READER_TYPE_END_ELEMENT) && (xmlTextReaderConstLocalName(reader) == netTag)) 
          break;
      
        
    }
    return net;

}
}
