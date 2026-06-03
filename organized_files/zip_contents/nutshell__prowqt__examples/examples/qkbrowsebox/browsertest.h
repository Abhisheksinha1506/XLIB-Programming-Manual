#ifndef _BROWSERTEST_H
#define _BROWSERTEST_H

#include <qwidget.h>

class QPushButton;

class MyWidget : public QWidget
{
  Q_OBJECT

public:
  MyWidget( QWidget *parent = 0, const char *name = 0, WFlags flags = 0 );
  
public slots:
  void buttonClicked();

private:
  QPushButton* _quit;
};

#endif
