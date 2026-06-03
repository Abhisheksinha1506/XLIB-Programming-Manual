#include <qapplication.h>
#include <qlabel.h>
#include <qpushbutton.h>

int main( int argc, char* argv[] )
{
  QApplication myapp( argc, argv );

  QWidget* mywidget = new QWidget();
  mywidget->setGeometry( 400, 300, 120, 130 );
  
  QPushButton* anotherquitbutton = new QPushButton( "Click me", mywidget );
  anotherquitbutton->setGeometry( 10, 10, 100, 30 );
  QObject::connect( anotherquitbutton, SIGNAL(pressed()), &myapp, SLOT(quit()) );

  QLabel* mylabel = new QLabel( "Hello world", mywidget );
  mylabel->setGeometry( 10, 50, 80, 30 );

  QPushButton* myquitbutton = new QPushButton( "Quit", mywidget );
  myquitbutton->setGeometry( 10, 90, 100, 30 );
  QObject::connect( myquitbutton, SIGNAL(clicked()), &myapp, SLOT(quit()) );
  
  myapp.setMainWidget( mywidget );
  mywidget->show();
  return myapp.exec();
}
