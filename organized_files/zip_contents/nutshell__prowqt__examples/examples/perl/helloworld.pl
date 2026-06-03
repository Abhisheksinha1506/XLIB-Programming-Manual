use Qt;
use QLabel;

$mylabel = new QLabel( "Hello world" );
$mylabel->resize( 100, 30 );

$qApp->setMainWidget( $mylabel );
$mylabel->show();

exit $qApp->exec();
