#ifdef GCWINNT
/***************************************************************************
 *                                                                         *
 *     QUEST FOR MAGIC Version 3.0                                         *
 *                                                                         *
 *     Copyright (C) 1986-1992 GALACTICOMM, Inc.    All Rights Reserved.   *
 *                                                                         *
 ***************************************************************************
 * GALACTICOMM Software License Agreement                                  *
 *                                                                         *
 * GALACTICOMM, Inc., grants you a fully paid, perpetual, worldwide,       *
 * non-exclusive license to use, transfer, share, modify, delete, and      *
 * incorporate this Software into products copyrighted, patented,          *
 * subject to trade secret or other intellectual protection rights         *
 * asserted by you.                                                        *
 *                                                                         *
 * This Software is provided "as is", without warranty of any kind,        *
 * either expressed or implied, including, but not limited to, the implied *
 * warranties of merchantability and fitness for a particular purpose.     *
 *                                                                         *
 * This license is effective as LONG as this declaration is preserved in   *
 * its entirety in this Software and any copies or derivatives.            *
 *                                                                         *
 ***************************************************************************
 *                                                                         *
 *     QMUTL.C                                                             *
 *     Quest for Magic Game Handler Utilities                              *
 *                                                                         *
 *     By - Tim Stryker and Scott Brinker      11/18/86                    *
 *                                                                         *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *     QUEST FOR MAGIC Version 3.0                                         *
 *                                                                         *
 *     Copyright (C) 1986-1992 GALACTICOMM, Inc.    All Rights Reserved.   *
 *                                                                         *
 ***************************************************************************
 * GALACTICOMM Software License Agreement                                  *
 *                                                                         *
 * GALACTICOMM, Inc., grants you a fully paid, perpetual, worldwide,       *
 * non-exclusive license to use, transfer, share, modify, delete, and      *
 * incorporate this Software into products copyrighted, patented,          *
 * subject to trade secret or other intellectual protection rights         *
 * asserted by you.                                                        *
 *                                                                         *
 * This Software is provided "as is", without warranty of any kind,        *
 * either expressed or implied, including, but not limited to, the implied *
 * warranties of merchantability and fitness for a particular purpose.     *
 *                                                                         *
 * This license is effective as long as this declaration is preserved in   *
 * its entirety in this Software and any copies or derivatives.            *
 *                                                                         *
 ***************************************************************************
 *                                                                         *
 *     QMUTL.C                                                             *
 *     Quest for Magic Game Handler Utilities                              *
 *                                                                         *
 *     By - Tim Stryker and Scott Brinker      11/18/86                    *
 *                                                                         *
 ***************************************************************************/
#endif

#include "gcomm.h"
#include "majorbbs.h"
#include "galqm.h"
#include "qm.h"

static
#ifdef GCWINNT
INT nrooms;                   /* scratch vbl for use by qmoutnear & outfar   */
#else
int nrooms;                   /* scratch vbl for use by qmoutnear & outfar   */
#endif
static
struct room *rooms[17];       /* scratch array for use by qmoutnear & outfar */
static
struct qmplayer *pspp;          /* scratch vbl used by inpsee & nxpsee       */

#ifdef GCWINNT
VOID outlist(struct room *roompt);
#else
void outlist(struct room *roompt);
#endif

#ifdef GCWINNT
VOID
outothr(VOID)                           /* send prf to all others in room  */
#else
void
outothr(void)                           /* send prf to all others in room  */
#endif
{
     struct qmplayer *pp;

     for (pp=playpt->room->roomhdr ; pp != NULL ; pp=pp->plink) {
          if (pp != playpt) {
               outprf(pp->channel);
          }
     }
     clrprf();
}

#ifdef GCWINNT
VOID
#else
void
#endif
outowfs(playpt,auraf)                   /*  send prf to others/with flags  */
struct qmplayer *playpt;
#ifdef GCWINNT
LONG auraf;
#else
long auraf;
#endif
{
     struct qmplayer *pp;

     for (pp=playpt->room->roomhdr ; pp != NULL ; pp=pp->plink) {
          if (pp != playpt && (pp->aura&auraf)) {
               outprf(pp->channel);
          }
     }
     clrprf();
}

#ifdef GCWINNT
VOID
#else
void
#endif
outevbt(doplyr)                         /*  send prf w/ two exceptions     */
struct qmplayer *doplyr;
{
     struct qmplayer *pp;

     for (pp=playpt->room->roomhdr ; pp != NULL ; pp=pp->plink) {
          if (pp != playpt && pp != doplyr) {
               outprf(pp->channel);
          }
     }
     clrprf();
}

#ifdef GCWINNT
VOID
#else
void
#endif
qmoutroom(rmptr)                          /*  send prf to all in a room      */
struct room *rmptr;
{
     struct qmplayer *pp;

     for (pp=rmptr->roomhdr ; pp != NULL ; pp=pp->plink) {
          outprf(pp->channel);
     }
     clrprf();
}

#ifdef GCWINNT
VOID
qmoutall(VOID)                            /*  send prf to all on game        */
#else
void
qmoutall(void)                            /*  send prf to all on game        */
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif
     struct qmplayer *pp;

     for (i=0,pp=qmplayer ; i < nterms ; i++,pp++) {
          if (pp->flags&INQM) {
               outprf(pp->channel);
          }
     }
     clrprf();
}

#ifdef GCWINNT
VOID
qmoutnear(VOID)                           /*  send prf to nearby rooms       */
#else
void
qmoutnear(void)                           /*  send prf to nearby rooms       */
#endif
{
     nrooms=1;
     rooms[0]=playpt->room;
     outnsew(playpt->room);
}

#ifdef GCWINNT
VOID
outfar(VOID)                            /*  send prf to far rooms          */
#else
void
outfar(void)                            /*  send prf to far rooms          */
#endif
{                                       /* must call qmoutnear before this!! */
     outnsew(&qmrooms[playpt->room->inorth]);
     outnsew(&qmrooms[playpt->room->isouth]);
     outnsew(&qmrooms[playpt->room->ieast]);
     outnsew(&qmrooms[playpt->room->iwest]);
}

#ifdef GCWINNT
VOID
#else
void
#endif
outnsew(plyroom)                        /* qmoutnear/outfar utility          */
struct room *plyroom;
{
     if (plyroom != NOROOM) {
          outlist(&qmrooms[plyroom->inorth]);
          outlist(&qmrooms[plyroom->isouth]);
          outlist(&qmrooms[plyroom->ieast]);
          outlist(&qmrooms[plyroom->iwest]);
     }
}

#ifdef GCWINNT
VOID
#else
void
#endif
outlist(roompt)                  /* qmoutnear/outfar utility          */
struct room *roompt;
{
     struct room **rmptpt;
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

     if (roompt != NOROOM) {
          for (i=0,rmptpt=rooms ; i < nrooms ; i++,rmptpt++) {
               if (roompt == *rmptpt) {
                    return;
               }
          }
          *rmptpt=roompt;
          nrooms++;
          qmoutroom(roompt);
     }
}

#ifdef GCWINNT
LONG
#else
long
#endif
seeflg(invflg)
#ifdef GCWINNT
LONG invflg;
#else
long invflg;
#endif
{
#ifdef GCWINNT
     LONG retval;
#else
     long retval;
#endif

     if (invflg&INVIS3) {
          retval=0L;
     }
     else if (invflg&INVIS2) {
          retval=SEEIN2;
     }
     else if (invflg&INVIS1) {
          retval=SEEIN1|SEEIN2;
     }
     else  {
          retval=SEEPYR;
     }
     return(retval);
}

#ifdef GCWINNT
VOID
#else
void
#endif
qmxitroom(pp,xitdesc)                     /*  exit room function             */
struct qmplayer *pp;
#ifdef GCWINNT
CHAR *xitdesc;
#else
char *xitdesc;
#endif
{
     struct qmplayer **pyptpt;

     prf("***\r%s has just %s!\r",pp->plyrid,xitdesc);
     outowfs(pp,seeflg(pp->aura));
     for (pyptpt=&(pp->room->roomhdr) ; *pyptpt != pp ; ) {
          pyptpt=&((*pyptpt)->plink);
     }
     *pyptpt=pp->plink;
}

#ifdef GCWINNT
VOID
#else
void
#endif
qmentroom(pp,destrm,entdesc)            /*  enter room function            */
struct qmplayer *pp;
struct room *destrm;
#ifdef GCWINNT
CHAR *entdesc;
#else
char *entdesc;
#endif
{
     pp->plink=destrm->roomhdr;
     destrm->roomhdr=pp;
     pp->room=destrm;
     prf("***\r%s has just %s!\r",pp->plyrid,entdesc);
     outowfs(pp,seeflg(pp->aura));
     if (pp->flags&BRIEF) {
#ifdef GCWINNT
          prfmsg(QMUTL102,(CHAR *)(pp->room->brdesc));
#else
          prfmsg(QMUTL102,(char *)(pp->room->brdesc));
#endif
     }
     else {
          prfmsg(pp->room->desc);
     }
     seeitms(pp);
     seepyrs(pp);
     outprf(pp->channel);
}

#ifdef GCWINNT
VOID
#else
void
#endif
seeitms(pp)                             /*  see items in room function     */
struct qmplayer *pp;
{
#ifdef GCWINNT
     CHAR *pprobl;
     CHAR *iitems;
     CHAR *anitno();
     INT nitms,i;
#else
     char *pprobl;
     char *iitems;
     char *anitno();
     int nitms,i;
#endif

     if (pp->aura&SEEOBJ) {
#ifdef GCWINNT
          pprobl=(CHAR *)(pp->room->objloc);
#else
          pprobl=(char *)(pp->room->objloc);
#endif
          iitems=pp->room->iitems;
          switch (nitms=pp->room->nitems) {
          case 0:
               prfmsg(QMUTL103,pprobl);
               break;
          case 1:
               prfmsg(QMUTL104,anitno(iitems[0]),pprobl);
               break;
          case 2:
               prfmsg(QMUTL105,anitno(iitems[0]));
               prfmsg(QMUTL106,anitno(iitems[1]),pprobl);
               break;
          default:
               prfmsg(QMUTL107);
               for (i=0 ; i < nitms-1 ; i++) {
                    prfmsg(QMUTL108,anitno(iitems[i]));
               }
               prfmsg(QMUTL109,anitno(iitems[nitms-1]),pprobl);
          }
     }
}

#ifdef GCWINNT
CHAR *
#else
char *
#endif
anitno(itmno)                        /* a/an and item name by item number  */
#ifdef GCWINNT
INT itmno;
#else
int itmno;
#endif
{
#ifdef GCWINNT
     CHAR *anitmn();
#else
     char *anitmn();
#endif

     return(anitmn(&qmitems[itmno]));
}

#ifdef GCWINNT
VOID
invrou(VOID)                            /*  see items in room function     */
#else
void
invrou(void)                            /*  see items in room function     */
#endif
{
     prfmsg(QMUTL110);
     invutl(playpt);
     outprf(usrnum);
     if (playpt->flags&INQM) {
          prfmsg(QMUTL111,playpt->altid);
          outowfs(playpt,SEEPYR);
     }
}

#ifdef GCWINNT
VOID
#else
void
#endif
invutl(ppt)
struct qmplayer *ppt;
{
     struct item **items;
#ifdef GCWINNT
     CHAR *anitmn();
     INT nitms,i;
#else
     char *anitmn();
     int nitms,i;
#endif

     items=ppt->items;
     switch (nitms=ppt->nitems) {
     case 0:
          prfmsg(QMUTL112);
          break;
     case 1:
          prfmsg(QMUTL113,anitmn(items[0]));
          break;
     case 2:
          prfmsg(QMUTL114,anitmn(items[0]));
          prfmsg(QMUTL115,anitmn(items[1]));
          break;
     default:
           for (i=0 ; i < nitms-1 ; i++) {
               prfmsg(QMUTL116,anitmn(items[i]));
          }
          prfmsg(QMUTL117,anitmn(items[nitms-1]));
     }
}

#ifdef GCWINNT
CHAR *
#else
char *
#endif
anitmn(itm)                             /* "a" or "an" for object utlity   */
struct item *itm;
{

#ifdef GCWINNT
     static CHAR rtval[30];
#else
     static char rtval[30];
#endif

     if (itm->flags&USEAN) {
          strcpy(rtval,"an ");
     }
     else {
          strcpy(rtval,"a ");
     }
     strcat(rtval,itm->name);
     return(rtval);
}

#ifdef GCWINNT
CHAR *
#else
char *
#endif
aoran(noun)                             /* "a" or "an" utility for any noun*/
#ifdef GCWINNT
CHAR *noun;                             /* (returns "a foo" or "an akko")  */
#else
char *noun;                             /* (returns "a foo" or "an akko")  */
#endif
{
#ifdef GCWINNT
     static CHAR totstg[40];
#else
     static char totstg[40];
#endif

     switch (tolower(*noun)) {
     case 'a':
     case 'e':
     case 'i':
     case 'o':
     case 'u':
          strcpy(totstg,"an ");
          break;
     default:
          strcpy(totstg,"a ");
     }
     strcat(totstg,noun);
     return(totstg);
}

#ifdef GCWINNT
VOID
#else
void
#endif
seepyrs(pp)                             /*  see players in room function   */
struct qmplayer *pp;
{
     struct qmplayer *nxpsee();
#ifdef GCWINNT
     INT npyr,i;
#else
     int npyr,i;
#endif

     if (pp->aura&SEEPYR) {
          inpsee(pp);
          switch (npyr=npysee(pp)) {
          case 0:
               break;
          case 1:
               prfmsg(QMUTL118,nxpsee(pp)->plyrid);
               break;
          case 2:
               prfmsg(QMUTL119,nxpsee(pp)->plyrid,nxpsee(pp)->plyrid);
               break;
          default:
               prfmsg(QMUTL120);
               for (i=0 ; i < npyr-1 ; i++) {
                    prfmsg(QMUTL121,nxpsee(pp)->plyrid);
               }
               prfmsg(QMUTL122,nxpsee(pp)->altid);
          }
     }
}

#ifdef GCWINNT
INT
#else
int
#endif
npysee(pp)                              /* function: how many players seen */
struct qmplayer *pp;
{
     struct qmplayer *op;
#ifdef GCWINNT
     INT retval;
#else
     int retval;
#endif

     for (op=pp->room->roomhdr,retval=0 ; op != NULL ; op=op->plink) {
          if (op != pp && (!(op->aura&INVIS1) || (pp->aura&SEEIN1))) {
               retval++;
          }
     }
     return(retval);
}

#ifdef GCWINNT
VOID
#else
void
#endif
inpsee(pp)                              /* initialization of see players utl*/
struct qmplayer *pp;
{
     pspp=pp->room->roomhdr;
}

struct qmplayer *
nxpsee(pp)                              /* link-list continuation: seeplyrs*/
struct qmplayer *pp;
{
     struct qmplayer *opspp;

     while (pspp != NULL) {
          opspp=pspp;
          pspp=pspp->plink;
          if (opspp != pp && (!(opspp->aura&INVIS1) || (pp->aura&SEEIN1))) {
               return(opspp);
          }
     }
     return(NULL);
}

#ifdef GCWINNT
INT
#else
int
#endif
npyroom(room)                           /* number of players in room utl.  */
struct room *room;
{
     struct qmplayer *pp;
#ifdef GCWINNT
     INT retval;
#else
     int retval;
#endif

     for (pp=room->roomhdr,retval=0 ; pp != NULL ; pp=pp->plink,retval++) {
     }
     return(retval);
}

#ifdef GCWINNT
VOID
rst4say(VOID)                           /* prepare input for "say" format  */
#else
void
rst4say(void)                           /* prepare input for "say" format  */
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

     for (i=1 ; i < margc-1 ; i++) {
          *margn[i]=' ';
     }
}

#ifdef GCWINNT
VOID
rst4whs(VOID)
#else
void
rst4whs(void)
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

     for (i=3 ; i < margc-1 ; i++) {
          *margn[i]=' ';
     }
}

struct item *
getpitm(who,name)                       /* get a player's item utlity      */
struct qmplayer *who;                   /* for use: get/drop/look/becute et*/
#ifdef GCWINNT
CHAR *name;
#else
char *name;
#endif
{
#ifdef GCWINNT
     INT i,looplim;
#else
     int i,looplim;
#endif
     struct item **itmppt,*retval;

     for (i=0,itmppt=who->items,looplim=who->nitems ; i < looplim ; i++) {
          if (sameto(name,(*itmppt)->name)) {
               retval=*itmppt;
               if (i != looplim-1) {
                    *itmppt=who->items[looplim-1];
               }
               who->nitems--;
               return(retval);
          }
          itmppt++;
     }
     return(NULL);
}

struct item *
getritm(where,name)                     /* get item in room utility        */
struct room *where;                     /* for use: get/look/becute etc.   */
#ifdef GCWINNT
CHAR *name;
#else
char *name;
#endif
{
#ifdef GCWINNT
     INT i,looplim;
     CHAR *itm;
#else
     int i,looplim;
     char *itm;
#endif
     struct item *retval;

     for (i=0,itm=where->iitems,looplim=where->nitems ; i < looplim ; i++) {
          if (sameto(name,qmitems[itm[i]].name)) {
               retval=&qmitems[itm[i]];
               if (i != looplim-1) {
                    where->iitems[i]=where->iitems[looplim-1];
               }
               where->nitems--;
               return(retval);
          }
     }
     return(NULL);
}

#ifdef GCWINNT
INT
#else
int
#endif
putpitm(who,itmptr)
struct qmplayer *who;
struct item *itmptr;
{
     if (who->nitems >= MXITEM) {
          return(0);
     }
     who->items[who->nitems++]=itmptr;
     return(1);
}

#ifdef GCWINNT
INT
#else
int
#endif
putritm(where,itmptr)
struct room *where;
struct item *itmptr;
{
     if (where->nitems >= MXITEM) {
          return(0);
     }
#ifdef GCWINNT
     where->iitems[where->nitems++]=(CHAR)(itmptr-qmitems);
#else
     where->iitems[where->nitems++]=(char)(itmptr-qmitems);
#endif
     return(1);
}

struct item *
locitm(itmnam)
#ifdef GCWINNT
CHAR *itmnam;
#else
char *itmnam;
#endif
{
     struct item *itmptr;

     if ((itmptr=getpitm(playpt,itmnam)) == NULL) {
          if ((itmptr=getritm(playpt->room,itmnam)) == NULL) {
               return(NULL);
          }
          putritm(playpt->room,itmptr);
     }
     else {
          putpitm(playpt,itmptr);
     }
     return(itmptr);
}

struct qmplayer *
qmfndplyr(name)
#ifdef GCWINNT
CHAR *name;
#else
char *name;
#endif
{
     struct qmplayer *pp;

     for (pp=playpt->room->roomhdr ; pp != NULL ; pp=pp->plink) {
          if ((seeflg(pp->aura)&playpt->aura) && sameto(name,pp->plyrid)) {
               return(pp);
          }
     }
     return(NULL);
}

struct qmplayer *
plyrqm(name)
#ifdef GCWINNT
CHAR *name;
#else
char *name;
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif
     struct qmplayer *pp;

     for (i=0,pp=qmplayer ; i < nterms ; i++,pp++) {
          if ((pp->flags&INQM) && sameas(name,pp->plyrid)) {
               return(pp);
          }
     }
     return(NULL);
}

#ifdef GCWINNT
VOID
bagthe(VOID)
#else
void
bagthe(void)
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

     for (i=0 ; i < margc-1 ; i++) {
          if (sameas(margv[i],"the")
           || sameas(margv[i],"a")
           || sameas(margv[i],"an")) {
               *margn[i]=' ';
               margc--;
#ifdef GCWINNT
               movmem(&margv[i+1],&margv[i],(margc-i)*sizeof(CHAR *));
               movmem(&margn[i+1],&margn[i],(margc-i)*sizeof(CHAR *));
#else
               movmem(&margv[i+1],&margv[i],(margc-i)*sizeof(char *));
               movmem(&margn[i+1],&margn[i],(margc-i)*sizeof(char *));
#endif
          }
     }
}

#ifdef GCWINNT
VOID
qmbagprep(VOID)
#else
void
qmbagprep(void)
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

     for (i=0 ; i < margc-1 ; i++) {
          if (sameas(margv[i],"at")
           || sameas(margv[i],"in")
           || sameas(margv[i],"to")
           || sameas(margv[i],"on")
           || sameas(margv[i],"of")
           || sameas(margv[i],"under")
           || sameas(margv[i],"inside")) {
               *margn[i]=' ';
               margc--;
#ifdef GCWINNT
               movmem(&margv[i+1],&margv[i],(margc-i)*sizeof(CHAR *));
               movmem(&margn[i+1],&margn[i],(margc-i)*sizeof(CHAR *));
#else
               movmem(&margv[i+1],&margv[i],(margc-i)*sizeof(char *));
               movmem(&margn[i+1],&margn[i],(margc-i)*sizeof(char *));
#endif
          }
     }
}

#ifdef GCWINNT
VOID
#else
void
#endif
killpyr(pp)
struct qmplayer *pp;
{
     qmxitroom(pp,rawmsg(QMUTL201));
     inipyr(pp->channel,pp->plyrid);
     pp->flags|=INQM;
     qmentroom(pp,&qmrooms[0],rawmsg(QMUTL200));
}

#ifdef GCWINNT
CHAR *
#else
char *
#endif
namize(stg)
#ifdef GCWINNT
CHAR *stg;
#else
char *stg;
#endif
{
#ifdef GCWINNT
     CHAR *tmp;
     static CHAR namstg[40];
#else
     char *tmp;
     static char namstg[40];
#endif

     namstg[0]=toupper(*stg);
     for (tmp=namstg+1 ; *++stg != '\0' ; ) {
          *tmp++=tolower(*stg);
     }
     *tmp='\0';
     return(namstg);
}

#ifdef GCWINNT
VOID
#else
void
#endif
xmunum(msgno)
#ifdef GCWINNT
INT msgno;
#else
int msgno;
#endif
{
     btuxmt(usrnum,rawmsg(msgno));
}

#ifndef GCWINNT

#endif
