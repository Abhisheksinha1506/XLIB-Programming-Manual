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
  QPushButton* b6 = new QPushButton( "Button 6", this );
  b6->setMinimumSize( b6->sizeHint() );

  QGridLayout* layout = new QGridLayout( this, 2, 3 );
  layout->addWidget( b1, 0, 0 );
  layout->addWidget( b2, 0, 1 );
  layout->addWidget( b3, 0, 2 );
  layout->addWidget( b4, 1, 0 );
  layout->addWidget( b5, 1, 1 );
  layout->addWidget( b6, 1, 2 );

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

