#include <qapplication.h>
#include <qlabel.h>
#include <qpushbutton.h>

int main( int argc, char* argv[] )
{
  QApplication myapp( argc, argv );

  QWidget* mywidget = new QWidget();
  mywidget->setGeometry( 400, 300, 120, 90 );
  
  QLabel* mylabel = new QLabel( "Hello world", mywidget );
  mylabel->setGeometry( 10, 10, 80, 30 );

  QPushButton* myquitbutton = new QPushButton( "Quit", mywidget );
  myquitbutton->setGeometry( 10, 50, 100, 30 );
  QObject::connect( myquitbutton, SIGNAL(clicked()), &myapp, SLOT(quit()) );
  
  myapp.setMainWidget( mywidget );
  mywidget->show();
  return myapp.exec();
}
