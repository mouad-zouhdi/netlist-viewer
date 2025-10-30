 // -*- explicit-buffer-name: "CellWidget.h<M1-MOBJ/8-10>" -*-

#ifndef NETLIST_CELL_WIDGET_H
#define NETLIST_CELL_WIDGET_H

#include <QWidget>
#include <QPixmap>
#include <QPainter>
#include <QRect>
#include <QPoint>

class QPainter;
#include "Box.h"
#include "Point.h"

namespace Netlist {

  class Cell;
  class NodeTerm;


  class CellWidget : public QWidget {
      Q_OBJECT;
    public:
                      CellWidget         ( QWidget* parent=NULL );
      virtual        ~CellWidget         ();
              void    setCell            ( Cell* );
      inline  Cell*   getCell            () const;

      inline QRect boxToScreenRect ( const Box &) const ;
      inline QPoint pointToScreenPoint ( const Point &) const ;
      inline Box screenRectToBox ( const QRect &) const ;
      inline Point screenPointToPoint ( const QPoint &) const ;

      inline int  xToScreenX ( int x ) const;
      inline int  yToScreenY ( int y ) const;
      inline int  screenXToX ( int x ) const;
      inline int  screenYToY ( int y ) const;
      virtual QSize   minimumSizeHint    () const;
      virtual void    resizeEvent        ( QResizeEvent* );
      void query(unsigned int flags , QPainter & painter);
    protected:
      virtual void    paintEvent         ( QPaintEvent* );
    protected slots:
      virtual void    keyPressEvent      ( QKeyEvent *);
    public slots:
            void    goLeft             ();
            void    goRight            ();
            void    goUp               ();
            void    goDown             ();
            void    zoomIn             ();
            void    zoomOut            ();
            void    zoomDefault        ();
    private:
      Cell* cell_;
      Box viewport_ ;
      qreal zoomLevel; //valeur du zoom
      Box taille_; // box encapsulant le dessin
  };


  inline Cell* CellWidget::getCell () const { return cell_; }


}  // Netlist namespace.

#endif  // NETLIST_CELL_WIDGET_H
