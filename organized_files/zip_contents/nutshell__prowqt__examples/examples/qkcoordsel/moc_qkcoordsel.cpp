/****************************************************************************
** QKCoordSel meta object code from reading C++ file 'qkcoordsel.h'
**
** Created: Sun Jul 5 21:59:21 1998
**      by: The Qt Meta Object Compiler ($Revision: 2.23 $)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#if !defined(Q_MOC_OUTPUT_REVISION)
#define Q_MOC_OUTPUT_REVISION 2
#elif Q_MOC_OUTPUT_REVISION != 2
#error "Moc format conflict - please regenerate all moc files"
#endif

#include "qkcoordsel.h"
#include <qmetaobject.h>


const char *QKCoordSel::className() const
{
    return "QKCoordSel";
}

QMetaObject *QKCoordSel::metaObj = 0;

void QKCoordSel::initMetaObject()
{
    if ( metaObj )
	return;
    if ( strcmp(QWidget::className(), "QWidget") != 0 )
	badSuperclassWarning("QKCoordSel","QWidget");
    if ( !QWidget::metaObject() )
	QWidget::initMetaObject();
    typedef void(QKCoordSel::*m1_t0)(int);
    typedef void(QKCoordSel::*m1_t1)(int);
    typedef void(QKCoordSel::*m1_t2)(int);
    typedef void(QKCoordSel::*m1_t3)(int);
    typedef void(QKCoordSel::*m1_t4)(int,int);
    typedef void(QKCoordSel::*m1_t5)(const QPoint&);
    m1_t0 v1_0 = &QKCoordSel::setXMinValue;
    m1_t1 v1_1 = &QKCoordSel::setXMaxValue;
    m1_t2 v1_2 = &QKCoordSel::setYMinValue;
    m1_t3 v1_3 = &QKCoordSel::setYMaxValue;
    m1_t4 v1_4 = &QKCoordSel::setValue;
    m1_t5 v1_5 = &QKCoordSel::setValue;
    QMetaData *slot_tbl = new QMetaData[6];
    slot_tbl[0].name = "setXMinValue(int)";
    slot_tbl[1].name = "setXMaxValue(int)";
    slot_tbl[2].name = "setYMinValue(int)";
    slot_tbl[3].name = "setYMaxValue(int)";
    slot_tbl[4].name = "setValue(int,int)";
    slot_tbl[5].name = "setValue(const QPoint&)";
    slot_tbl[0].ptr = *((QMember*)&v1_0);
    slot_tbl[1].ptr = *((QMember*)&v1_1);
    slot_tbl[2].ptr = *((QMember*)&v1_2);
    slot_tbl[3].ptr = *((QMember*)&v1_3);
    slot_tbl[4].ptr = *((QMember*)&v1_4);
    slot_tbl[5].ptr = *((QMember*)&v1_5);
    typedef void(QKCoordSel::*m2_t0)(int,int);
    m2_t0 v2_0 = &QKCoordSel::valueChanged;
    QMetaData *signal_tbl = new QMetaData[1];
    signal_tbl[0].name = "valueChanged(int,int)";
    signal_tbl[0].ptr = *((QMember*)&v2_0);
    metaObj = new QMetaObject( "QKCoordSel", "QWidget",
	slot_tbl, 6,
	signal_tbl, 1 );
}

#if !defined(Q_MOC_CONNECTIONLIST_DECLARED)
#define Q_MOC_CONNECTIONLIST_DECLARED
#include <qlist.h>
#if defined(Q_DECLARE)
Q_DECLARE(QListM,QConnection);
Q_DECLARE(QListIteratorM,QConnection);
#else
// for compatibility with old header files
declare(QListM,QConnection);
declare(QListIteratorM,QConnection);
#endif
#endif

// SIGNAL valueChanged
void QKCoordSel::valueChanged( int t0, int t1 )
{
    QConnectionList *clist = receivers("valueChanged(int,int)");
    if ( !clist || signalsBlocked() )
	return;
    typedef void (QObject::*RT0)();
    typedef RT0 *PRT0;
    typedef void (QObject::*RT1)(int);
    typedef RT1 *PRT1;
    typedef void (QObject::*RT2)(int,int);
    typedef RT2 *PRT2;
    RT0 r0;
    RT1 r1;
    RT2 r2;
    QConnectionListIt it(*clist);
    QConnection   *c;
    QSenderObject *object;
    while ( (c=it.current()) ) {
	++it;
	object = (QSenderObject*)c->object();
	object->setSender( this );
	switch ( c->numArgs() ) {
	    case 0:
		r0 = *((PRT0)(c->member()));
		(object->*r0)();
		break;
	    case 1:
		r1 = *((PRT1)(c->member()));
		(object->*r1)(t0);
		break;
	    case 2:
		r2 = *((PRT2)(c->member()));
		(object->*r2)(t0, t1);
		break;
	}
    }
}
