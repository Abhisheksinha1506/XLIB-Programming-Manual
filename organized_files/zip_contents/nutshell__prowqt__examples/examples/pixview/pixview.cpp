#include <qapplication.h>
#include <qlabel.h>
#include <qpixmap.h>

int main( int argc, char* argv[] )
{
  QApplication myapp( argc, argv );
  
  if( argc != 2 )
	{
	  debug( "Usage: pixview filename\n" );
	}

  QPixmap mypixmap;
  mypixmap.load( argv[1] );

  QLabel* mylabel = new QLabel();
  mylabel-&gt;resize( mypixmap.size() );
  mylabel-&gt;setPixmap( mypixmap );
  
  myapp.setMainWidget( mylabel );
  mylabel-&gt;show();
  return myapp.exec();
}
