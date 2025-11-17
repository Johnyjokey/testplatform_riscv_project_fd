#ifndef _GLUE_H
#define _GLUE_H
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include "core.h"
#include "uart.h"
#define STDIO_UART UART

//#define USE_DYNAMIC_ATEXIT
#ifndef USE_DYNAMIC_ATEXIT
#define MAX_ATEXIT_FUNCS 16
#endif


#define read _read
#define write _write
#define open _open
#define close _close
#define sbrk _sbrk
#define isatty _isatty
#define lseek _lseek
#define fstat _fstat
#define getpid _getpid
#define kill _kill
#define print _print
#define putnum _putnum
#define exit _exit

int atexit(void (*func)(void));
unsigned char inbyte();
void _exit(int sig);
int outbyte(unsigned char data);
int havebyte();
int read(int fd, char *buf, int nbytes);
int write(int fd, char *buf, int nbytes);
int open(char *buf, int flags, int mode);
int close(int fd);
caddr_t sbrk(int nbytes);
int isatty(int fd);
off_t lseek(int fd,off_t offset , int whence);
int fstat(int fd, struct stat *buf);
int getpid();
int kill(int pid,int sig);
int print(char *ptr) ;
int putnum (unsigned int num);

#endif