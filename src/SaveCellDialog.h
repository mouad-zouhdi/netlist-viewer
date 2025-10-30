
#ifndef NETLIST_SaveCellDialog_H
#define NETLIST_SaveCellDialog_H

#include <iostream>
#include <vector>
#include <QDialog>
#include <QString>
#include <QLineEdit>
#include <QWidget>
namespace Netlist {


class SaveCellDialog : public QDialog {
  Q_OBJECT ;
  public :
    SaveCellDialog ( QWidget * parent = NULL );
    bool run ( QString & name );
    const QString getCellName () const ;
    void setCellName ( const QString & );
  protected :
    QLineEdit* lineEdit_ ;
};


}  // Netlist namespace.

#endif  // NETLIST_SaveCellDialog_H
