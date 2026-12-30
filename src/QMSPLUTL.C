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
 *     QMSPLUTL.C                                                          *
 *     Quest for Magic Spell Utilities and Timer Routines                  *
 *                                                                         *
 *     By - Scott Brinker and Tim Stryker      11/21/86                    *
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
 *     QMSPLUTL.C                                                          *
 *     Quest for Magic Spell Utilities and Timer Routines                  *
 *                                                                         *
 *     By - Scott Brinker and Tim Stryker      11/21/86                    *
 *                                                                         *
 ***************************************************************************/
#endif

#include "gcomm.h"
#include "majorbbs.h"
#include "galqm.h"
#include "qm.h"

extern
#ifdef GCWINNT
HMCVFILE qmmsg;
#else
FILE *qmmsg;
#endif

#ifdef GCWINNT
INT bs,sbs,mbs,embs;
#else
int bs,sbs,mbs,embs;
#endif

#ifdef GCWINNT
VOID
inispl(VOID)                  /* initialization at system boot time   */
#else
void
inispl(void)                  /* initialization at system boot time   */
#endif
{
     bs=0;
     mbs=0;
     embs=0;
     sbs=0;
     rtkick(5,decspu);
}

#ifdef GCWINNT
VOID
decspu(VOID)
#else
void
decspu(void)
#endif
{
#ifdef GCWINNT
     INT i;
#else
     int i;
#endif

     setmbk(qmmsg);
     if (bs < 32) {
          bs++;
     }
     else {
          bs=0;
          prfmsg(QMSPL100);
          qmoutall();
     }
     if (mbs < 67) {
          mbs++;
     }
     else {
          mbs=0;
          prfmsg(QMSPL101);
          qmoutall();
     }
     if (sbs < 51) {
          sbs++;
     }
     else {
          sbs=0;
          prfmsg(QMSPL102);
          qmoutroom(&qmrooms[187]);
     }
     if (embs < 100) {
          embs++;
     }
     else {
          embs=0;
          prfmsg(QMSPL103);
          qmoutroom(&qmrooms[21]);
     }
     for (i=0,playpt=qmplayer ; i < nterms ; i++,playpt++) {
          usaptr=uacoff(i);
          if (playpt->flags&INQM) {
               if (playpt->spluse > 0) {
                    playpt->spluse-=10;
               }
               if (playpt->invtimer > 0 && (playpt->invtimer-=10) <= 0) {
                    if (playpt->aura&(INVIS1+INVIS2+INVIS3)) {
                         playpt->aura&=~(INVIS1+INVIS2+INVIS3);
                         prfmsg(BVISP);
                    }
                    else {
                         prfmsg(BNODRG);
                    }
                    outprf(playpt->channel);
                    prfmsg(BVISO1,playpt->altid);
                    strcpy(playpt->altid,playpt->plyrid);
                    strcpy(playpt->hisher,usaptr->sex == 'M' ? "his" : "her");
                    if (playpt->descrpt == DRAGON) {
                         playpt->descrpt=(sameas(playpt->hisher,"his") ? NORMM : NORMF);
                    }
                    prfmsg(BVISO2,playpt->altid);
                    outothr();
               }
               if (playpt->crstimer > 0 && (playpt->crstimer-=10) <= 0) {
                    playpt->aura&=(SEEPYR+SEEOBJ+PICOBJ);
                    prfmsg(LOSCP);
                    outprf(playpt->channel);
                    prfmsg(LOSCO,playpt->altid);
                    outothr();
               }
               if (playpt->prttimer > 0 && (playpt->prttimer-=10) <= 0) {
                    playpt->aura&=~(FIRPRO+LIGPRO+ICEPRO+CURPRO+MAGPRO+STLPRO+SCRPRO);
                    prfmsg(LOSPP);
                    outprf(playpt->channel);
                    prfmsg(LOSPO,playpt->altid);
                    outothr();
               }
               if (playpt->pwrtimer > 0 && (playpt->pwrtimer-=10) <= 0) {
                    playpt->aura&=~(SEEIN1+SEEIN2);
                    prfmsg(LOSPWP);
                    outprf(playpt->channel);
                    prfmsg(LOSPWO,playpt->altid);
                    outothr();
               }
          }
     }
     rtkick(10,decspu);
}

#ifdef GCWINNT
VOID
#else
void
#endif
sspdly(seconds)
#ifdef GCWINNT
INT seconds;
#else
int seconds;
#endif
{
     playpt->spluse=seconds;
}

#ifdef GCWINNT
VOID
nsplcs(VOID)
#else
void
nsplcs(void)
#endif
{
    prfmsg(NOCAST,playpt->altid);
    outothr();
    prfmsg(NOPOWR);
    outprf(usrnum);
}


#ifndef GCWINNT

#endif
