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
 *     QM.C                                                                *
 *     Quest for Magic Game Service Handler                                *
 *                                                                         *
 *     By - Tim Stryker and Scott Brinker            11/17/86              *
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
 *     QM.C                                                                *
 *     Quest for Magic Game Service Handler                                *
 *                                                                         *
 *     By - Tim Stryker and Scott Brinker            11/17/86              *
 *                                                                         *
 ***************************************************************************/
#endif

#include "gcomm.h"
#include "majorbbs.h"
#include "qm.h"
#include "galqm.h"

#ifdef GCWINNT
GBOOL qfminj(VOID);
#else
STATIC int qfminj(void);
#endif

#ifdef GCWINNT
INT qfmstt;
#else
int qfmstt;
#endif
struct module qfmmod={        /* module interface block               */
     "",                      /*    name used to refer to this module */
     NULL,                    /*    user logon supplemental routine   */
     magicq,                  /*    input routine if selected         */
     dfsthn,                  /*    status-input routine if selected  */
     qfminj,                  /*    "injoth" routine for this module  */
     NULL,                    /*    user logoff supplemental routine  */
     qmhup,                   /*    hangup (lost carrier) routine     */
     NULL,                    /*    midnight cleanup routine          */
     qmdela,                  /*    delete-account routine            */
     qmsdn                    /*    finish-up (sys shutdown) routine  */
};

#ifdef GCWINNT
INT nov3rs;                   /* number of players for Virtue 3       */
#else
int nov3rs;                   /* number of players for Virtue 3       */
#endif

#ifdef GCWINNT
DFAFILE *qmbb;
HMCVFILE qmmsg;
#else
BTVFILE *qmbb;
FILE *qmmsg;
#endif

struct qmplayer *qmplayer,*playpt;
struct qmplayer *othppt;

#ifdef GCWINNT
CHAR *qfmatr;                 /* attribute for displayed QFM text          */
#else
char *qfmatr;                 /* attribute for displayed QFM text          */
#endif

#ifdef GCWINNT
VOID EXPORT
init__questfm(VOID)
#else
void EXPORT
init__questfm(void)
#endif
{
     stzcpy(qfmmod.descrp,gmdnam("GALQFM.MDF"),MNMSIZ);
     qfmstt=register_module(&qfmmod);
     inispl();
     qmmsg=opnmsg("galqm.mcv");
     qfmatr=stgopt(QFMATR);
     nov3rs=numopt(NOV3RS,1,64);
#ifdef GCWINNT
     qmbb=dfaOpen("galqusr.dat",sizeof(struct qmplayer), NULL);
#else
     qmbb=opnbtv("galqusr.dat",sizeof(struct qmplayer));
#endif
     qmplayer=(struct qmplayer *)alczer(nterms*sizeof(struct qmplayer));
}

#ifdef GCWINNT
VOID EXPORT
initwc__questfm(VOID)
#else
int
magicq(void)
#endif
{
#ifdef GCWINNT
     init__questfm();
}

GBOOL
magicq(VOID)
{
     INT i,bad=0,len;
#else
     int i,bad=0,len;
#endif

     setmbk(qmmsg);
#ifdef GCWINNT
     dfaSetBlk(qmbb);
#else
     setbtv(qmbb);
#endif
     playpt=&qmplayer[usrnum];
     if (sameas(margv[0],"exit") || sameas(margv[0],"x")) {
          if (playpt->flags&INQM) {
               qmxitroom(playpt,rawmsg(QMXXX205));
          }
          prfmsg(QMXXX100);
          playpt->flags&=~INQM;
          btupmt(usrnum,0);
          return(0);
     }
     switch (usrptr->substt) {
     case 0:
          prf(qfmatr);
          if (playpt->flags&ONSYS) {
               invrou();
               playpt->flags|=INQM;
               playpt->channel=usrnum;
               if (playpt->flags&SYSOP) {
                   qmentroom(playpt,playpt->room,rawmsg(QMXXX200));
               }
               else {
                    qmentroom(playpt,playpt->room,rawmsg(QMXXX201));
               }
               usrptr->substt=7;
               btupmt(usrnum,'>');
          }
#ifdef GCWINNT
          else if (dfaAcqEQ(playpt,usaptr->userid,0)) {
#else
          else if (acqbtv(playpt,usaptr->userid,0)) {
#endif
               rest4p();
               playpt->flags&=~INQM;
               prfmsg(QMXXX101);
               qmoutall();
               invrou();
               playpt->channel=usrnum;
               playpt->flags|=INQM;
               if (playpt->flags&SYSOP) {
                    qmentroom(playpt,playpt->room,rawmsg(QMXXX202));
               }
               else {
                    qmentroom(playpt,playpt->room,rawmsg(QMXXX203));
               }
               usrptr->substt=7;
               btupmt(usrnum,'>');
          }
          else {
               prfmsg(B4PLAY);
               outprf(usrnum);
               usrptr->substt=1;
          }
          break;
     case 1:
          strlwr(margv[0]);
          margv[0][0]=toupper(margv[0][0]);
          len=strlen(margv[0]);
          if (pfnlvl > 0) {
               prfmsg(FOULID);
               outprf(usrnum);
               break;
          }
          if (margc != 1) {
               bad=1;
          }
          else {
               for (i=0 ; i < len ; i++) {
                    if (digalw ? !isalnum(margv[0][i])
                        : !isalpha(margv[0][i])) {
                         bad=1;
                         break;
                    }
               }
          }
          if (bad || len < 3 || len > (PIDSIZ-1)) {
               prfmsg(BADPID);
               prfmsg(B4PLA2);
          }
#ifdef GCWINNT
          else if ((sameas(margv[0],"Sysop") && !sameas(usaptr->userid,"Sysop"))
                   || dfaQueryEQ(margv[0],1)) {
#else
          else if ((sameas(margv[0],"Sysop") && !sameas(usaptr->userid,"Sysop"))
                   || qeqbtv(margv[0],1)) {
#endif
               prfmsg(NTGOOD);
               prfmsg(B4PLA2);
          }
          else {
               inipyr(usrnum,margv[0]);
               prep4d();
#ifdef GCWINNT
               dfaInsert(playpt);
#else
               insbtv(playpt);
#endif
               rest4p();
               prfmsg(GOODPD,margv[0]);
               usrptr->substt=2;
               btupmt(usrnum,'>');
          }
          outprf(usrnum);
          break;
     case 2:
          prfmsg(INTROA);
          outprf(usrnum);
          usrptr->substt=3;
          break;
     case 3:
          prfmsg(INTROB);
          outprf(usrnum);
          usrptr->substt=4;
          break;
     case 4:
          prfmsg(INTROC);
          outprf(usrnum);
          usrptr->substt=5;
          break;
     case 5:
          prfmsg(QMXXX102);
          qmoutall();
          playpt->flags|=INQM;
          qmentroom(playpt,&qmrooms[0],rawmsg(QMXXX204));
          usrptr->substt=7;
          break;
     case 6:
     case 7:
          switch (margc) {
          case 0:
               margv[0]="nada";
          case 1:
               margv[1]="nobody";
          case 2:
               margv[2]="nothing";
          case 3:
               margv[3]="noway";
          case 4:
               margv[4]="nowhere";
          case 5:
               margv[5]="nohow";
          }
          decode();
          break;
     }
     return(1);
}

#ifdef GCWINNT
GBOOL
qfminj(VOID)                  /* Quest for Magic injoth() routine handler  */
#else
STATIC int
qfminj(void)                  /* Quest for Magic injoth() routine handler  */
#endif
{
     dftinj();
     btuxmn(othusn,qfmatr);
     return(1);
}

#ifdef GCWINNT
VOID
#else
void
#endif
inipyr(usrnum,plyrid)
#ifdef GCWINNT
INT usrnum;
CHAR *plyrid;
#else
int usrnum;
char *plyrid;
#endif
{
#ifdef GCWINNT
     CHAR newpid[PIDSIZ];
#else
     char newpid[PIDSIZ];
#endif
     struct qmplayer *playpt;
     struct usracc *usaptr;

     stzcpy(newpid,plyrid,PIDSIZ);
     playpt=&qmplayer[usrnum];
     usaptr=uacoff(usrnum);
     setmem(playpt,sizeof(struct qmplayer),0);
     strcpy(playpt->plyrid,newpid);
     strcpy(playpt->userid,usaptr->userid);
     strcpy(playpt->altid,newpid);
     playpt->descrpt=(usaptr->sex == 'M' ? NORMM : NORMF);
     strcpy(playpt->hisher,usaptr->sex == 'M' ? "his" : "her");
     playpt->hits=playpt->maxhit=10;
     playpt->aura=SEEOBJ+SEEPYR+PICOBJ;
     playpt->flags=ONSYS+(usrptr->flags&MASTER ? SYSOP : 0);
     playpt->room=&qmrooms[0];
     playpt->channel=usrnum;
}

#ifdef GCWINNT
VOID
qmhup(VOID)
#else
void
qmhup(void)
#endif
{
     playpt=&qmplayer[usrnum];
     if (playpt->flags&ONSYS) {
          setmbk(qmmsg);
#ifdef GCWINNT
          dfaSetBlk(qmbb);
#else
          setbtv(qmbb);
#endif
          if (playpt->flags&INQM) {
               qmxitroom(playpt,rawmsg(QMXXX206));
          }
          prep4d();
#ifdef GCWINNT
          dfaGetEQ(NULL,usaptr->userid,0);
          dfaUpdate(playpt);
#else
          geqbtv(NULL,usaptr->userid,0);
          updbtv(playpt);
#endif
          setmem(playpt,sizeof(struct qmplayer),0);
     }
}

#ifdef GCWINNT
VOID
prep4d(VOID)
#else
void
prep4d(void)
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

     playpt->room=(struct room *)(playpt->room-qmrooms);
     for (i=0 ; i < playpt->nitems ; i++) {
          playpt->items[i]=(struct item *)(playpt->items[i]-qmitems);
     }
}

#ifdef GCWINNT
VOID
rest4p(VOID)
#else
void
rest4p(void)
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

#ifdef GCWINNT
     playpt->room=&qmrooms[(INT)playpt->room];
#else
     playpt->room=&qmrooms[(int)playpt->room];
#endif
     for (i=0 ; i < playpt->nitems ; i++) {
#ifdef GCWINNT
          playpt->items[i]=&qmitems[(INT)playpt->items[i]];
#else
          playpt->items[i]=&qmitems[(int)playpt->items[i]];
#endif
     }
}

#ifdef GCWINNT
VOID
#else
void
#endif
qmdela(userid)
#ifdef GCWINNT
CHAR *userid;
#else
char *userid;
#endif
{
#ifdef GCWINNT
     dfaSetBlk(qmbb);
     if (dfaAcqEQ(NULL,userid,0)) {
          dfaDelete();
#else
     setbtv(qmbb);
     if (acqbtv(NULL,userid,0)) {
          delbtv();
#endif
     }
}

#ifdef GCWINNT
VOID
qmsdn(VOID)
#else
void
qmsdn(void)
#endif
{
#ifdef GCWINNT
     dfaClose(qmbb);
#else
     clsbtv(qmbb);
#endif
}

#ifndef GCWINNT

#endif
