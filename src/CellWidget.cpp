// -*- explicit-buffer-name: "CellWidget.cpp<M1-MOBJ/8-10>" -*-

#include  <QResizeEvent>
#include  <QPainter>
#include  <QPen>
#include  <QBrush>
#include  <QFont>
#include  <QApplication>
#include  "CellWidget.h"
#include  "Term.h"
#include  "Instance.h"
#include  "Symbol.h"
#include  "Shape.h"
#include  "Cell.h"
#include  "Line.h"
#include  "Node.h"
#include  "Net.h"

#define InstanceShapes 1
#define NetShapes 2


namespace Netlist {

  using namespace std;

  ostream& operator<< ( ostream& o, const QRect& rect )
  {
    o << "<QRect x:" << rect.x()
      <<       " y:" << rect.y()
      <<       " w:" << rect.width()
      <<       " h:" << rect.height() << ">";
    return o;
  }


  ostream& operator<< ( ostream& o, const QPoint& p )
  { o << "<QRect x:" << p.x() << " y:" << p.y() << ">"; return o; }



  CellWidget::CellWidget ( QWidget* parent )
    : QWidget(parent)
    , cell_  (NULL)
    , viewport_(Box(0,0,500,500))
    , zoomLevel(1.0)
    , taille_(Box(0,0,0,0))
  {
    setAttribute    ( Qt::WA_OpaquePaintEvent );
    setAttribute    ( Qt::WA_NoSystemBackground );
    setAttribute    ( Qt::WA_StaticContents );
    setSizePolicy   ( QSizePolicy::Expanding, QSizePolicy::Expanding );
    setFocusPolicy  ( Qt::StrongFocus );
    setMouseTracking( true );
  }


  CellWidget::~CellWidget ()
  { }

inline QRect CellWidget::boxToScreenRect ( const Box & box) const {
  Box test(xToScreenX(box.getX1()),yToScreenY(box.getY1()),xToScreenX(box.getX2()),yToScreenY(box.getY2()));
  return QRect(test.getX1(),test.getY1(),test.getWidth(),test.getHeight());
}
inline QPoint CellWidget::pointToScreenPoint ( const Point &point) const {
  Point test(xToScreenX(point.getX()),yToScreenY(point.getY()));
  return QPoint(test.getX(),test.getY());
}
inline Box CellWidget::screenRectToBox ( const QRect & rect) const {
  return Box(screenXToX(rect.x()),screenYToY(rect.y()),screenXToX(rect.x()+rect.width()),screenYToY(rect.y()+rect.height()));}

inline Point CellWidget::screenPointToPoint ( const QPoint & point) const {return Point(screenXToX(point.x()),screenYToY(point.y()));}

inline int  CellWidget::xToScreenX ( int x ) const{return x - viewport_.getX1();}
inline int  CellWidget::yToScreenY ( int y ) const{return viewport_.getY2() - y;}
inline int  CellWidget::screenXToX ( int x ) const{return x + viewport_.getX1();}
inline int  CellWidget::screenYToY ( int y ) const{return viewport_.getY2() - y;}

void    CellWidget::goLeft             (){
  viewport_ . translate ( Point (20 ,0) );
  repaint ();
}
void    CellWidget::goRight            (){
  viewport_ . translate ( Point (-20 ,0) );
  repaint ();
}
void    CellWidget::goUp               (){
  viewport_ . translate ( Point (0 ,-20) );
  repaint ();
}
void    CellWidget::goDown             (){
  viewport_ . translate ( Point (0 ,20) );
  repaint ();
}
void CellWidget::zoomIn()
{
    zoomLevel *= 1.1;
    repaint(); 
}

void CellWidget::zoomOut()
{
    zoomLevel *= 0.9; 
    repaint(); 
}

void CellWidget::zoomDefault()
{

    zoomLevel = 1.0;
    QRect boite = boxToScreenRect (taille_);
    const QSize & size = this->size();
    int width = size.width();
    int height = size.height();

    QPoint top_left     = boite.topLeft();
    QPoint top_right    = boite.topRight();
    QPoint bottom_left  = boite.bottomLeft();
    QPoint bottom_right = boite.bottomRight();
    int boite_centerX   = (top_left.x()+bottom_right.x())/2; 
    int boite_centerY   =(top_left.y()+bottom_right.y())/2;
    QPoint center_window(width/2,height/2);
    QPoint boite_center(boite_centerX,boite_centerY);

    int deltaX = center_window.x() - boite_center.x();
    int deltaY = center_window.y() - boite_center.y();

    viewport_.translate(-deltaX,deltaY);
    repaint(); 
}

void  CellWidget::setCell ( Cell* cell )
{
    cell_ = cell;
    repaint();
}


QSize  CellWidget::minimumSizeHint () const
{ return QSize(500,500); }


void  CellWidget::resizeEvent ( QResizeEvent* event )
{ 
  const QSize & size = event -> size ();
  // Assume the resize is always done by drawing the bottom right corner .
  viewport_ . setX2 ( viewport_ . getX1 () + size . width () );
  viewport_ . setY1 ( viewport_ . getY2 () - size . height () );
  cerr << " CellWidget :: resizeEvent () viewport_ : " << viewport_ << endl ;
  repaint(); 
}


void  CellWidget::paintEvent ( QPaintEvent* event )
{
  QFont  bigFont = QFont( "URW Bookman L", 15 );

  QString cellName = "NULL";
  if (cell_) cellName = cell_->getName().c_str();

  QPainter painter(this);
  painter.setFont      ( bigFont );
  painter.setBackground( QBrush( Qt::black ) );
  painter.eraseRect    ( QRect( QPoint(0,0), size() ) );
  painter.setRenderHint(QPainter::Antialiasing);  // Optionnel : lissage des bords
  painter.setPen(Qt::white);
  painter.scale(zoomLevel, zoomLevel); 
  QFont font = painter.font();
  font.setPointSize(25);  
  painter.setFont(font);
  painter.drawText(10, 30, cellName);
  query(NetShapes,painter);
  query(InstanceShapes,painter);


}

void    CellWidget::keyPressEvent      ( QKeyEvent * event){
  event-> ignore ();
  if (event->modifiers()&(Qt::ControlModifier|Qt::ShiftModifier))
    return ;
  switch ( event-> key ()){
    case Qt::Key_Up : goUp(); break ;
    case Qt::Key_Down:goDown(); break ;
    case Qt::Key_Left:goLeft(); break ;
    case Qt::Key_Right:goRight(); break ;
    case Qt::Key_Plus:zoomIn(); break ;
    case Qt::Key_Minus:zoomOut(); break ;
    case Qt::Key_D:zoomDefault(); break ;

    default:return ;
  }
  event->accept();
}

void CellWidget :: query ( unsigned int flags , QPainter & painter ) {

  QPen pen;

  if (( not cell_ ) or ( not flags )) return ;
  const vector <Instance*>& instances = cell_->getInstances();

  for ( size_t i=0 ; i <instances.size (); ++i ) {
    Point instPos = instances[i]->getPosition();
    const Symbol* symbol = instances [ i ] -> getMasterCell () -> getSymbol ();
    if ( not symbol ) continue ;
    if ( flags & InstanceShapes ) {
      QColor vert(0, 150, 0);
      pen.setColor(vert);
      painter.setPen(pen);
      QPoint instPos_ = pointToScreenPoint(instPos);
      //QString name_inst = instances[i]->getMasterCell()->getName().c_str ();
      //QString name_inst = instances[i]->getName().c_str ();

      painter.setFont(QFont("Arial", 10));  // Texte plus grand
      //painter.drawText(instPos_.x()+10,instPos_.y()+20, name_inst);

      const vector<Shape*>& shapes = symbol->getShapes();
      for ( size_t j =0 ; j < shapes.size(); ++j ) {

        BoxShape* boxShape = dynamic_cast <BoxShape*>(shapes[j]);
        if ( boxShape ) {
          Box box = boxShape->getBoundingBox();
          QRect rect = boxToScreenRect ( box.translate (instPos));
          taille_.merge(box);
          painter.drawRect (rect);

        }
        LineShape* lineShape = dynamic_cast <LineShape*>(shapes[j]);
        if ( lineShape ) {
          Box box = lineShape->getBoundingBox();
          QRect rect = boxToScreenRect(box.translate(instPos));
          taille_.merge(box);
          painter.drawRect (rect);
        }
        TermShape* termShape = dynamic_cast <TermShape*>(shapes [j]);
        if ( termShape ) {
          QString name = termShape->getTerm()->getName().c_str ();
          QString align = termShape->getNameAlign().c_str ();
          Box box = termShape->getBoundingBox ();
          QRect rect = boxToScreenRect ( box.translate ( instPos ));
          taille_.merge(box);
          painter.drawRect ( rect );

          QBrush brush(vert);
          painter.setBrush(brush);
          painter.fillRect(rect, brush);  
          painter.setBrush(Qt::NoBrush);     

          QPoint textPos;
          if(align == "top_left")
            textPos = QPoint(rect.left()-10, rect.top() - 5);  
          else if (align == "top_right")
            textPos = QPoint(rect.left()+10, rect.top() - 5);  
          else if (align == "bottom_left")
            textPos = QPoint(rect.left()-10, rect.top() + 5);  
          else 
            textPos = QPoint(rect.left()+10, rect.top() + 5);  

          painter.drawText(textPos, name);
        }
        ArcShape* arcShape = dynamic_cast <ArcShape*>(shapes[j]);
        if ( arcShape ) {
          Box box = arcShape->getBoundingBox();
          QRect rect = boxToScreenRect(box.translate(instPos));
          taille_.merge(box);
          painter.drawArc (rect,arcShape->getStart()*16, arcShape->getSpan()*16);
        }
        EllipseShape* ellipseShape = dynamic_cast <EllipseShape*>(shapes[j]);
        if ( ellipseShape ) {
          Box box = ellipseShape->getBoundingBox ();
          QRect rect = boxToScreenRect ( box.translate ( instPos ));
          taille_.merge(box);
          painter.drawEllipse (rect);
        }          
      }
    }
  }

  if ( flags & NetShapes ) {
      const vector<Net*>& net = cell_->getNets();
      for ( size_t k =0 ; k < net.size(); ++k ) {
      
        const vector<Line*>& lines = net[k]->getLines();
        //cerr << "line taille "<< lines.size()<< "net" << k+1<< endl;
        for(size_t l =0 ; l < lines.size(); ++l )
        {   
          if ( not lines[l] ) continue ;
          pen.setColor(Qt::blue);  
          pen.setWidth(1);  // Un point est généralement de 1 pixel de largeur

          painter.setPen(pen);
          Line* line = lines[l];
          Point sourcePos = line-> getSourcePosition();
          Point targetPos = line-> getTargetPosition();
          QPoint source = pointToScreenPoint(sourcePos);
          QPoint target = pointToScreenPoint(targetPos);
          painter.drawLine(source,target);

        }

        const vector<Node*>& nodes = net[k]->getNodes();
        for(size_t l =0 ; l < nodes.size(); ++l )
        {
          if ( not nodes[l] ) continue ;
          NodeTerm * nodeTerm = dynamic_cast <NodeTerm*>( nodes[l]);
          if(nodeTerm and nodeTerm->getTerm()->isExternal()) {
            QString name = nodeTerm->getTerm()->getName().c_str ();
            QString type = Term::toString(nodeTerm->getTerm()->getDirection()).c_str ();
            Point nodePos = nodes[l] -> getPosition ();

            Box box(nodePos.getX()-5,nodePos.getY()-5,nodePos.getX()+5,nodePos.getY()+5);
            QRect rect = boxToScreenRect (box);
            taille_.merge(box);


            QBrush brush(Qt::red);  // Remplir avec la couleur rouge
            painter.setBrush(brush);
            pen.setColor(Qt::red);  // Couleur du point (rouge)
            //pen.setWidth(2);  // Un point est généralement de 1 pixel de largeur
            painter.setPen(pen);
            painter.drawRect ( rect );


            QPoint top_right = rect.topRight();
            QPoint bottom_right = rect.bottomRight();
            QPoint top_left = rect.topLeft();
            QPoint bottom_left = rect.bottomLeft();         
            QPoint textPos;
            QPoint center;
            QPolygon polygon;

            if(type == "In"){
              textPos = QPoint(rect.left()-15, rect.top() + 20);  
              center.setX(top_right.x()+6);
              center.setY((top_right.y()+bottom_right.y())/2);
              polygon << top_right << bottom_right << center;  
              
            }
            else{
              textPos = QPoint(rect.left()+15, rect.top() + 20);  
              center.setX(top_left.x()-6);
              center.setY((top_left.y()+bottom_left.y())/2);
            polygon << top_left << bottom_left << center;  
            }


            painter.drawPolygon(polygon);

            painter.setBrush(Qt::NoBrush);  

            painter.setFont(QFont("Arial", 10));  // Texte plus grand
            painter.setPen(Qt::red);
            painter.drawText(textPos, name);


          }
          NodePoint * nodePoint = dynamic_cast <NodePoint*>( nodes[l]);
          if(nodePoint) {
            Point nodePos = nodes[l] -> getPosition ();
            QPoint node_Pos = pointToScreenPoint(nodePos);
            QBrush brush(Qt::blue);  // Remplir avec la couleur rouge
            painter.setBrush(brush);
            pen.setColor(Qt::blue);  // Couleur du point (rouge)
            painter.setPen(pen);

            painter.drawEllipse(node_Pos,3,3);
            painter.setBrush(Qt::NoBrush);     
          }
        }

      }


  }


}
}  // Netlist namespace.
