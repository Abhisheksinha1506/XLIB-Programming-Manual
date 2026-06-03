use Qt;
use ScribbleWindow;

$mywidget = new ScribbleWindow();
$mywidget->setGeometry( 50, 500, 400, 400 );
$qApp->setMainWidget( $mywidget );
$mywidget->show();
exit $qApp->exec();
