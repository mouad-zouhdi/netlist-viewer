
#ifndef NETLIST_OpenCellDialog_H
#define NETLIST_OpenCellDialog_H

#include <iostream>
#include <vector>
#include <QDialog>
#include <QString>
#include <QLineEdit>
#include <QWidget>

namespace Netlist {


class OpenCellDialog : public QDialog {
  Q_OBJECT ;
  public :
    OpenCellDialog ( QWidget * parent = NULL );
    static bool run ( QString & name );
    const QString getCellName () const ;
    void setCellName ( const QString & );
  protected :
    QLineEdit* lineEdit_ ;
};


}  // Netlist namespace.

#endif  // NETLIST_OpenCellDialog_H
