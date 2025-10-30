#ifndef NETLIST_CellsLib_H
#define NETLIST_CellsLib_H

#include <iostream>
#include <vector>
#include <QDialog>
#include <QTableView>
#include <QPushButton>
#include <QWidget>
#include <QHeaderView>

namespace Netlist {

class CellViewer;
class CellsModel;


class CellsLib : public QWidget {
    Q_OBJECT;
  public:
                       CellsLib       ( QWidget* parent=NULL );
           void        setCellViewer  ( CellViewer* );
           int         getSelectedRow () const;
    inline CellsModel* getBaseModel   ();
  public slots:
           void        load           ();
  private:
    CellViewer*  cellViewer_;
    CellsModel*  baseModel_;
    QTableView*  view_;
    QPushButton* load_;
};

}

#endif  // NETLIST_CellsLib_H