#include "mainwindow.h"
#include <QLineEdit>
#include <QTextEdit>
#include <cstring>
#include <iostream>
#include <QInputDialog>
#include <QRadioButton>
#include <QFileDialog>
#include <QMessageBox>

using namespace std;

//---------------------------------------------------------------------------
const  int AL    =  10;  /* LENGTH OF IDENTIFIERS */
const  int NORW  =  20;  /* # OF RESERVED WORDS */
const  int TXMAX = 100;  /* LENGTH OF IDENTIFIER TABLE */
const  int NMAX  =  14;  /* MAX DEPTH OF BLOCK NESTING */
const  int AMAX  =2047;  /* MAXIMUM ADDRESS */
const  int LEVMAX=   3;  /* MAX DEPTH OF BLOCK NESTING */
const  int CXMAX = 200;  /* SIZE OF CODE ARRAY */

const int SYMNUM = 50;   /* SIZE OF SYMBOL SET */

typedef enum {
    NUL, IDENT, NUMBER,
    PLUS, MINUS, TIMES, SLASH,
    ODDSYM, EQL, NEQ, LSS, LEQ, GTR, GEQ,
    LPAREN, RPAREN, COMMA, SEMICOLON, PERIOD,
    BECOMES, BECOMESMUL, BECOMESDIV,
    PLUSPLUS, MINUSMINUS,
    BEGINSYM, ENDSYM, IFSYM, THENSYM, ELSESYM,
    FORSYM, STEPSYM, UNTILSYM, DOSYM,
    WHILESYM, WRITESYM, READSYM, CALLSYM,
    CONSTSYM, VARSYM, PROCSYM, PROGSYM,
    FUNCSYM, RETURNSYM
} SYMBOL;

typedef  int *SYMSET; // SET OF SYMBOL;
typedef  char ALFA[11];

typedef struct {
    FCT F;     /*FUNCTION CODE*/
    int L;     /*0..LEVMAX  LEVEL*/
    int A;     /*0..AMAX    DISPLACEMENT ADDR*/
} INSTRUCTION;

char   CH;  /*LAST CHAR READ*/
SYMBOL SYM; /*LAST SYMBOL READ*/
ALFA   ID;  /*LAST IDENTIFIER READ*/
int    NUM; /*LAST NUMBER READ*/
int    CC;  /*CHARACTER COUNT*/
int    LL;  /*LINE LENGTH*/
int    CX;  /*CODE ALLOCATION INDEX*/
char   LINE[81];
INSTRUCTION  CODE[CXMAX];
ALFA    KWORD[NORW+1];
SYMBOL  WSYM[NORW+1];
SYMBOL  SSYM[128];
ALFA    MNEMONIC[9];
SYMSET  DECLBEGSYS, STATBEGSYS, FACBEGSYS;

struct {
    ALFA NAME;
    OBJECTS KIND;
    union {
        int VAL;   /*CONSTANT*/
        struct { int LEVEL,ADR,SIZE; } vp;  /*VARIABLE,PROCEDUR,FUNCTION*/
    };
} TABLE[TXMAX];

FILE *FIN,*FOUT;
int ERR;

void EXPRESSION(SYMSET FSYS, int LEV, int &TX);
void TERM(SYMSET FSYS, int LEV, int &TX);
//---------------------------------------------------------------------------
int SymIn(SYMBOL SYM, SYMSET S1) {
    return S1[SYM];
}
//---------------------------------------------------------------------------

SYMSET SymSetUnion(SYMSET S1, SYMSET S2) {
    SYMSET S=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (int i=0; i<SYMNUM; i++)
        if (S1[i] || S2[i]) S[i]=1;
        else S[i]=0;
    return S;
}
//---------------------------------------------------------------------------
SYMSET SymSetAdd(SYMBOL SY, SYMSET S) {
    SYMSET S1;
    S1=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (int i=0; i<SYMNUM; i++) S1[i]=S[i];
    S1[SY]=1;
    return S1;
}
//---------------------------------------------------------------------------
SYMSET SymSetNew(SYMBOL a) {
    SYMSET S; int i,k;
    S=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (i=0; i<SYMNUM; i++) S[i]=0;
    S[a]=1;
    return S;
}
//---------------------------------------------------------------------------
SYMSET SymSetNew(SYMBOL a, SYMBOL b) {
    SYMSET S; int i,k;
    S=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (i=0; i<SYMNUM; i++) S[i]=0;
    S[a]=1;  S[b]=1;
    return S;
}
//---------------------------------------------------------------------------
SYMSET SymSetNew(SYMBOL a, SYMBOL b, SYMBOL c) {
    SYMSET S; int i,k;
    S=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (i=0; i<SYMNUM; i++) S[i]=0;
    S[a]=1;  S[b]=1; S[c]=1;
    return S;
}
//---------------------------------------------------------------------------
SYMSET SymSetNew(SYMBOL a, SYMBOL b, SYMBOL c, SYMBOL d) {
    SYMSET S; int i,k;
    S=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (i=0; i<SYMNUM; i++) S[i]=0;
    S[a]=1;  S[b]=1; S[c]=1; S[d]=1;
    return S;
}
//---------------------------------------------------------------------------
SYMSET SymSetNew(SYMBOL a, SYMBOL b, SYMBOL c, SYMBOL d,SYMBOL e) {
    SYMSET S; int i,k;
    S=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (i=0; i<SYMNUM; i++) S[i]=0;
    S[a]=1;  S[b]=1; S[c]=1; S[d]=1; S[e]=1;
    return S;
}
//---------------------------------------------------------------------------
SYMSET SymSetNew(SYMBOL a, SYMBOL b, SYMBOL c, SYMBOL d,SYMBOL e, SYMBOL f) {
    SYMSET S; int i,k;
    S=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (i=0; i<SYMNUM; i++) S[i]=0;
    S[a]=1;  S[b]=1; S[c]=1; S[d]=1; S[e]=1; S[f]=1;
    return S;
}
//---------------------------------------------------------------------------
SYMSET SymSetNULL() {
    SYMSET S; int i,n,k;
    S=(SYMSET)malloc(sizeof(int)*SYMNUM);
    for (i=0; i<SYMNUM; i++) S[i]=0;
    return S;
}
//---------------------------------------------------------------------------
void MainWindow::Error(int n) {
    QString qs = QString("***");
    for(int i=0;i<CC-1;i++){
        qs.append(" ");
    }
    qs.append("^");
    string s = qs.toStdString();
    printls(s.c_str(),n);   fprintf(FOUT,"%s%d\n", s.c_str(), n);
    ERR++;
} /*Error*/
//---------------------------------------------------------------------------
void MainWindow::GetCh() {
    if (CC==LL) {
        if (feof(FIN)) {
            printfs("PROGRAM INCOMPLETE");
            fprintf(FOUT,"PROGRAM INCOMPLETE\n");
            fclose(FOUT);
            exit(0);
        }
        LL=0; CC=0;
        CH=' ';
        while (!feof(FIN) && CH!=10)
        { CH=fgetc(FIN);  LINE[LL++]=CH; }
        LINE[LL-1]=' ';  LINE[LL]=0;
        string s=to_string(CX);
        while(s.length()<3) s=" "+s;
        s=s+" "+LINE;
        printfs(s.c_str());
        fprintf(FOUT,"%s\n",s.c_str());
    }
    CH=LINE[CC++];
} /*GetCh()*/
//---------------------------------------------------------------------------
void MainWindow::GetSym() {
    int i,J,K;   ALFA  A;
    while (CH<=' ') GetCh();
    // 识别 ++ 和 --
    if (CH=='+') {
        GetCh();
        if (CH=='+') {
            SYM = PLUSPLUS;
            GetCh();
            return;
        } else {
            SYM = PLUS;
            return;
        }
    }
    if (CH=='-') {
        GetCh();
        if (CH=='-') {
            SYM = MINUSMINUS;
            GetCh();
            return;
        } else {
            SYM = MINUS;
            return;
        }
    }
    if (CH>='A' && CH<='Z') { /*ID OR RESERVED WORD*/
        K=0;
        do {
            if (K<AL) A[K++]=CH;
            GetCh();
        }while((CH>='A' && CH<='Z')||(CH>='0' && CH<='9'));
        A[K]='\0';
        strcpy(ID,A); i=1; J=NORW;
        do {
            K=(i+J) / 2;
            if (strcmp(ID,KWORD[K])<=0) J=K-1;
            if (strcmp(ID,KWORD[K])>=0) i=K+1;
        }while(i<=J);
        if (i-1 > J) SYM=WSYM[K];
        else SYM=IDENT;
    }
    else
        if (CH>='0' && CH<='9') { /*NUMBER*/
            K=0; NUM=0; SYM=NUMBER;
            do {
                NUM=10*NUM+(CH-'0');
                K++; GetCh();
            }while(CH>='0' && CH<='9');
            if (K>NMAX) Error(30);
        }
        else if (CH==':') {
            GetCh();
            if (CH=='=') { SYM=BECOMES; GetCh(); }
            else SYM=NUL;
        }
        else if (CH=='*') {
            GetCh();
            if (CH=='=') { SYM=BECOMESMUL; GetCh(); }
            else SYM=TIMES;
        }
        else if (CH=='/') {
            GetCh();
            if (CH=='=') { SYM=BECOMESDIV; GetCh(); }
            else SYM=SLASH;
        }
        else if (CH=='<') {
            GetCh();
            if (CH=='=') { SYM=LEQ; GetCh(); }
            else SYM=LSS;
        }
        else if (CH=='>') {
            GetCh();
            if (CH=='=') { SYM=GEQ; GetCh(); }
            else SYM=GTR;
        }
        else {
            if (CH < 128) SYM=SSYM[CH];
            else SYM=NUL;
            GetCh();
        }
} /*GetSym()*/
//---------------------------------------------------------------------------
void MainWindow::GEN(FCT X, int Y, int Z) {
    if (CX>CXMAX) {
        printfs("PROGRAM TOO LONG");
        fprintf(FOUT,"PROGRAM TOO LONG\n");
        fclose(FOUT);
        exit(0);
    }
    CODE[CX].F=X; CODE[CX].L=Y; CODE[CX].A=Z;
    CX++;
} /*GEN*/
//---------------------------------------------------------------------------
void MainWindow::TEST(SYMSET S1, SYMSET S2, int N) {
    if (!SymIn(SYM,S1)) {
        Error(N);
        SYMSET unionSet = SymSetUnion(S1, S2);
        while (!SymIn(SYM, unionSet)) GetSym();
        free(unionSet);
    }
} /*TEST*/
//---------------------------------------------------------------------------
void MainWindow::ENTER(OBJECTS K, int LEV, int &TX, int &DX) {
    TX++;
    strcpy(TABLE[TX].NAME,ID); TABLE[TX].KIND=K;
    switch (K) {
    case CONSTANT:
        if (NUM>AMAX) { Error(31); NUM=0; }
        TABLE[TX].VAL=NUM;
        break;
    case VARIABLE:
        TABLE[TX].vp.LEVEL=LEV; TABLE[TX].vp.ADR=DX; DX++;
        break;
    case PROCEDUR:
        TABLE[TX].vp.LEVEL=LEV;
        break;
    case FUNCTION:
        TABLE[TX].vp.LEVEL=LEV;
        TABLE[TX].vp.ADR = CX;
        break;
    }
} /*ENTER*/
//---------------------------------------------------------------------------
int MainWindow::POSITION(ALFA ID, int TX) {
    int i=TX;
    strcpy(TABLE[0].NAME,ID);
    while (strcmp(TABLE[i].NAME,ID)!=0) i--;
    return i;
} /*POSITION*/
//---------------------------------------------------------------------------
void MainWindow::ConstDeclaration(int LEV,int &TX,int &DX) {
    if (SYM==IDENT) {
        GetSym();
        if (SYM==EQL||SYM==BECOMES) {
            if (SYM==BECOMES) Error(1);
            GetSym();
            if (SYM==NUMBER) { ENTER(CONSTANT,LEV,TX,DX); GetSym(); }
            else Error(2);
        }
        else Error(3);
    }
    else Error(4);
} /*ConstDeclaration()*/
//---------------------------------------------------------------------------
void MainWindow::VarDeclaration(int LEV,int &TX,int &DX) {
    if (SYM==IDENT) { ENTER(VARIABLE,LEV,TX,DX); GetSym(); }
    else Error(4);
} /*VarDeclaration()*/
//---------------------------------------------------------------------------
void MainWindow::ListCode(int CX0) {
    if(visibleRadioButton->isChecked())
        for (int i=CX0; i<CX; i++) {
            string s=to_string(i);
            while(s.length()<3)s=" "+s;
            s=s+" "+MNEMONIC[CODE[i].F]+" "+to_string(CODE[i].L)+" "+to_string(CODE[i].A);
            printfs(s.c_str());
            fprintf(FOUT,"%s\n",s.c_str());
        }
} /*ListCode()*/
//---------------------------------------------------------------------------
void MainWindow::FACTOR(SYMSET FSYS, int LEV, int &TX) {
    int i;
    TEST(FACBEGSYS,FSYS,24);
    while (SymIn(SYM,FACBEGSYS)) {
        if (SYM==IDENT) {
            i=POSITION(ID,TX);
            if (i==0) Error(11);
            else
                switch (TABLE[i].KIND) {
                case CONSTANT:
                    GEN(LIT,0,TABLE[i].VAL);
                    break;
                case VARIABLE:
                    GEN(LOD,LEV-TABLE[i].vp.LEVEL,TABLE[i].vp.ADR);
                    break;
                case PROCEDUR:
                    Error(21);
                    break;
                case FUNCTION:
                    GEN(CAL, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
                    break;
                }
            GetSym();
            // 处理后置 ++ 和 --
            if (SYM == PLUSPLUS) {
                GEN(LOD, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
                GEN(LIT, 0, 1);
                GEN(OPR, 0, 2);
                GEN(STO, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
                GetSym();
            } else if (SYM == MINUSMINUS) {
                GEN(LOD, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
                GEN(LIT, 0, 1);
                GEN(OPR, 0, 3);
                GEN(STO, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
                GetSym();
            }
        }
        else if (SYM==NUMBER) {
            if (NUM>AMAX) { Error(31); NUM=0; }
            GEN(LIT,0,NUM); GetSym();
        }
        else if (SYM==LPAREN) {
            GetSym(); EXPRESSION(SymSetAdd(RPAREN,FSYS),LEV,TX);
            if (SYM==RPAREN) GetSym();
            else Error(22);
        }
        TEST(FSYS,FACBEGSYS,23);
    }
}/*FACTOR*/
//---------------------------------------------------------------------------
void MainWindow::TERM(SYMSET FSYS, int LEV, int &TX) {
    SYMBOL MULOP;
    FACTOR(SymSetUnion(FSYS,SymSetNew(TIMES,SLASH)), LEV,TX);
    while (SYM==TIMES || SYM==SLASH) {
        MULOP=SYM;  GetSym();
        FACTOR(SymSetUnion(FSYS,SymSetNew(TIMES,SLASH)),LEV,TX);
        if (MULOP==TIMES) GEN(OPR,0,4);
        else GEN(OPR,0,5);
    }
} /*TERM*/
//---------------------------------------------------------------------------
void MainWindow::EXPRESSION(SYMSET FSYS, int LEV, int &TX) {
    SYMBOL ADDOP;
    if (SYM==PLUS || SYM==MINUS) {
        ADDOP=SYM; GetSym();
        TERM(SymSetUnion(FSYS,SymSetNew(PLUS,MINUS)),LEV,TX);
        if (ADDOP==MINUS) GEN(OPR,0,1);
    }
    else TERM(SymSetUnion(FSYS,SymSetNew(PLUS,MINUS)),LEV,TX);
    while (SYM==PLUS || SYM==MINUS) {
        ADDOP=SYM; GetSym();
        TERM(SymSetUnion(FSYS,SymSetNew(PLUS,MINUS)),LEV,TX);
        if (ADDOP==PLUS) GEN(OPR,0,2);
        else GEN(OPR,0,3);
    }
} /*EXPRESSION*/
//---------------------------------------------------------------------------
void MainWindow::CONDITION(SYMSET FSYS,int LEV,int &TX) {
    SYMBOL RELOP;
    if (SYM==ODDSYM) { GetSym(); EXPRESSION(FSYS,LEV,TX); GEN(OPR,0,6); }
    else {
        EXPRESSION(SymSetUnion(SymSetNew(EQL,NEQ,LSS,LEQ,GTR,GEQ),FSYS),LEV,TX);
        if (!SymIn(SYM,SymSetNew(EQL,NEQ,LSS,LEQ,GTR,GEQ))) Error(20);
        else {
            RELOP=SYM; GetSym(); EXPRESSION(FSYS,LEV,TX);
            switch (RELOP) {
            case EQL: GEN(OPR,0,8);  break;
            case NEQ: GEN(OPR,0,9);  break;
            case LSS: GEN(OPR,0,10); break;
            case GEQ: GEN(OPR,0,11); break;
            case GTR: GEN(OPR,0,12); break;
            case LEQ: GEN(OPR,0,13); break;
            default: break;
            }
        }
    }
} /*CONDITION*/
//---------------------------------------------------------------------------
void MainWindow::STATEMENT(SYMSET FSYS,int LEV,int &TX) {
    int i, CX1, CX2, CX3;
    int varIdx, varLevel, varAddr;

    switch (SYM) {
    case IDENT:
        i=POSITION(ID,TX);
        if (i==0) Error(11);
        else if (TABLE[i].KIND!=VARIABLE) { Error(12); i=0; }
        GetSym();
        if (SYM==BECOMES) {
            GetSym();
            EXPRESSION(FSYS,LEV,TX);
            if (i!=0) GEN(STO, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
        }
        else if (SYM==BECOMESMUL) {
            GetSym();
            GEN(LOD, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
            EXPRESSION(FSYS,LEV,TX);
            GEN(OPR,0,4);
            if (i!=0) GEN(STO, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
        }
        else if (SYM==BECOMESDIV) {
            GetSym();
            GEN(LOD, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
            EXPRESSION(FSYS,LEV,TX);
            GEN(OPR,0,5);
            if (i!=0) GEN(STO, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
        }
        else Error(13);
        break;

    case READSYM:
        GetSym();
        if (SYM!=LPAREN) Error(34);
        else
            do {
                GetSym();
                if (SYM==IDENT) i=POSITION(ID,TX);
                else i=0;
                if (i==0) Error(35);
                else {
                    GEN(OPR,0,16);
                    GEN(STO, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
                }
                GetSym();
            }while(SYM==COMMA);
        if (SYM!=RPAREN) {
            Error(33);
            while (!SymIn(SYM,FSYS)) GetSym();
        }
        else GetSym();
        break;

    case WRITESYM:
        GetSym();
        if (SYM==LPAREN) {
            do {
                GetSym();
                EXPRESSION(SymSetUnion(SymSetNew(RPAREN,COMMA),FSYS),LEV,TX);
                GEN(OPR,0,14);
            }while(SYM==COMMA);
            if (SYM!=RPAREN) Error(33);
            else GetSym();
        }
        break;

    case CALLSYM:
        GetSym();
        if (SYM!=IDENT) Error(14);
        else {
            i=POSITION(ID,TX);
            if (i==0) Error(11);
            else if (TABLE[i].KIND!=PROCEDUR && TABLE[i].KIND!=FUNCTION) Error(15);
            else GEN(CAL, LEV - TABLE[i].vp.LEVEL, TABLE[i].vp.ADR);
            GetSym();
        }
        break;

    case RETURNSYM:
        GetSym();
        EXPRESSION(FSYS, LEV, TX);
        GEN(OPR, 0, 17);
        GEN(OPR, 0, 0);
        break;

    case IFSYM:
    {
        GetSym();
        CONDITION(SymSetNew(THENSYM, DOSYM), LEV, TX);
        if (SYM == THENSYM) GetSym();
        else Error(16);
        CX1 = CX;
        GEN(JPC, 0, 0);
        STATEMENT(SymSetUnion(FSYS, SymSetNew(ELSESYM, SEMICOLON, ENDSYM, PERIOD)), LEV, TX);
        CX2 = CX;
        GEN(JMP, 0, 0);
        CODE[CX1].A = CX;
        if (SYM == ELSESYM) {
            GetSym();
            STATEMENT(FSYS, LEV, TX);
        }
        CODE[CX2].A = CX;
    }
    break;

    case FORSYM:
    {
        GetSym();
        if (SYM != IDENT) Error(14);
        varIdx = POSITION(ID, TX);
        if (varIdx == 0) Error(11);
        else if (TABLE[varIdx].KIND != VARIABLE) Error(12);
        varLevel = TABLE[varIdx].vp.LEVEL;
        varAddr = TABLE[varIdx].vp.ADR;
        GetSym();
        if (SYM != BECOMES) Error(13);
        GetSym();
        EXPRESSION(SymSetNew(STEPSYM, SEMICOLON, ENDSYM, PERIOD), LEV, TX);
        GEN(STO, LEV - varLevel, varAddr);
        CX1 = CX;
        GEN(LOD, LEV - varLevel, varAddr);
        if (SYM != STEPSYM) Error(38);
        GetSym();
        EXPRESSION(SymSetNew(UNTILSYM, SEMICOLON, ENDSYM, PERIOD), LEV, TX);
        GEN(OPR, 0, 2);
        GEN(OPR, 0, 15);
        GEN(STO, LEV - varLevel, varAddr);
        if (SYM != UNTILSYM) Error(39);
        GetSym();
        GEN(LOD, LEV - varLevel, varAddr);
        EXPRESSION(SymSetNew(DOSYM, SEMICOLON, ENDSYM, PERIOD), LEV, TX);
        GEN(OPR, 0, 13);
        CX2 = CX;
        GEN(JPC, 0, 0);
        if (SYM != DOSYM) Error(18);
        GetSym();
        STATEMENT(FSYS, LEV, TX);
        GEN(JMP, 0, CX1);
        CODE[CX2].A = CX;
    }
    break;

    case WHILESYM:
        CX1=CX; GetSym();
        CONDITION(SymSetAdd(DOSYM,FSYS),LEV,TX);
        CX2=CX; GEN(JPC,0,0);
        if (SYM==DOSYM) GetSym();
        else Error(18);
        STATEMENT(FSYS,LEV,TX);
        GEN(JMP,0,CX1);
        CODE[CX2].A=CX;
        break;

    case BEGINSYM:
        GetSym();
        STATEMENT(SymSetUnion(SymSetNew(SEMICOLON,ENDSYM),FSYS),LEV,TX);
        while (SymIn(SYM, SymSetUnion(SymSetNew(SEMICOLON, ELSESYM), STATBEGSYS))) {
            if (SYM==SEMICOLON) GetSym();
            else if (!SymIn(SYM, STATBEGSYS)) Error(10);
            STATEMENT(SymSetUnion(SymSetNew(SEMICOLON, ENDSYM, ELSESYM), FSYS), LEV, TX);
        }
        if (SYM==ENDSYM) GetSym();
        else Error(17);
        break;

    default:
        break;
    }

    TEST(FSYS, SymSetNew(ELSESYM, SEMICOLON, ENDSYM, PERIOD), 19);
}
//---------------------------------------------------------------------------
void MainWindow::Block(int LEV, int TX, SYMSET FSYS) {
    int DX = 3;
    int TX0 = TX;
    int CX0 = CX;
    TABLE[TX].vp.ADR = CX;
    GEN(JMP, 0, 0);

    if (LEV > LEVMAX) Error(32);

    // 处理常量、变量、过程、函数声明
    while (SymIn(SYM, DECLBEGSYS)) {
        if (SYM == CONSTSYM) {
            GetSym();
            do {
                if (SYM != IDENT) Error(1);
                TX++;
                strcpy(TABLE[TX].NAME, ID);
                TABLE[TX].KIND = CONSTANT;
                GetSym();
                if (SYM != BECOMES && SYM != EQL) Error(2);
                GetSym();
                if (SYM != NUMBER) Error(3);
                TABLE[TX].VAL = NUM;
                GetSym();
            } while (SYM == COMMA);
            if (SYM != SEMICOLON) Error(4);
            GetSym();
        }
        else if (SYM == VARSYM) {
            GetSym();
            // 第一个变量
            if (SYM != IDENT) Error(5);
            TX++;
            strcpy(TABLE[TX].NAME, ID);
            TABLE[TX].KIND = VARIABLE;
            TABLE[TX].vp.LEVEL = LEV;
            TABLE[TX].vp.ADR = DX++;
            GetSym();
            // 后续变量
            while (SYM == COMMA) {
                GetSym();
                if (SYM != IDENT) Error(5);
                TX++;
                strcpy(TABLE[TX].NAME, ID);
                TABLE[TX].KIND = VARIABLE;
                TABLE[TX].vp.LEVEL = LEV;
                TABLE[TX].vp.ADR = DX++;
                GetSym();
            }
            if (SYM != SEMICOLON) Error(6);
            GetSym();
        }
        else if (SYM == PROCSYM) {
            GetSym();
            if (SYM != IDENT) Error(7);
            TX++;
            strcpy(TABLE[TX].NAME, ID);
            TABLE[TX].KIND = PROCEDUR;
            TABLE[TX].vp.LEVEL = LEV;
            TABLE[TX].vp.ADR = CX;
            GetSym();
            if (SYM != SEMICOLON) Error(8);
            GetSym();
            Block(LEV + 1, TX, SymSetNew(SEMICOLON, ENDSYM));
            if (SYM != SEMICOLON) Error(9);
            GetSym();
        }
        else if (SYM == FUNCSYM) {
            GetSym();
            if (SYM != IDENT) Error(7);
            TX++;
            strcpy(TABLE[TX].NAME, ID);
            TABLE[TX].KIND = FUNCTION;
            TABLE[TX].vp.LEVEL = LEV;
            TABLE[TX].vp.ADR = CX;
            GetSym();
            if (SYM != SEMICOLON) Error(8);
            GetSym();
            Block(LEV + 1, TX, SymSetNew(SEMICOLON, ENDSYM));
            if (SYM != SEMICOLON) Error(9);
            GetSym();
        }
    }

    // 填写代码地址
    CODE[TABLE[TX0].vp.ADR].A = CX;
    TABLE[TX0].vp.ADR = CX;
    TABLE[TX0].vp.SIZE = DX;
    GEN(INI, 0, DX);

    // 处理语句部分
    STATEMENT(SymSetUnion(FSYS, SymSetNew(SEMICOLON, ENDSYM, ELSESYM, PERIOD)), LEV, TX);

    GEN(OPR, 0, 0);
    TEST(FSYS, SymSetNULL(), 8);
    ListCode(CX0);
} /*Block*/
//---------------------------------------------------------------------------
int MainWindow::BASE(int L,int B,int S[]) {
    int B1=B;
    while (L>0) { B1=S[B1]; L--; }
    return B1;
} /*BASE*/
//---------------------------------------------------------------------------
void MainWindow::Interpret() {
    const int STACKSIZE = 500;
    int P,B,T;
    INSTRUCTION I;
    int S[STACKSIZE];
    printfs("~~~ RUN PL0 ~~~");
    fprintf(FOUT,"~~~ RUN PL0 ~~~\n");
    T=0; B=1; P=0;
    S[1]=0; S[2]=0; S[3]=0;
    do {
        I=CODE[P]; P++;
        switch (I.F) {
        case LIT: T++; S[T]=I.A; break;
        case OPR:
            switch (I.A) {
            case 0: {
                // 函数/过程返回，保留返回值
                int retVal = S[T];
                T = B - 1;
                P = S[T + 3];
                B = S[T + 2];
                T++;
                S[T] = retVal;
                break;
            }
            case 1: S[T] = -S[T]; break;
            case 2: T--; S[T] = S[T] + S[T + 1]; break;
            case 3: T--; S[T] = S[T] - S[T + 1]; break;
            case 4: T--; S[T] = S[T] * S[T + 1]; break;
            case 5: T--; S[T] = S[T] / S[T + 1]; break;
            case 6: S[T] = (S[T] % 2 != 0); break;
            case 8: T--; S[T] = (S[T] == S[T + 1]); break;
            case 9: T--; S[T] = (S[T] != S[T + 1]); break;
            case 10: T--; S[T] = (S[T] < S[T + 1]); break;
            case 11: T--; S[T] = (S[T] >= S[T + 1]); break;
            case 12: T--; S[T] = (S[T] > S[T + 1]); break;
            case 13: T--; S[T] = (S[T] <= S[T + 1]); break;
            case 14: printls("", S[T]); fprintf(FOUT, "%d\n", S[T]); T--; break;
            case 15: S[T + 1] = S[T]; T++; break;
            case 16: T++; S[T] = 0; printls("? ", S[T]); fprintf(FOUT, "? %d\n", S[T]); break;
            case 17: break;  // 返回值已经在栈顶
            }
            break;
        case LOD: T++; S[T]=S[BASE(I.L,B,S)+I.A]; break;
        case STO: S[BASE(I.L,B,S)+I.A]=S[T]; T--; break;
        case CAL:
            S[T+1]=BASE(I.L,B,S); S[T+2]=B; S[T+3]=P;
            B=T+1; P=I.A; break;
        case INI: T=T+I.A; break;
        case JMP: P=I.A; break;
        case JPC: if (S[T]==0) P=I.A; T--; break;
        }
    } while(P!=0);
    printfs("~~~ END PL0 ~~~");
    fprintf(FOUT,"~~~ END PL0 ~~~\n");
} /*Interpret*/
//---------------------------------------------------------------------------

QString MainWindow::selectTestCase() {
    QStringList testCases;
    testCases << "E01" << "E02" << "E03" << "E04" << "E05";
    bool ok;
    QString selectedCase = QInputDialog::getItem(
        this,
        tr("选择测试用例"),
        tr("请选择要运行的PL0测试用例："),
        testCases,
        0,
        false,
        &ok
        );
    if (ok && !selectedCase.isEmpty()) {
        sourceLineEdit->setText(selectedCase);
        return selectedCase;
    } else {
        return "E01";
    }
}

void MainWindow::runClicked(){
    for (int i=0; i<128; i++) SSYM[i]=NUL;

    strcpy(KWORD[ 1],"BEGIN");    strcpy(KWORD[ 2],"CALL");
    strcpy(KWORD[ 3],"CONST");    strcpy(KWORD[ 4],"DO");
    strcpy(KWORD[ 5],"ELSE");     strcpy(KWORD[ 6],"END");
    strcpy(KWORD[ 7],"FOR");      strcpy(KWORD[ 8],"FUNCTION");
    strcpy(KWORD[ 9],"IF");       strcpy(KWORD[10],"ODD");
    strcpy(KWORD[11],"PROCEDURE"); strcpy(KWORD[12],"PROGRAM");
    strcpy(KWORD[13],"READ");     strcpy(KWORD[14],"RETURN");
    strcpy(KWORD[15],"STEP");     strcpy(KWORD[16],"THEN");
    strcpy(KWORD[17],"UNTIL");    strcpy(KWORD[18],"VAR");
    strcpy(KWORD[19],"WHILE");    strcpy(KWORD[20],"WRITE");

    WSYM[ 1]=BEGINSYM;   WSYM[ 2]=CALLSYM;
    WSYM[ 3]=CONSTSYM;   WSYM[ 4]=DOSYM;
    WSYM[ 5]=ELSESYM;    WSYM[ 6]=ENDSYM;
    WSYM[ 7]=FORSYM;     WSYM[ 8]=FUNCSYM;
    WSYM[ 9]=IFSYM;      WSYM[10]=ODDSYM;
    WSYM[11]=PROCSYM;    WSYM[12]=PROGSYM;
    WSYM[13]=READSYM;    WSYM[14]=RETURNSYM;
    WSYM[15]=STEPSYM;    WSYM[16]=THENSYM;
    WSYM[17]=UNTILSYM;   WSYM[18]=VARSYM;
    WSYM[19]=WHILESYM;   WSYM[20]=WRITESYM;

    SSYM['+']=PLUS;      SSYM['-']=MINUS;
    SSYM['*']=TIMES;     SSYM['/']=SLASH;
    SSYM['(']=LPAREN;    SSYM[')']=RPAREN;
    SSYM['=']=EQL;       SSYM[',']=COMMA;
    SSYM['.']=PERIOD;    SSYM['#']=NEQ;
    SSYM[';']=SEMICOLON;

    strcpy(MNEMONIC[LIT],"LIT");   strcpy(MNEMONIC[OPR],"OPR");
    strcpy(MNEMONIC[LOD],"LOD");   strcpy(MNEMONIC[STO],"STO");
    strcpy(MNEMONIC[CAL],"CAL");   strcpy(MNEMONIC[INI],"INI");
    strcpy(MNEMONIC[JMP],"JMP");   strcpy(MNEMONIC[JPC],"JPC");

    DECLBEGSYS=(int*)malloc(sizeof(int)*SYMNUM);
    STATBEGSYS=(int*)malloc(sizeof(int)*SYMNUM);
    FACBEGSYS=(int*)malloc(sizeof(int)*SYMNUM);
    for(int j=0; j<SYMNUM; j++) {
        DECLBEGSYS[j]=0;  STATBEGSYS[j]=0;  FACBEGSYS[j]=0;
    }
    DECLBEGSYS[CONSTSYM]=1;
    DECLBEGSYS[VARSYM]=1;
    DECLBEGSYS[PROCSYM]=1;
    DECLBEGSYS[FUNCSYM]=1;
    STATBEGSYS[BEGINSYM]=1;
    STATBEGSYS[CALLSYM]=1;
    STATBEGSYS[IFSYM]=1;
    STATBEGSYS[WHILESYM]=1;
    STATBEGSYS[WRITESYM]=1;
    STATBEGSYS[READSYM]=1;
    STATBEGSYS[FORSYM]=1;
    STATBEGSYS[RETURNSYM]=1;
    FACBEGSYS[IDENT]=1;
    FACBEGSYS[NUMBER]=1;
    FACBEGSYS[LPAREN]=1;

    QString filename = sourceLineEdit->text();
    if (filename.isEmpty()) filename = "E01";
    QString basePath = "c:/AI/test_pl0/";
    QString pl0FileName = basePath + filename + ".PL0";
    QString codFileName = basePath + filename + ".COD";

    FIN = fopen(pl0FileName.toStdString().c_str(), "r");
    if (!FIN) {
        printfs("无法打开文件！");
        return;
    }

    FOUT = fopen(codFileName.toStdString().c_str(), "w");
    if (!FOUT) {
        printfs("无法创建输出文件！");
        fclose(FIN);
        return;
    }

    printfs("=== COMPILE PL0 ===");
    fprintf(FOUT,"=== COMPILE PL0 ===\n");
    ERR=0;
    CC=0; CX=0; LL=0; CH=' '; GetSym();
    if (SYM!=PROGSYM) Error(0);
    else {
        GetSym();
        if (SYM!=IDENT) Error(0);
        else {
            GetSym();
            if (SYM!=SEMICOLON) Error(5);
            else GetSym();
        }
    }
    Block(0,0,SymSetAdd(PERIOD,SymSetUnion(DECLBEGSYS,STATBEGSYS)));
    if (SYM!=PERIOD) Error(9);
    if (ERR==0) Interpret();
    else {
        printfs("ERROR IN PL/0 PROGRAM");
        fprintf(FOUT,"ERROR IN PL/0 PROGRAM");
    }
    fprintf(FOUT,"\n");

    fclose(FIN);
    fclose(FOUT);
    free(DECLBEGSYS);
    free(STATBEGSYS);
    free(FACBEGSYS);
}
