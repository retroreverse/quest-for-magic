/*  XXV.CPP - exception variables of a module, and the terminate and unexpected functions.
 *
 *  Part of Borland's 32-bit runtime (cw32mti.lib). Borland never published this file: the runtime source has only the
 *  compiled object. This one was written from the machine code. The public names are Borland's, from the object; the
 *  names of the structure members follow the public names of the static copies.
 */
#include <stdlib.h>
#include <stdio.h>

typedef void (*handler)(void);

struct DebuggerHook {                   /* the debugger finds it by its two marks            */
     unsigned long mark1;
     void *debugger;
     unsigned long mark2;
     handler hook;
     int watching;                      /* set by the debugger                               */
     int event;
     void *argument;
     int details[23];
};

struct ExceptVars {                     /* one for each thread; its address is on the stack  */
     void *CPPexceptionList;
     unsigned long exceptFlags;
     handler debuggerHookFN;
     int *debuggerWatchingP;
     DebuggerHook *debuggerHookDataP;
     handler terminatePTR;
     handler unexpectdPTR;
     char *throwFileName;
     unsigned throwLineNumber;
     char *throwExceptionName;
     void *exceptStaticBuffP;
     void *exceptMemAllocVars;
     char ExceptStaticXbuff[128];
};

struct ExceptDLLinfo {                  /* answer of an EXE to a DLL that asks for its variables */
     unsigned long version;
     ExceptVars *vars;
};

#define OLDEST_VERSION  0x82727349UL
#define NEWEST_VERSION  0x82727359UL

#define EVENT_UNEXPECTED 4
#define EVENT_TERMINATE  5

/*  __StackBase is the compiler's own name for the top of the thread's stack (fs:[4]). The two words below it are the
 *  runtime's.
 */
#define exceptVars      (((ExceptVars **)__StackBase)[-2])
#define destructorCount (((unsigned *)__StackBase)[-1])

void terminate(void);
void unexpected(void);
void _CatchCleanup(void);
void __lockDebuggerData(void);
void __unlockDebuggerData(void);

extern "C" {
void __call_terminate(void);
void __call_unexpected(void);
void _ExceptInit(ExceptVars *vars);
void _GetExceptDLLinfoInternal(ExceptDLLinfo *info);

void * __stdcall GetModuleHandleA(const char *name);
void * __stdcall GetProcAddress(void *module,const char *name);

extern int __debuggerDisableTerminateCallback;
extern char __isDLL;

extern DebuggerHook __export _DebuggerHookData;
}

static void noDebugger(void);

/*  The variables of the first thread: an ExceptVars, member by member.  */
extern "C" {
void *__CPPexceptionList=0;
unsigned long __exceptFlags=0;
handler __debuggerHookFN=noDebugger;
int *__debuggerWatchingP=0;
DebuggerHook *__debuggerHookDataP=0;
handler __terminatePTR=terminate;
handler __unexpectdPTR=unexpected;
char *__throwFileName=0;
unsigned __throwLineNumber=0;
char *__throwExceptionName=0;
void *__exceptStaticBuffP=0;
void *__exceptMemAllocVars=0;
char __ExceptStaticXbuff[128]={0};

}

void
terminate(void)
{
     abort();
}

handler
set_terminate(handler func)
{
     handler old=exceptVars->terminatePTR;

     if (func) {
          exceptVars->terminatePTR=func;
     }
     return(old);
}

void
__call_terminate(void)
{
     handler func;

     if (*exceptVars->debuggerWatchingP && !__debuggerDisableTerminateCallback) {
          __lockDebuggerData();
          exceptVars->debuggerHookDataP->event=EVENT_TERMINATE;
          exceptVars->debuggerHookDataP->argument=(void *)exceptVars->terminatePTR;
          exceptVars->debuggerHookFN();
          __unlockDebuggerData();
          __debuggerDisableTerminateCallback=0;
     }
     flushall();
     func=exceptVars->terminatePTR;
     try {
          func();
     }
     catch (...) {
     }
     abort();
}

void
unexpected(void)
{
     __call_terminate();
}

handler
set_unexpected(handler func)
{
     handler old=exceptVars->unexpectdPTR;

     if (func) {
          exceptVars->unexpectdPTR=func;
     }
     return(old);
}

void
__call_unexpected(void)
{
     handler func;

     if (*exceptVars->debuggerWatchingP) {
          __lockDebuggerData();
          exceptVars->debuggerHookDataP->event=EVENT_UNEXPECTED;
          exceptVars->debuggerHookDataP->argument=(void *)exceptVars->unexpectdPTR;
          __debuggerDisableTerminateCallback=1;
          exceptVars->debuggerHookFN();
          __unlockDebuggerData();
     }
     func=exceptVars->unexpectdPTR;
     func();
     abort();
}

/*  The destructor of the object's real class: from the class description that the virtual table points to.  */
unsigned
__GetPolymorphicDTC(void *object,unsigned vtableOffset)
{
     char *table;

     if (object == NULL) {
          return(0);
     }
     table=*(char **)((char *)object+vtableOffset);
     table-=*(unsigned long *)(table-4);
     table=*(char **)(table-12);
     return(*(unsigned *)(table+32));
}

extern "C" {
unsigned _ExceptVarsSize=sizeof(ExceptVars);
unsigned *_DestructorCountPtr;

DebuggerHook __export _DebuggerHookData={
     0xE91D8BB4UL, NULL, 0x1D3C71FFUL, noDebugger
};
}

void
_ExceptInit(ExceptVars *vars)
{
     ExceptDLLinfo info;
     int newThread=(vars != NULL);

     if (vars) {
          vars->terminatePTR=terminate;
          vars->unexpectdPTR=unexpected;
     }
     else {
          if (__isDLL) {
               void (*ask)(ExceptDLLinfo *)=NULL;
               void *program=GetModuleHandleA(NULL);

               if (program) {
                    ask=(void (*)(ExceptDLLinfo *))GetProcAddress(program,"__GetExceptDLLinfo");
               }
               if (ask) {
                    ask(&info);
                    if (info.version >= OLDEST_VERSION && info.version <= NEWEST_VERSION) {
                         vars=info.vars;
                    }
               }
          }
          if (!vars) {
               _GetExceptDLLinfoInternal(&info);
               vars=info.vars;
          }
     }
     exceptVars=vars;
#ifdef FEBRUARY_1996                    /* the released Borland C++ 5.0: only for a new thread  */
     if (newThread)
#endif
     {
          exceptVars->debuggerWatchingP=&_DebuggerHookData.watching;
          exceptVars->debuggerHookDataP=&_DebuggerHookData;
     }
     if (!newThread) {
          _DestructorCountPtr=&destructorCount;
     }
     destructorCount=0;
     exceptVars->exceptFlags=0;
}

static void
noDebugger(void)
{
}

void
_GetExceptDLLinfoInternal(ExceptDLLinfo *info)
{
     __exceptStaticBuffP=exceptVars->ExceptStaticXbuff;
     __debuggerWatchingP=&_DebuggerHookData.watching;
     __debuggerHookDataP=&_DebuggerHookData;
     info->version=OLDEST_VERSION;
     info->vars=(ExceptVars *)&__CPPexceptionList;
}
