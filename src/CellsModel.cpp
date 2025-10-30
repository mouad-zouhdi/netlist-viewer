#include "CellsModel.h"
#include "Cell.h"
#include <iostream>

namespace Netlist {
CellsModel :: CellsModel ( QObject * parent ): QAbstractTableModel ( parent )
{ }

CellsModel ::~CellsModel ()
{ }


int CellsModel::rowCount (const QModelIndex & parent) const
{ 
	//std::cout<<Cell::getAllCells().size ()<<std::endl; 
	return Cell::getAllCells().size (); }

int CellsModel::columnCount(const QModelIndex & parent ) const
{ return 1; }

QVariant CellsModel::data( const QModelIndex & index, int role ) const
{
	if (not index . isValid ()) return QVariant ();
	if ( role == Qt :: DisplayRole ) {
		int row = index.row ();
		return Cell::getAllCells()[ row ]-> getName().c_str ();
	}
	return QVariant ();
}

QVariant CellsModel :: headerData ( int section, Qt :: Orientation orientation, int role ) const
{
	if ( orientation == Qt :: Vertical ) return QVariant ();
	if ( role != Qt :: DisplayRole ) return QVariant ();
	return "Cell" ;

}

Cell * CellsModel :: getModel ( int row )
{
	if ( row >= ( int ) Cell::getAllCells().size ()) return NULL ;
	return Cell::getAllCells()[ row ];
}

void CellsModel::updateDatas()
{
	emit layoutAboutToBeChanged();
	emit layoutChanged();

}


}