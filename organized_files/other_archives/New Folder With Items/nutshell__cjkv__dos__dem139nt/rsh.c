/*-
 * Copyright (c) 1983, 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#ifndef lint
char copyright[] =
"@(#) Copyright (c) 1983, 1990 The Regents of the University of California.\n\
 All rights reserved.\n";
#endif /* not lint */

#ifndef lint
static char sccsid[] = "@(#)rsh.c	5.24.1.1 (Berkeley) 8/20/91";
#endif /* not lint */

/*
 * $Source: mit/rsh/RCS/rsh.c,v $
 * $Header: mit/rsh/RCS/rsh.c,v 5.1 89/07/31 19:28:59 kfall Exp Locker: kfall $
 */

#ifdef WIN32
#define USE_NAMED_PIPE
#include <windows.h>
#include <io.h>
#include <conio.h>

#define ioctl ioctlsocket
#define close closesocket

#define EWOULDBLOCK WSAEWOULDBLOCK

HANDLE hStdin;
HANDLE hStdout;
HANDLE hNamedPipe;
OVERLAPPED overlap;
int fPendingIO;
OVERLAPPED overlap_wr;
CRITICAL_SECTION GlobalCriticalSection;
#endif /* WIN32 */

#include <sys/types.h>
#ifndef WIN32
#include <sys/signal.h>
#endif
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <sys/file.h>

#include <netinet/in.h>
#include <netdb.h>

#include <pwd.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <varargs.h>
#include "pathnames.h"

#ifdef KERBEROS
#include <kerberosIV/des.h>
#include <kerberosIV/krb.h>

CREDENTIALS cred;
Key_schedule schedule;
int use_kerberos = 1, doencrypt;
char dst_realm_buf[REALM_SZ], *dest_realm;
extern char *krb_realmofhost();
#endif

#ifdef WIN32
static char strerror_buf[8];
static char *
strerror (no)
{
  sprintf (strerror_buf, "%d", no);
  return strerror_buf;
}
#endif

/*
 * rsh - remote shell
 */
#ifdef WIN32
#undef errno;
static int errno;
#else
extern int errno;
#endif
int rfd2;

main(argc, argv)
	int argc;
	char **argv;
{
	extern char *optarg;
	extern int optind;
	struct passwd *pw;
	struct servent *sp;
	long omask;
	int argoff, asrsh, ch, dflag, nflag, one, pid, rem, uid;
	register char *p;
	char *args, *host, *user, *copyargs();
	void sendsig();

	{
	  WORD wVersion = 0x0101;
	  WSADATA wsadata;
	  WSAStartup(wVersion, &wsadata);
	}

	argoff = asrsh = dflag = nflag = 0;
	one = 1;
	host = user = NULL;

	/* if called as something other than "rsh", use it as the host name */
#ifdef WIN32
	if (p = rindex(argv[0], '\\'))
#else
	if (p = rindex(argv[0], '/'))
#endif
		++p;
	else
		p = argv[0];
#ifdef WIN32
	CharLowerBuff (p, sizeof (p));
	if (strcmp(p, "rsh") < 0)  /* Because p may be "RSH.EXE". */
#else
	if (strcmp(p, "rsh"))
#endif
		host = p;
	else
		asrsh = 1;

	/* handle "rsh host flags" */
	if (!host && argc > 2 && argv[1][0] != '-') {
		host = argv[1];
		argoff = 1;
	}

#ifdef KERBEROS
#define	OPTIONS	"8KLdek:l:nw"
#else
#define	OPTIONS	"8KLdel:nw"
#endif
	while ((ch = getopt(argc - argoff, argv + argoff, OPTIONS)) != EOF)
		switch(ch) {
		case 'K':
#ifdef KERBEROS
			use_kerberos = 0;
#endif
			break;
		case 'L':	/* -8Lew are ignored to allow rlogin aliases */
		case 'e':
		case 'w':
		case '8':
			break;
		case 'd':
			dflag = 1;
			break;
		case 'l':
			user = optarg;
			break;
#ifdef KERBEROS
		case 'k':
			dest_realm = dst_realm_buf;
			strncpy(dest_realm, optarg, REALM_SZ);
			break;
#endif
		case 'n':
			nflag = 1;
			break;
#ifdef KERBEROS
#endif
		case '?':
		default:
			usage();
		}
	optind += argoff;

	/* if haven't gotten a host yet, do so */
	if (!host && !(host = argv[optind++]))
		usage();

	/* if no further arguments, must have been called as rlogin. */
	if (!argv[optind]) {
#ifdef WIN32
	        exit(1);
#else
		if (asrsh)
			*argv = "rlogin";
		execv(_PATH_RLOGIN, argv);
		(void)fprintf(stderr, "rsh: can't exec %s.\n", _PATH_RLOGIN);
		exit(1);
#endif
	}

	argc -= optind;
	argv += optind;

	if (!(pw = getpwuid(uid = getuid()))) {
		(void)fprintf(stderr, "rsh: unknown user id.\n");
		exit(1);
	}
	if (!user)
		user = pw->pw_name;

#ifdef KERBEROS
#endif

	args = copyargs(argv);

	sp = NULL;
#ifdef KERBEROS
	if (use_kerberos) {
		sp = getservbyname((doencrypt ? "ekshell" : "kshell"), "tcp");
		if (sp == NULL) {
			use_kerberos = 0;
			warning("can't get entry for %s/tcp service",
			    doencrypt ? "ekshell" : "kshell");
		}
	}
#endif
	if (sp == NULL)
		sp = getservbyname("shell", "tcp");
	if (sp == NULL) {
		(void)fprintf(stderr, "rsh: shell/tcp: unknown service.\n");
		exit(1);
	}

#ifdef KERBEROS
try_connect:
	if (use_kerberos) {
		rem = KSUCCESS;
		errno = 0;
		if (dest_realm == NULL)
			dest_realm = krb_realmofhost(host);

			rem = krcmd(&host, sp->s_port, user, args, &rfd2,
			    dest_realm);
		if (rem < 0) {
			use_kerberos = 0;
			sp = getservbyname("shell", "tcp");
			if (sp == NULL) {
				(void)fprintf(stderr,
				    "rsh: unknown service shell/tcp.\n");
				exit(1);
			}
			if (errno == ECONNREFUSED)
				warning("remote host doesn't support Kerberos");
			if (errno == ENOENT)
				warning("can't provide Kerberos auth data");
			goto try_connect;
		}
	} else {
		if (doencrypt) {
			(void)fprintf(stderr,
			    "rsh: the -x flag requires Kerberos authentication.\n");
			exit(1);
		}
		rem = rcmd(&host, sp->s_port, pw->pw_name, user, args, &rfd2);
	}
#else
	rem = rcmd(&host, sp->s_port, pw->pw_name, user, args, &rfd2);
#endif

	if (rem < 0)
		exit(1);

	if (rfd2 < 0) {
		(void)fprintf(stderr, "rsh: can't establish stderr.\n");
		exit(1);
	}
#ifndef WIN32
	if (dflag) {
		if (setsockopt(rem, SOL_SOCKET, SO_DEBUG, &one,
		    sizeof(one)) < 0)
			(void)fprintf(stderr, "rsh: setsockopt: %s.\n",
			    strerror(errno));
		if (setsockopt(rfd2, SOL_SOCKET, SO_DEBUG, &one,
		    sizeof(one)) < 0)
			(void)fprintf(stderr, "rsh: setsockopt: %s.\n",
			    strerror(errno));
	}
#endif /* not WIN32 */

#ifndef WIN32
	(void)setuid(uid);
	omask = sigblock(sigmask(SIGINT)|sigmask(SIGQUIT)|sigmask(SIGTERM));
	if (signal(SIGINT, SIG_IGN) != SIG_IGN)
		(void)signal(SIGINT, sendsig);
	if (signal(SIGQUIT, SIG_IGN) != SIG_IGN)
		(void)signal(SIGQUIT, sendsig);
	if (signal(SIGTERM, SIG_IGN) != SIG_IGN)
		(void)signal(SIGTERM, sendsig);
#endif

#ifndef WIN32
	if (!nflag) {
		pid = fork();
		if (pid < 0) {
			(void)fprintf(stderr,
			    "rsh: fork: %s.\n", strerror(errno));
			exit(1);
		}
	}
#endif /* not WIN32 */

#ifdef KERBEROS
#endif
	{
		(void)ioctl(rfd2, FIONBIO, &one);
		(void)ioctl(rem, FIONBIO, &one);
	}

#ifdef WIN32
#ifdef USE_NAMED_PIPE
	/* open named pipe */
	{
	  DWORD dwMode;
	  LPTSTR pipe_name[MAX_PATH+1];

	  GetEnvironmentVariable ("EmacsPipeName", pipe_name, MAX_PATH);
	  
	  while (1) {
	    hNamedPipe = CreateFile (pipe_name,
				     GENERIC_READ | GENERIC_WRITE,
				     0, 0, OPEN_EXISTING,
				     FILE_FLAG_OVERLAPPED, 0);
	    if (hNamedPipe != INVALID_HANDLE_VALUE)
	      break;
	    
	    if (GetLastError () != ERROR_PIPE_BUSY) {
	      fprintf (stderr, "rsh: named pipe: busy.\n");
	      exit (2);
	    }
	    if (!WaitNamedPipe (pipe_name, 20000)) {
	      fprintf (stderr, "rsh: named pipe: wait timeout.\n");
	      exit (3);
	    }
	  }
	  
	  dwMode = PIPE_READMODE_MESSAGE;
	  SetNamedPipeHandleState (hNamedPipe, &dwMode, 0, 0);

	  memset (&overlap, 0, sizeof (OVERLAPPED));
	  overlap.hEvent = CreateEvent (0, 1, 1, 0);
	  fPendingIO = 0;
	  
	  memset (&overlap_wr, 0, sizeof (OVERLAPPED));
	  overlap_wr.hEvent = CreateEvent (0, 1, 0, 0);

	  InitializeCriticalSection (&GlobalCriticalSection);
	}
#else /* USE_NAMED_PIPE */
	{
	  hStdin = GetStdHandle (STD_INPUT_HANDLE);
	  hStdout = GetStdHandle (STD_OUTPUT_HANDLE);
	}
#endif /* USE_NAMED_PIPE */

	{
	  SECURITY_ATTRIBUTES sa;
	  DWORD read_talk_thread;
	  HANDLE hthreadTalk;
	  extern ReadTalk ();
      
	  sa.nLength = sizeof (SECURITY_ATTRIBUTES);
	  sa.bInheritHandle = TRUE;
	  sa.lpSecurityDescriptor = 0;
    
	  hthreadTalk = CreateThread (&sa, (DWORD) 0,
				      (LPTHREAD_START_ROUTINE) ReadTalk,
				      (LPVOID) rem,
				      (DWORD) 0,
				      &read_talk_thread);
#if 1
	  SetPriorityClass (GetCurrentProcess (), NORMAL_PRIORITY_CLASS);
	  SetThreadPriority (hthreadTalk, THREAD_PRIORITY_HIGHEST);
#endif
	}
	pid = -1;
#endif /* WIN32 */
	talk(nflag, omask, pid, rem);

#ifndef WIN32
	if (!nflag)
		(void)kill(pid, SIGKILL);
#endif
	exit(0);
}

#ifdef WIN32
ReadTalk (rem)
     int rem;
{
  talk (0, 0, 0, rem);
}
#endif /* WIN32 */

talk(nflag, omask, pid, rem)
	int nflag, pid;
	long omask;
	register int rem;
{
#ifdef WIN32
	int cc, wc;
#else
	register int cc, wc;
#endif
	register char *bp;
#ifdef FD_SET
	fd_set readfrom, ready, rembits;
#else
	int readfrom, ready, rembits;
#endif
	char buf[BUFSIZ];

	if (!nflag && pid == 0) {
		(void)close(rfd2);

reread:		errno = 0;
#ifdef WIN32
#ifdef USE_NAMED_PIPE
		{
		  HANDLE hIn = hNamedPipe;
		  int read_stat;

		  WaitForSingleObject (overlap.hEvent, INFINITE);
                  {
                    if (fPendingIO) {
		      GetOverlappedResult (hIn, &overlap, &cc, 0);
		      overlap.Offset += cc;
		      cc = 1; /* Why? */
		    } else {
                      EnterCriticalSection (&GlobalCriticalSection);
		      read_stat = ReadFile (hIn, buf, 1, &cc, &overlap);
		      LeaveCriticalSection (&GlobalCriticalSection);
		      if (!read_stat) {
		        if (GetLastError () == ERROR_IO_PENDING) {
			  fPendingIO = 1;
		          cc = 0;
			}
		      } else {
		        SetEvent (overlap.hEvent);
		      }
		    }
		  }
                  if (cc == 0)
		    goto reread;
		  
		  fPendingIO = 0;
#if 0
		  if (*buf == '\r')
		    *buf = '\n';
#endif
		}
#else /* not USE_NAMED_PIPE */
#if 1
#if 0
		if ((cc = read(0, buf, sizeof buf)) <= 0)
		  goto done;
#else
		{
		  *buf = getch ();
		  cc = 1;
		}
#endif
#else
#if 1
		{
		  ReadConsole (hStdin, (LPVOID) buf, sizeof (buf), &cc, 0);
		  if (buf[cc] == '\r' && cc >= 2) {
		    cc -= 2; /* cancel trailing CR+LF */
		    buf[cc++] = '\n';
		  }
		}
#else
		{
		  HANDLE hIn = GetStdHandle (STD_INPUT_HANDLE);
		  HANDLE hOut = GetStdHandle (STD_OUTPUT_HANDLE);
		  INPUT_RECORD inputBuffer;
		  DWORD numInputs, numWritten;

		  cc = 0;
		  while (1) {
		    ReadConsoleInput (hIn, (LPVOID) &inputBuffer, 1,
				      &numInputs);
		    if (inputBuffer.EventType == KEY_EVENT &&
			inputBuffer.Event.KeyEvent.bKeyDown)
		      {
			char c
			  = (char) inputBuffer.Event.KeyEvent.uChar.AsciiChar;

			if (c && __isascii(c))
			  {
			    buf[cc] = c;
#if 0
			    WriteFile (hOut, &buf[cc], 1, &numWritten, 0);
#endif
			    if (buf[cc] == '\r')
			      buf[cc] = '\n';
			    cc++;
			    break;
			  }
		      }
		  }
		}
#endif
#endif
#endif /* not USE_NAMED_PIPE */
#else /* not WIN32 */
		if ((cc = read(0, buf, sizeof buf)) <= 0)
		  goto done;
#endif /* not WIN32 */
		bp = buf;

rewrite:	
#ifdef FD_SET
		FD_ZERO (&rembits);
		FD_SET (rem, &rembits);
#else
		rembits = 1 << rem;
#endif
		if (select(16, 0, &rembits, 0, 0) < 0) {
#ifdef WIN32
		        errno = WSAGetLastError();
#endif
			if (errno != EINTR) {
				(void)fprintf(stderr,
				    "rsh: select: %s.\n", strerror(errno));
				exit(1);
			}
			goto rewrite;
		}
#ifdef FD_SET
		if (!FD_ISSET (rem, &rembits))
#else
		if ((rembits & (1 << rem)) == 0)
#endif
			goto rewrite;
#ifdef KERBEROS
#endif
#ifdef WIN32
		wc = send(rem, bp, cc, 0);
#else
		wc = write(rem, bp, cc);
#endif
		if (wc < 0) {
#ifdef WIN32
		        errno = WSAGetLastError();
#endif
			if (errno == EWOULDBLOCK)
				goto rewrite;
			goto done;
		}
		bp += wc;
		cc -= wc;
		if (cc == 0)
			goto reread;
		goto rewrite;
done:
		(void)shutdown(rem, 1);
		exit(0);
	}

#ifndef WIN32
	(void)sigsetmask(omask);
#endif
#ifdef FD_SET
	FD_ZERO (&readfrom);
	FD_SET (rfd2, &readfrom);
	FD_SET (rem, &readfrom);
#else
	readfrom = (1 << rfd2) | (1 << rem);
#endif
	do {
		ready = readfrom;
		if (select(16, &ready, 0, 0, 0) < 0) {
#ifdef WIN32
		        errno = WSAGetLastError();
#endif
			if (errno != EINTR) {
				(void)fprintf(stderr,
				    "rsh: select: %s.\n", strerror(errno));
				exit(1);
			}
			continue;
		}
#ifdef FD_SET
		if (FD_ISSET (rfd2, &ready))
#else
		if (ready & (1 << rfd2)) 
#endif
		  {
		    errno = 0;
#ifdef KERBEROS
#endif
#ifdef WIN32
		    cc = recv(rfd2, buf, sizeof buf, 0);
#else
		    cc = read(rfd2, buf, sizeof buf);
#endif
		    if (cc <= 0) {
#ifdef WIN32
		      errno = WSAGetLastError();
#endif
		      if (errno != EWOULDBLOCK)
#ifdef FD_SET
			FD_CLR (rfd2, &readfrom);
#else
		      readfrom &= ~(1 << rfd2);
#endif
		    } else
#ifdef WIN32
		      {
			DWORD numWritten;
#ifdef USE_NAMED_PIPE
                        int write_stat;

			EnterCriticalSection (&GlobalCriticalSection);
			write_stat = WriteFile (hNamedPipe, 
			                        (CONST VOID *) buf, cc,
				                &numWritten, &overlap_wr);
			LeaveCriticalSection (&GlobalCriticalSection);
			if (!write_stat &&
			    (GetLastError () == ERROR_IO_PENDING)) {
			  WaitForSingleObject (overlap_wr.hEvent, INFINITE);
			  EnterCriticalSection (&GlobalCriticalSection);
			  GetOverlappedResult (hNamedPipe, &overlap_wr,
					       &numWritten, 0);
			  LeaveCriticalSection (&GlobalCriticalSection);
			  overlap_wr.Offset += numWritten;
			}
#else /* not USE_NAMED_PIPE */
#if 1
			(void)write(2, buf, cc);
#else
			WriteConsole (hStdout,
				      (CONST VOID *) buf, cc,
				      &numWritten, 0);
#endif
#endif /* not USE_NAMED_PIPE */
		      }
#else /* not WIN32 */
		    (void)write(2, buf, cc);
#endif /* not WIN32 */
		  }
#ifdef FD_SET
		if (FD_ISSET (rem, &ready))
#else
		if (ready & (1 << rem)) 
#endif
		  {
			errno = 0;
#ifdef KERBEROS
#endif
#ifdef USE_NAMED_PIPE
			EnterCriticalSection (&GlobalCriticalSection);
#endif
#ifdef WIN32
			cc = recv(rem, buf, sizeof buf, 0);
#else
			cc = read(rem, buf, sizeof buf);
#endif
#ifdef USE_NAMED_PIPE
			LeaveCriticalSection (&GlobalCriticalSection);
#endif
			if (cc <= 0) {
#ifdef WIN32
			        errno = WSAGetLastError();
#endif
				if (errno != EWOULDBLOCK)
#ifdef FD_SET
				        FD_CLR (rem, &readfrom);
#else
					readfrom &= ~(1 << rem);
#endif
			} else
#ifdef WIN32
			  {
			    DWORD numWritten;
#ifdef USE_NAMED_PIPE
                            int write_stat;

			    EnterCriticalSection (&GlobalCriticalSection);
			    write_stat = WriteFile (hNamedPipe,
				                    (CONST VOID *) buf, cc,
				                    &numWritten, &overlap_wr);
			    LeaveCriticalSection (&GlobalCriticalSection);
			    if (!write_stat &&
				(GetLastError () == ERROR_IO_PENDING)) {
			      WaitForSingleObject (overlap_wr.hEvent, INFINITE);
			      EnterCriticalSection (&GlobalCriticalSection);
			      GetOverlappedResult (hNamedPipe, &overlap_wr,
						   &numWritten, 0);
			      LeaveCriticalSection (&GlobalCriticalSection);
			      overlap_wr.Offset += numWritten;
			    }
#else /* not USE_NAMED_PIPE */
#if 1
			    (void)write(1, buf, cc);
#else
			    WriteConsole (hStdout,
					  (CONST VOID *) buf, cc,
					  &numWritten, 0);
#endif
#endif /* not USE_NAMED_PIPE */
			  }
#else /* not WIN32 */
			  (void)write(1, buf, cc);
#endif /* not WIN32 */
		}
	}
#ifdef FD_SET
	while (FD_ISSET (rem, &readfrom) || FD_ISSET (rfd2, &readfrom));
#else
	while (readfrom);
#endif
}

void
sendsig(signo)
	char signo;
{
#ifdef KERBEROS
#endif
#ifdef WIN32
		(void)send(rfd2, &signo, 1, 0);
#else
		(void)write(rfd2, &signo, 1);
#endif
}

#ifdef KERBEROS
/* VARARGS */
warning(va_alist)
va_dcl
{
	va_list ap;
	char *fmt;

	(void)fprintf(stderr, "rsh: warning, using standard rsh: ");
	va_start(ap);
	fmt = va_arg(ap, char *);
	vfprintf(stderr, fmt, ap);
	va_end(ap);
	(void)fprintf(stderr, ".\n");
}
#endif

char *
copyargs(argv)
	char **argv;
{
	register int cc;
	register char **ap, *p;
	char *args, *malloc();

	cc = 0;
	for (ap = argv; *ap; ++ap)
		cc += strlen(*ap) + 1;
	if (!(args = malloc((u_int)cc))) {
		(void)fprintf(stderr, "rsh: %s.\n", strerror(ENOMEM));
		exit(1);
	}
	for (p = args, ap = argv; *ap; ++ap) {
		(void)strcpy(p, *ap);
		for (p = strcpy(p, *ap); *p; ++p);
		if (ap[1])
			*p++ = ' ';
	}
	return(args);
}

usage()
{
	(void)fprintf(stderr,
	    "usage: rsh [-nd%s]%s[-l login] host [command]\n",
#ifdef KERBEROS
	    "", " [-k realm] ");
#else
	    "", " ");
#endif
	exit(1);
}
