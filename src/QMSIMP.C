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
 *     SIMPCMDS.C                                                          *
 *     Quest for Magic Player Simple Commands                              *
 *                                                                         *
 *     By - Tim Stryker and Scott Brinker      11/21/86                    *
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
 *     SIMPCMDS.C                                                          *
 *     Quest for Magic Player Simple Commands                              *
 *                                                                         *
 *     By - Tim Stryker and Scott Brinker      11/21/86                    *
 *                                                                         *
 ***************************************************************************/
#endif

#include "gcomm.h"
#include "majorbbs.h"
#include "qm.h"
#include "galqm.h"

#ifdef GCWINNT
VOID
approu(VOID)
#else
void
approu(void)
#endif
{
     prfmsg(QMSIM100,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM101);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
gigrou(VOID)
#else
void
gigrou(void)
#endif
{
     prfmsg(QMSIM102,playpt->altid);
     outothr();
     prfmsg(QMSIM103);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
jmprou(VOID)
#else
void
jmprou(void)
#endif
{
     prfmsg(QMSIM104,playpt->altid);
     outothr();
     prfmsg(QMSIM105);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
lghrou(VOID)
#else
void
lghrou(void)
#endif
{
     prfmsg(QMSIM106,playpt->altid);
     outothr();
     prfmsg(QMSIM107);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
shgrou(VOID)
#else
void
shgrou(void)
#endif
{
     prfmsg(QMSIM108,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM109);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
lierou(VOID)
#else
void
lierou(void)
#endif
{
     prfmsg(QMSIM110,playpt->altid);
     outothr();
     prfmsg(QMSIM111);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
wherou(VOID)
#else
void
wherou(void)
#endif
{
     prfmsg(QMSIM112,playpt->altid);
     outothr();
     prfmsg(QMSIM113);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
sitrou(VOID)
#else
void
sitrou(void)
#endif
{
     prfmsg(QMSIM114,playpt->altid);
     outothr();
     prfmsg(QMSIM115);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
grvrou(VOID)
#else
void
grvrou(void)
#endif
{
     prfmsg(QMSIM116,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM117);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
snrrou(VOID)
#else
void
snrrou(void)
#endif
{
     prfmsg(QMSIM118,playpt->altid);
     outothr();
     prfmsg(QMSIM119);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
cacrou(VOID)
#else
void
cacrou(void)
#endif
{
     prfmsg(QMSIM120,playpt->altid);
     outothr();
     prfmsg(QMSIM121);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
swerou(VOID)
#else
void
swerou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM122,playpt->altid,playpt->hisher);
          outothr();
          prfmsg(QMSIM123);
          outprf(usrnum);
     }
     else {
          qmsayrou();
     }
}

#ifdef GCWINNT
VOID
chorou(VOID)
#else
void
chorou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM124,playpt->altid);
          outothr();
          prfmsg(QMSIM125);
          outprf(usrnum);
     }
     else {
          qmsayrou();
     }
}

#ifdef GCWINNT
VOID
begrou(VOID)
#else
void
begrou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM126,playpt->altid);
          outothr();
          prfmsg(QMSIM127);
          outprf(usrnum);
     }
     else {
          qmsayrou();
     }
}

#ifdef GCWINNT
VOID
chrrou(VOID)
#else
void
chrrou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM128,playpt->altid);
          outothr();
          prfmsg(QMSIM129);
          outprf(usrnum);
     }
     else {
          qmsayrou();
     }
}

#ifdef GCWINNT
VOID
blurou(VOID)
#else
void
blurou(void)
#endif
{
     prfmsg(QMSIM130,playpt->altid);
     outothr();
     prfmsg(QMSIM131);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
gasrou(VOID)
#else
void
gasrou(void)
#endif
{
     prfmsg(QMSIM132,playpt->altid);
     outothr();
     prfmsg(QMSIM133);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
cowrou(VOID)
#else
void
cowrou(void)
#endif
{
     prfmsg(QMSIM134,playpt->altid);
     outothr();
     prfmsg(QMSIM135);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
bowrou(VOID)
#else
void
bowrou(void)
#endif
{
     prfmsg(QMSIM136,playpt->altid);
     outothr();
     prfmsg(QMSIM137);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
smkrou(VOID)
#else
void
smkrou(void)
#endif
{
     prfmsg(QMSIM138,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM139);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
chvrou(VOID)
#else
void
chvrou(void)
#endif
{
     prfmsg(QMSIM140,playpt->altid);
     outothr();
     prfmsg(QMSIM141);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
boorou(VOID)
#else
void
boorou(void)
#endif
{
     prfmsg(QMSIM142,playpt->altid);
     outothr();
     prfmsg(QMSIM143);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
hisrou(VOID)
#else
void
hisrou(void)
#endif
{
     prfmsg(QMSIM144,playpt->altid);
     outothr();
     prfmsg(QMSIM145);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
frnrou(VOID)
#else
void
frnrou(void)
#endif
{
     prfmsg(QMSIM146,playpt->altid);
     outothr();
     prfmsg(QMSIM147);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
snlrou(VOID)
#else
void
snlrou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM148,playpt->altid);
          outothr();
          prfmsg(QMSIM149);
          outprf(usrnum);
     }
     else {
          qmsayrou();
     }
}

#ifdef GCWINNT
VOID
potrou(VOID)
#else
void
potrou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM150,playpt->altid);
          outothr();
          prfmsg(QMSIM151);
          outprf(usrnum);
     }
     else {
          qmsayrou();
     }
}

#ifdef GCWINNT
VOID
grwrou(VOID)
#else
void
grwrou(void)
#endif
{
     prfmsg(QMSIM152,playpt->altid);
     outothr();
     prfmsg(QMSIM153);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
grurou(VOID)
#else
void
grurou(void)
#endif
{
     prfmsg(QMSIM154,playpt->altid);
     outothr();
     prfmsg(QMSIM155);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
smlrou(VOID)
#else
void
smlrou(void)
#endif
{
     prfmsg(QMSIM156,playpt->altid);
     outothr();
     prfmsg(QMSIM157);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
grnrou(VOID)
#else
void
grnrou(void)
#endif
{
     prfmsg(QMSIM158,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM159);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
danrou(VOID)
#else
void
danrou(void)
#endif
{
     prfmsg(QMSIM160,playpt->altid);
     outothr();
     prfmsg(QMSIM161);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
sihrou(VOID)
#else
void
sihrou(void)
#endif
{
     prfmsg(QMSIM162,playpt->altid);
     outothr();
     prfmsg(QMSIM163);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
sinrou(VOID)
#else
void
sinrou(void)
#endif
{
     prfmsg(QMSIM164,playpt->altid);
     outothr();
     prfmsg(QMSIM165);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
snzrou(VOID)
#else
void
snzrou(void)
#endif
{
     prfmsg(QMSIM166,playpt->altid);
     outothr();
     prfmsg(QMSIM167);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
whmrou(VOID)
#else
void
whmrou(void)
#endif
{
     prfmsg(QMSIM168,playpt->altid);
     outothr();
     prfmsg(QMSIM169);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
smorou(VOID)
#else
void
smorou(void)
#endif
{
     prfmsg(QMSIM170,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM171);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
spirou(VOID)
#else
void
spirou(void)
#endif
{
     prfmsg(QMSIM172,playpt->altid);
     outothr();
     prfmsg(QMSIM173);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
snkrou(VOID)
#else
void
snkrou(void)
#endif
{
     prfmsg(QMSIM174,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM175);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
gonrou(VOID)
#else
void
gonrou(void)
#endif
{
     prfmsg(QMSIM176,playpt->altid);
     outothr();
     prfmsg(QMSIM177);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
monrou(VOID)
#else
void
monrou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM178,playpt->altid);
          outothr();
          prfmsg(QMSIM179);
          outprf(usrnum);
     }
     else {
          qmsayrou();
     }
}

#ifdef GCWINNT
VOID
burrou(VOID)
#else
void
burrou(void)
#endif
{
     prfmsg(QMSIM180,playpt->altid);
     outothr();
     prfmsg(QMSIM181);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
farrou(VOID)
#else
void
farrou(void)
#endif
{
     prfmsg(QMSIM182,playpt->altid);
     outothr();
     prfmsg(QMSI1832);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
yawrou(VOID)
#else
void
yawrou(void)
#endif
{
     prfmsg(QMSIM184,playpt->altid);
     outothr();
     prfmsg(QMSIM185);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
redeye(VOID)
#else
void
redeye(void)
#endif
{
     prfmsg(QMSIM186,playpt->altid);
     outothr();
     prfmsg(QMSIM187);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
nodrou(VOID)
#else
void
nodrou(void)
#endif
{
     prfmsg(QMSIM188,playpt->altid);
     outothr();
     prfmsg(QMSIM189);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
fixrou(VOID)
#else
void
fixrou(void)
#endif
{
     prfmsg(QMSIM190,playpt->altid);
     outothr();
     prfmsg(QMSIM191);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
gamrou(VOID)
#else
void
gamrou(void)
#endif
{
     prfmsg(QMSIM192,playpt->altid);
     outothr();
     prfmsg(QMSIM193);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
trdrou(VOID)
#else
void
trdrou(void)
#endif
{
     prfmsg(QMSIM194,playpt->altid);
     outothr();
     prfmsg(QMSIM195);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
clnrou(VOID)
#else
void
clnrou(void)
#endif
{
     prfmsg(QMSIM196,playpt->altid);
     outothr();
     prfmsg(QMSIM197);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
prarou(VOID)
#else
void
prarou(void)
#endif
{
     prfmsg(QMSIM198,playpt->altid);
     outothr();
     prfmsg(QMSIM199);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
anyrou(VOID)
#else
void
anyrou(void)
#endif
{
     prfmsg(QMSIM200,playpt->altid);
     outothr();
     prfmsg(QMSIM201);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
sicrou(VOID)
#else
void
sicrou(void)
#endif
{
     prfmsg(QMSIM202,playpt->altid);
     outothr();
     prfmsg(QMSIM203);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
stmrou(VOID)
#else
void
stmrou(void)
#endif
{
     prfmsg(QMSIM204,playpt->altid);
     outothr();
     prfmsg(QMSIM205);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
cryrou(VOID)
#else
void
cryrou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM206,playpt->altid);
          outothr();
          prfmsg(QMSIM207);
          outprf(usrnum);
     }
     else {
          yelrou();
     }
}

#ifdef GCWINNT
VOID
courou(VOID)
#else
void
courou(void)
#endif
{
     prfmsg(QMSIM208,playpt->altid);
     outothr();
     prfmsg(QMSIM209);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
churou(VOID)
#else
void
churou(void)
#endif
{
     prfmsg(QMSIM210,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM211);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
wisrou(VOID)
#else
void
wisrou(void)
#endif
{
     prfmsg(QMSIM212,playpt->altid);
     outothr();
     prfmsg(QMSIM213);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
humrou(VOID)
#else
void
humrou(void)
#endif
{
     prfmsg(QMSIM214,playpt->altid);
     outothr();
     prfmsg(QMSIM215);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
blkrou(VOID)
#else
void
blkrou(void)
#endif
{
     prfmsg(QMSIM216,playpt->altid,playpt->hisher);
     outothr();
     prfmsg(QMSIM217);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
snfrou(VOID)
#else
void
snfrou(void)
#endif
{
     if (margc == 1) {
          prfmsg(QMSIM218,playpt->altid);
          outothr();
          prfmsg(QMSIM219);
          outprf(usrnum);
     }
     else {
          qmsayrou();
     }
}

#ifdef GCWINNT
VOID
snorou(VOID)
#else
void
snorou(void)
#endif
{
     prfmsg(QMSIM220,playpt->altid);
     outothr();
     prfmsg(QMSIM221);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
helrou(VOID)
#else
void
helrou(void)
#endif
{
     if (margc < 2) {
          prfmsg(HELP);
          outprf(usrnum);
     }
     else if (sameas(margv[1],"attack")) {
          prfmsg(ATTHLP);
          outprf(usrnum);
     }
     else if (sameas(margv[1],"commands")) {
          prfmsg(CMDHLP);
          outprf(usrnum);
     }
     else if (sameas(margv[1],"info")) {
          prfmsg(INFHLP);
          outprf(usrnum);
     }
     else if (sameas(margv[1],"player")) {
          prfmsg(PLYHLP);
          outprf(usrnum);
     }
     else if (sameas(margv[1],"spells")) {
          prfmsg(SPLHLP);
          outprf(usrnum);
     }
     else {
          prfmsg(HELP);
          outprf(usrnum);
     }
}

#ifdef GCWINNT
VOID
brfrou(VOID)
#else
void
brfrou(void)
#endif
{
     playpt->flags|=BRIEF;
     prfmsg(QMSIM222);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
lonrou(VOID)
#else
void
lonrou(void)
#endif
{
     playpt->flags&=~BRIEF;
     prfmsg(QMSIM223);
     outprf(usrnum);
}

#ifdef GCWINNT
VOID
hpts(VOID)
#else
void
hpts(void)
#endif
{
     prfmsg(QMSIM224,playpt->hits);
     prfmsg(QMSIM225,playpt->maxhit);
     outprf(usrnum);
     prfmsg(QMSIM226,playpt->altid,playpt->hisher);
     outothr();
}


#ifndef GCWINNT

#endif
