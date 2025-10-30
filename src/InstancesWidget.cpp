#include "InstancesWidget.h"
#include "CellViewer.h"
#include "InstancesModel.h"
#include "Cell.h"
#include <QHBoxLayout>
#include <QVBoxLayout>

namespace Netlist {

InstancesWidget::InstancesWidget (QWidget * parent)
: QWidget (parent)
, cellViewer_ (NULL)
, baseModel_ (new InstancesModel(this))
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

int InstancesWidget::getSelectedRow()const
{
	QModelIndexList selecteds = view_->selectionModel()->selection().indexes();
	if ( selecteds.empty()) return -1;
	return selecteds.first().row();
}

void InstancesWidget::load()
{
	int selectedRow = getSelectedRow();
	if ( selectedRow < 0) return ;
	cellViewer_->setCell (baseModel_->getModel ( selectedRow ) );
	
}

void  InstancesWidget::setCellViewer( CellViewer* new_cellviewer)
{
	cellViewer_ = new_cellviewer;
}
void InstancesWidget::setCell ( Cell* new_cell) {baseModel_->setCell(new_cell);}


}
