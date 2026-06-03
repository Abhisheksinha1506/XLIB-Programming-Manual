	       Database Programming with JDBC and Java
		       Source Code to Examples
		     Last Modified: 30 June 1997

This archives contains all of the source code and binaries for the
examples in 'Database Programmming with JDBC and Java' as well as a
JDBC driver for the mSQL database engine.  You can find the latest
version of mSQL at http://Hughes.com.au.  You can also get updates to
the JDBC driver at http://www.imaginary.com/Java.  Because the primary
platform for mSQL is UNIX, you may have trouble getting easy access to
a Windows version.  You can successfully run any of the examples here
against my database server at athens.imaginary.com
(jdbc:msql://athens.imaginary.com:4333/db_bank).

The examples are compiled with JDK 1.1 and tested in the following
environments:
Database server: mSQL 1.0.16 on Solaris 2.5.1
Application server: JDK 1.1.1, mSQL-JDBC 1.0a3, Windows NT 4.0
Client: JDK 1.1.1, Windows 95/JDK 1.1.1, Windows NT 4.0

Of course, the examples will work with any database engine (Access,
CA-Ingres, MS SQL Server, Oracle, Postgres, Sybase, etc.).  All you
need is a JDBC driver for that engine.  Depending on the database you
have, you should be able to find at least an evaluation JDBC driver
somewhere.  Check out
http://splash.javasoft.com/databases/jdbc/jdbc.drivers.html for a list
of JDBC drivers for various database engines.  In the absence of
anything else, using the JDBC-ODBC bridge should work just fine.

----------------
CONTENTS
----------------

db.cre:           mSQL database setup script
classes/          the binary .class files for all Java code
src/              the source .java files for all Java code
mSQL-JDBC/        directory with support information for the mSQL-JDBC package
README.txt        this document

----------------
USING THE EXAMPLES
----------------

* QueryApp (Chapter 5)
This terminal monitor application allows you to interactively execute
SQL statements for any databse from the command line.  There are no
special instructions for running it.  Just issue the command:
	java QueryApp borg bing
To run it against your own database:
	java QueryApp UID PASSWORD JDBC_URL DRIVER_NAME

* Banking Application (Chapters 6-8)
This is the full, final source to the banking application built over
the course of the book.  Depending on when you download this source,
updates may have occurred to keep current with respect to JDK releases
(the book was completed at the time of JDK 1.1b3).  As of June 30, the
examples in this archive are current with respect to JDK 1.1.1.

There are three parts to the banking example: the database, the
application server, and the client.  I have provided a database setup
script for mSQL.  However, you should be able to set up your own
database by referencing the db.cre file.  Again, you can use my
database server as your database server for these examples if you are
connected to the Internet.  The JDBC URL is
jdbc:msql://athens.imaginary.com:4333/db_bank and the UID is borg.
Any password will work since mSQL does not do password validation.

One warning: There is no guarantee that this server will actually be
available.  It is my own play server and not associated with O'Reilly
and Associates.  Only use it if you have no other option, and do not
be surprised if it is not actually up.  Please do not email me about
it being down!

	Setting up the database
	* Create a db_bank database.
	* Create the tables in the db.cre script and populate them
	  with test data.  If you are using mSQL, you can simply do
	  this by issuing the command line:
		msql db_bank < db.cre

	Setting up the application server
	* Make sure the .class files for the application server are in
	  your CLASSPATH.  For example, this archive creates a
	  javadata/ directory.  If you untarred this in /users/borg,
	  you would want to:
		setenv CLASSPATH /users/borg/javadata/classes:${CLASSPATH}
	* Run rmiregistry:
		On NT: start rmiregistry
		On UNIX: rmiregistry &
	* Run the application server:
		java -Djdbc.drivers=COM.imaginary.sql.msql.MsqlDriver
		bank.server.AppServer JDBC_URL UID PASSWORD

	Setting up the client
	* Make sure the .class files for the client and application
	  server are in your CLASSPATH in the same way as listed
	  above.  Note that while RMI will download remote classes
	  dynamically,  this requires you to muck around with your web
	  server directories and is not really worth it for an example.
	* Run the client:
		java bank.client.BankClient APPSERVER_HOST

That is it for running the application server.  What about compiling
it yourself?  The first step is to actually run javac on all source
files.  Once that is done, you need to generate the RMI stubs and
skeletons by running rmic on the follwing classes:
	imaginary.util.Observable
	bank.server.Account
	bank.server.AccountSet
	bank.server.AppServer
	bank.server.CheckingAccount
	bank.server.Customer
	bank.server.CustomerSet
	bank.server.SavingsAccount
	bank.client.AccountPanel
	bank.client.AccountSetPanel
	bank.client.BankClient
	bank.client.CustomerPanel

The command line might look like:
rmic -d /users/borg/javadata/classes bank.client.CustomerPanel

You are all compiled and ready to run!

