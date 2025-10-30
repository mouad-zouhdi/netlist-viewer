#ifndef NETLIST_CellViewer_H
#define NETLIST_CellViewer_H

#include <iostream>
#include <vector>
#include <QDialog>
#include <QMainWindow>
#include <QMenuBar>
#include "OpenCellDialog.h"
#include <QAbstractTableModel>
#include <QWidget>

namespace Netlist {

class Cell;
class SaveCellDialog;
class CellWidget;
class CellsLib;
class InstancesWidget;

class CellViewer : public QMainWindow {
    Q_OBJECT;
  public:
                      CellViewer          ( QWidget* parent=NULL );
    //virtual          ~CellViewer          ();
            Cell*     getCell             () const;
    inline  CellsLib* getCellsLib         ();  // TME9+.
  signals : 
            void      cellLoaded          ();
  public slots:
            void      setCell             ( Cell* );
            void      saveCell            ();
            void      openCell            ();
            void      showCellsLib        ();  // TME9+.
            void      showInstancesWidget ();  // TME9+.
            void      saveImage           ();
  private:
    CellWidget*      cellWidget_;
    CellsLib*        cellsLib_;         // TME9+.
    InstancesWidget* instancesWidget_;  // TME9+.
    SaveCellDialog*  saveCellDialog_;
};

inline  CellsLib* CellViewer :: getCellsLib() { return cellsLib_; }



}

#endif  // NETLIST_CellViewer_H