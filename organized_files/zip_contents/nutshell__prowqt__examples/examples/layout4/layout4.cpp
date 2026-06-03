#include <qdialog.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qapplication.h>

class MyDialog : public QDialog
{
public:
  MyDialog();
};

MyDialog::MyDialog()
{
  QPushButton* b1 = new QPushButton( "Button 1", this );
  b1->setMinimumSize( b1->sizeHint() );
  QPushButton* b2 = new QPushButton( "Button 2", this );
  b2->setMinimumSize( b2->sizeHint() );
  QPushButton* b3 = new QPushButton( "Button 3", this );
  b3->setMinimumSize( b3->sizeHint() );
  QPushButton* b4 = new QPushButton( "Button 4", this );
  b4->setMinimumSize( b4->sizeHint() );
  QPushButton* b5 = new QPushButton( "Button 5", this );
  b5->setMinimumSize( b5->sizeHint() );
  
  QVBoxLayout* vlayout = new QVBoxLayout( this );
  QHBoxLayout* hlayout1 = new QHBoxLayout();
  QHBoxLayout* hlayout2 = new QHBoxLayout();

  vlayout->addLayout( hlayout1 );
  vlayout->addLayout( hlayout2 );

  hlayout1->addWidget( b1 );
  hlayout1->addWidget( b2 );
  hlayout1->addWidget( b3 );

  hlayout2->addWidget( b4 );
  hlayout2->addWidget( b5 );

  vlayout->activate();
}

int main( int argc, char* argv[] )
{
  QApplication a( argc, argv );

  MyDialog* dlg = new MyDialog();
  dlg->show();
  a.setMainWidget( dlg );

  return a.exec();
}

