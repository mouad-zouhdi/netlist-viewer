// -*- explicit-buffer-name: "Main.cpp<M1-MOBJ/7>" -*-

#include <string>
#include <sstream>
#include <iostream>
#include <memory>
using namespace std;

#include "Term.h"
#include "Net.h"
#include "Instance.h"
#include "Cell.h"
using namespace Netlist;

#include <QApplication>
#include <QtGui>
#include "CellViewer.h"
#include <exception>

class Error : public std :: exception {
  private :
    std :: string message_ ;
  public :
    Error ( string message ) throw () { message_ = message ; };
  public :
    ~ Error () throw () {};
  public :
    const char * what () const throw ()
      { return message_ . c_str (); };
};
int main ( int argc, char* argv[] )
{
  QApplication* qa = new QApplication ( argc , argv );
  CellViewer* viewer = new CellViewer ();  
  cout << "Chargement des modeles..." << endl;
  Cell::load( "vdd" );
  Cell::load( "gnd" );
  Cell::load( "TransistorN" );
  Cell::load( "TransistorP" );
  Cell::load( "and2" );
  Cell* or2      = Cell::load( "or2" );
  Cell::load( "xor2" );
  Cell* halfadder = Cell::load( "halfadder" );
  or2->toXml(cout);
  halfadder->toXml(cout);
  viewer -> setCell (halfadder);
  viewer -> show ();
  int rvalue = qa -> exec ();
  delete qa ;
  return rvalue ;
}
