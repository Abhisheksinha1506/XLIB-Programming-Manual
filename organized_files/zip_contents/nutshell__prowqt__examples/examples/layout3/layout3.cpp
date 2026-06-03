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

  QHBoxLayout* layout = new QHBoxLayout( this );
  layout->addWidget( b1, 1 );
  layout->addWidget( b2, 2 );
  layout->addStretch( 2 );
  layout->addWidget( b3, 3 );

  layout->activate();
}

int main( int argc, char* argv[] )
{
  QApplication a( argc, argv );

  MyDialog* dlg = new MyDialog();
  dlg->show();
  a.setMainWidget( dlg );

  return a.exec();
}

