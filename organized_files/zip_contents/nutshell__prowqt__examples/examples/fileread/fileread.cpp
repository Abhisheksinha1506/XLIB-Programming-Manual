#include <qapplication.h>
#include <qfile.h>
#include <qtextstream.h>

int main( int argc, char* argv[] )
{
  QApplication a( argc, argv );

  QFile file( "/etc/passwd" ); // use something like C:\\AUTOEXEC.BAT for Windows
  if( !file.open( IO_ReadOnly ) )
	return 1;
  QTextStream stream( &file );
  QString line;
  while( !stream.eof() ) {
	line = stream.readLine();
	debug( "%s\n", line.data() );
  }
  file.close();

  return 0;
}

