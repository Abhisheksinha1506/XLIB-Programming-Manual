#include <qsplitter.h>
#include <qapplication.h>
#include <qlabel.h>

int main( int argc, char* argv[] )
{
  QApplication a( argc, argv );

  QSplitter* splitter = new QSplitter();
  a.setMainWidget( splitter );

  QLabel* label1 = new QLabel( "Label 1", splitter );
  QLabel* label2 = new QLabel( "Label 2", splitter );

  splitter->show();

  return a.exec();
}
