#include "CellViewer.h"
#include "Cell.h"
#include "SaveCellDialog.h"
#include "CellWidget.h"
#include "CellsModel.h"
#include "CellsLib.h"
#include "InstancesWidget.h"
#include <QFileDialog>  // Pour QFileDialog
#include <QMessageBox>   // Pour QMessageBox


namespace Netlist {

CellViewer :: CellViewer ( QWidget * parent ) : QMainWindow ( parent ), cellWidget_ ( NULL ),cellsLib_( NULL ),instancesWidget_( NULL ), saveCellDialog_ ( NULL )
{
	cellsLib_ = new CellsLib(NULL);
	cellsLib_->setCellViewer(this);

	instancesWidget_ = new InstancesWidget(NULL);
	instancesWidget_->setCellViewer(this);

	cellWidget_ = new CellWidget ();
	saveCellDialog_ = new SaveCellDialog ( this );
	setCentralWidget (cellWidget_);
	QMenu* fileMenu = menuBar () -> addMenu ("&File");
	QAction* action = new QAction ("& Save As",this);
	action -> setStatusTip ("Save to disk ( rename ) the Cell");
	action -> setShortcut (QKeySequence ( "CTRL+S" ) );
	action -> setVisible (true );
	fileMenu -> addAction (action );
	connect ( action , SIGNAL (triggered ()) , this , SLOT ( saveCell ()) );

	action = new QAction (QIcon::fromTheme("document-open"),"& Open",this);
	action -> setStatusTip ("open to cell from disk");
	action -> setShortcut (QKeySequence ("CTRL+O"));
	action -> setVisible ( true );
	fileMenu -> addAction ( action );
	connect ( action , SIGNAL ( triggered ()) , this , SLOT (openCell()));

	action = new QAction ("&Cell list",this);
	action -> setStatusTip ("print all cell");
	action -> setVisible ( true );
	fileMenu -> addAction ( action );
	connect ( action , SIGNAL ( triggered ()) , this , SLOT (showCellsLib()));

	action = new QAction ("&Instance list",this);
	action -> setStatusTip ("print all instance of the cell");
	action -> setVisible ( true );
	fileMenu -> addAction ( action );
	connect ( action , SIGNAL ( triggered ()) , this , SLOT (showInstancesWidget()));

	action = new QAction (QIcon::fromTheme("application-exit"), "&Quit",this);
	action -> setStatusTip ("Exit the Netlist Viewer");
	action -> setShortcut ( QKeySequence ("CTRL+Q"));
	action -> setVisible ( true );
	fileMenu -> addAction ( action );
	connect ( action , SIGNAL ( triggered ()) , this , SLOT ( close ()) );


    // Créer un nouveau menu "outils"
    QMenu* outilMenu = menuBar()->addMenu("&Tools");

    // Action pour enregistrer l'image du dessin
    action = new QAction(QIcon("../resources/icon/save.png"), "&Save Image", this);  // Icône ajoutée
    //action = new QAction(QIcon::fromTheme("document-save"), "&Save Image", this); 
    action->setStatusTip("Save the current drawing as an image (JPG/PNG)");
    action->setVisible(true);
    outilMenu->addAction(action);
    connect(action, SIGNAL(triggered()), this, SLOT(saveImage()));

	action = new QAction (QIcon("../resources/icon/zoomin.png"),"&Zoom In",this);
	action -> setStatusTip ("Zoom in the current drawing ");
	action -> setShortcut (QKeySequence ("+"));

	action -> setVisible ( true );
	outilMenu -> addAction ( action );
	connect ( action , SIGNAL ( triggered ()) , cellWidget_ , SLOT (zoomIn()));

	action = new QAction (QIcon("../resources/icon/zoomout.png"),"&Zoom Out",this);
	action -> setStatusTip ("Zoom out the current drawing");
	action -> setShortcut (QKeySequence ("-"));

	action -> setVisible ( true );
	outilMenu -> addAction ( action );
	connect ( action , SIGNAL ( triggered ()) , cellWidget_ , SLOT (zoomOut()));

	action = new QAction ("&Zoom Default",this);
	action -> setStatusTip ("Default Zoom");
	action -> setShortcut (QKeySequence ("d"));

	action -> setVisible ( true );
	outilMenu -> addAction ( action );
	connect ( action , SIGNAL ( triggered ()) , cellWidget_ , SLOT (zoomDefault()));







}

void CellViewer::saveImage()
{
    // Créer une image à partir du contenu du cellWidget
    QPixmap pixmap(cellWidget_->size());
    cellWidget_->render(&pixmap);

    // Ouvrir une boîte de dialogue pour choisir le format et le chemin de l'image
    QString fileName = QFileDialog::getSaveFileName(this, "Save Image", "", "Images (*.png *.jpg *.bmp)");

    // Vérifier si l'utilisateur a annulé la boîte de dialogue
    if (fileName.isEmpty()) {
        return;
    }

    if ((!fileName.endsWith(".jpg", Qt::CaseInsensitive))&&(!fileName.endsWith(".png", Qt::CaseInsensitive))&&(!fileName.endsWith(".bmp", Qt::CaseInsensitive))) {
        fileName.append(".jpg");
    }

    // Enregistrer l'image dans le format choisi
    if (!pixmap.save(fileName)) {
        QMessageBox::warning(this, "Save Image", "Failed to save image.");
    }
}

void CellViewer :: saveCell ()
{
	Cell * cell = getCell ();
	if ( cell == NULL ) return ;
	QString cellName = cell -> getName (). c_str ();
	if ( saveCellDialog_ -> run ( cellName )) {
		cell -> setName ( cellName . toStdString () );
		cell -> save ( cellName . toStdString () );
	}
}

Cell* CellViewer::getCell() const
{
	return cellWidget_->getCell();
}

void CellViewer :: setCell( Cell* new_cell)
{
	cellWidget_->setCell(new_cell);
	instancesWidget_->setCell(new_cell);
	emit cellLoaded();
}

void CellViewer::openCell()
{
	QString cellName;
	if ( OpenCellDialog::run(cellName)){
		if(!Cell::find(cellName.toStdString()) and Cell::find(cellName.toStdString()) == NULL)
			Cell::load(cellName.toStdString());
		setCell(Cell::find(cellName.toStdString()));
		emit cellLoaded();
	}

}

void CellViewer::showCellsLib() {
    // Vérifie si cellsLib_ est bien initialisé
    if (!cellsLib_) {
        std::cerr << "Erreur : cellsLib_ n'est pas initialisé." << std::endl;
        return;
    }
    cellsLib_->show();
}

void CellViewer::showInstancesWidget()
{
    if (!instancesWidget_) {
        std::cerr << "Erreur : instancesWidget_ n'est pas initialisé." << std::endl;
        return;
    }

    instancesWidget_->show();  
}




}
