use Qt;
use QPushButton;

$mybutton = new QPushButton( "Hello world" );
$mybutton->resize( 100, 30 );

$qApp->setMainWidget( $mybutton );
$mybutton->show();

$qApp->connect( $mybutton, 'clicked()', 'quit()' );

exit $qApp->exec();
