#include<QModelIndexList>

#include "CellsLib.h"
#include "CellViewer.h"
#include "CellsModel.h"
#include <QHBoxLayout>
#include <QVBoxLayout>
namespace Netlist {

CellsLib::CellsLib( QWidget* parent) : 
	QWidget (parent)
	,cellViewer_ (NULL) 
	,baseModel_ (new CellsModel(this))
	, view_ (new QTableView(this))
	, load_ (new QPushButton(this))
{
	setAttribute (Qt::WA_QuitOnClose,false);
	setAttribute (Qt::WA_DeleteOnClose,false);
	setContextMenuPolicy (Qt::ActionsContextMenu);
	view_->setShowGrid(false);
	view_->setAlternatingRowColors(true);
	view_->setSelectionBehavior(QAbstractItemView::SelectRows );
	view_->setSelectionMode(QAbstractItemView::SingleSelection );
	view_->setSortingEnabled(true);
	view_->setModel(baseModel_);
	QHeaderView* horizontalHeader = view_->horizontalHeader();
	horizontalHeader->setDefaultAlignment(Qt::AlignHCenter);
	//horizontalHeader->setMinimumSectionSize(300);
	view_->resizeColumnsToContents();
	horizontalHeader->setStretchLastSection(true);
	QHeaderView* verticalHeader = view_->verticalHeader ();
	verticalHeader->setVisible ( false );
	load_->setText ("Load");

	QVBoxLayout * vLayout = new QVBoxLayout ();
	vLayout -> setSizeConstraint ( QLayout :: SetFixedSize );
	vLayout -> addWidget ( view_ );
	vLayout -> addWidget ( load_ );
	setLayout ( vLayout );


	connect(load_,SIGNAL(clicked()), this , SLOT ( load ()) );
}


void CellsLib::setCellViewer( CellViewer* new_cellviewer)
{
	cellViewer_ = new_cellviewer;
	connect(cellViewer_,SIGNAL(cellLoaded()), baseModel_ , SLOT(updateDatas()));
}

int CellsLib::getSelectedRow() const
{
	QModelIndexList selecteds = view_->selectionModel()->selection().indexes();
	if ( selecteds.empty()) return -1;
	return selecteds.first().row();

}

void CellsLib::load()
{
	int selectedRow = getSelectedRow();
	if ( selectedRow < 0) return ;
	cellViewer_->setCell(baseModel_->getModel (selectedRow ));
	
}

inline CellsModel* CellsLib::getBaseModel(){return baseModel_;}


}