
#ifndef NETLIST_InstancesWidget_H
#define NETLIST_InstancesWidget_H

#include <QWidget>
#include <iostream>
#include <vector>
#include <QDialog>
#include <QTableView>
#include <QPushButton>
#include <QHeaderView>
#include <QModelIndexList>

namespace Netlist {

class CellViewer;
class InstancesModel;
class Cell;
class InstancesWidget : public QWidget {
    Q_OBJECT;
  public:
                  InstancesWidget ( QWidget* parent=NULL );
            void  setCellViewer   ( CellViewer* );
            int   getSelectedRow  () const;
      void  setCell         ( Cell* );
  public slots:
            void  load            ();
  private:
            CellViewer*     cellViewer_;
            InstancesModel* baseModel_;
            QTableView*     view_;
            QPushButton*    load_;
};


}

#endif  // NETLIST_InstancesWidget_H