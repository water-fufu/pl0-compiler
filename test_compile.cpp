// 独立测试：验证课内实验 PL/0 编译器词法分析
#include <cstdio>
#include <cstring>
using namespace std;

const int AL=10, NORW=19;
const int SYMNUM=45;

typedef enum {
    NUL, IDENT, NUMBER, PLUS, MINUS, TIMES,
    SLASH, ODDSYM, EQL, NEQ, LSS, LEQ, GTR, GEQ,
    LPAREN, RPAREN, COMMA, SEMICOLON, PERIOD,
    BECOMES, BECOMESMUL, BECOMESDIV,
    PLUSPLUS, MINUSMINUS,
    ANDSYM, ORSYM, NOTSYM,
    BEGINSYM, ENDSYM, IFSYM, THENSYM,
    ELSESYM,
    FORSYM, STEPSYM, UNTILSYM,
    WHILESYM, WRITESYM, READSYM, DOSYM, CALLSYM,
    CONSTSYM, VARSYM, PROCSYM, PROGSYM,
    RETURNSYM
} SYMBOL;

const char* symNames[] = {
    "NUL","IDENT","NUMBER","PLUS","MINUS","TIMES",
    "SLASH","ODDSYM","EQL","NEQ","LSS","LEQ","GTR","GEQ",
    "LPAREN","RPAREN","COMMA","SEMICOLON","PERIOD",
    "BECOMES","BECOMESMUL","BECOMESDIV",
    "PLUSPLUS","MINUSMINUS",
    "ANDSYM","ORSYM","NOTSYM",
    "BEGINSYM","ENDSYM","IFSYM","THENSYM",
    "ELSESYM","FORSYM","STEPSYM","UNTILSYM",
    "WHILESYM","WRITESYM","READSYM","DOSYM","CALLSYM",
    "CONSTSYM","VARSYM","PROCSYM","PROGSYM","RETURNSYM"
};

char CH; SYMBOL SYM; char ID[11]; int NUM, CC, LL; char LINE[81];
typedef char ALFA[11];
ALFA KWORD[NORW+1]; SYMBOL WSYM[NORW+1]; SYMBOL SSYM[128];

void GetCh(const char*& input) {
    if (CC==LL) {
        if (*input=='\0' || *input=='\n') { CH=0; return; }
        LL=0; CC=0; CH=' ';
        while (*input && *input!='\n') { CH=*input++; LINE[LL++]=CH; }
        LINE[LL-1]=' '; LINE[LL]=0;
    }
    CH=LINE[CC++];
}

void GetSym(const char*& input) {
    int i,J,K; ALFA A;
    while (CH<=' ' && CH!=0) GetCh(input);
    if (CH==0) { SYM=NUL; return; }
    if (CH=='+') { GetCh(input); if (CH=='+') { SYM=PLUSPLUS; GetCh(input); return; } SYM=PLUS; return; }
    if (CH=='-') { GetCh(input); if (CH=='-') { SYM=MINUSMINUS; GetCh(input); return; } SYM=MINUS; return; }
    if (CH=='*') { GetCh(input); if (CH=='=') { SYM=BECOMESMUL; GetCh(input); return; } SYM=TIMES; return; }
    if (CH=='/') { GetCh(input); if (CH=='=') { SYM=BECOMESDIV; GetCh(input); return; } SYM=SLASH; return; }
    if (CH=='&') { SYM=ANDSYM; GetCh(input); return; }
    if (CH=='|') { SYM=ORSYM;  GetCh(input); return; }
    if (CH=='!') { SYM=NOTSYM; GetCh(input); return; }
    if (CH>='A' && CH<='Z') {
        K=0;
        do { if (K<AL) A[K++]=CH; GetCh(input); }
        while ((CH>='A' && CH<='Z')||(CH>='0' && CH<='9'));
        A[K]='\0'; strcpy(ID,A); i=1; J=NORW;
        do { K=(i+J)/2; if (strcmp(ID,KWORD[K])<=0) J=K-1; if (strcmp(ID,KWORD[K])>=0) i=K+1; }
        while (i<=J);
        if (i-1>J) SYM=WSYM[K]; else SYM=IDENT;
    }
    else if (CH>='0' && CH<='9') {
        K=0; NUM=0; SYM=NUMBER;
        do { NUM=10*NUM+(CH-'0'); K++; GetCh(input); } while (CH>='0' && CH<='9');
    }
    else if (CH==':') { GetCh(input); if (CH=='=') { SYM=BECOMES; GetCh(input); } else SYM=NUL; }
    else if (CH=='<') { GetCh(input); if (CH=='>') { SYM=NEQ; GetCh(input); } else if (CH=='=') { SYM=LEQ; GetCh(input); } else SYM=LSS; }
    else if (CH=='>') { GetCh(input); if (CH=='=') { SYM=GEQ; GetCh(input); } else SYM=GTR; }
    else { if(CH<128) SYM=SSYM[CH]; else SYM=NUL; GetCh(input); }
}

int main() {
    for (int i=0;i<128;i++) SSYM[i]=NUL;
    strcpy(KWORD[1],"BEGIN"); strcpy(KWORD[2],"CALL"); strcpy(KWORD[3],"CONST"); strcpy(KWORD[4],"DO");
    strcpy(KWORD[5],"ELSE"); strcpy(KWORD[6],"END"); strcpy(KWORD[7],"FOR"); strcpy(KWORD[8],"IF");
    strcpy(KWORD[9],"ODD"); strcpy(KWORD[10],"PROCEDURE"); strcpy(KWORD[11],"PROGRAM"); strcpy(KWORD[12],"READ");
    strcpy(KWORD[13],"RETURN"); strcpy(KWORD[14],"STEP"); strcpy(KWORD[15],"THEN"); strcpy(KWORD[16],"UNTIL");
    strcpy(KWORD[17],"VAR"); strcpy(KWORD[18],"WHILE"); strcpy(KWORD[19],"WRITE");
    WSYM[1]=BEGINSYM; WSYM[2]=CALLSYM; WSYM[3]=CONSTSYM; WSYM[4]=DOSYM;
    WSYM[5]=ELSESYM; WSYM[6]=ENDSYM; WSYM[7]=FORSYM; WSYM[8]=IFSYM;
    WSYM[9]=ODDSYM; WSYM[10]=PROCSYM; WSYM[11]=PROGSYM; WSYM[12]=READSYM;
    WSYM[13]=RETURNSYM; WSYM[14]=STEPSYM; WSYM[15]=THENSYM; WSYM[16]=UNTILSYM;
    WSYM[17]=VARSYM; WSYM[18]=WHILESYM; WSYM[19]=WRITESYM;
    SSYM['+']=PLUS; SSYM['-']=MINUS; SSYM['(']=LPAREN; SSYM[')']=RPAREN;
    SSYM['=']=EQL; SSYM[',']=COMMA; SSYM['.']=PERIOD; SSYM[';']=SEMICOLON;

    struct { const char* src; SYMBOL expect; int num; const char* id; } tests[] = {
        {"++\n", PLUSPLUS, 0, ""},     {"--\n", MINUSMINUS, 0, ""},
        {"+=\n", PLUS, 0, ""},         {"-5\n", MINUS, 5, ""},
        {"*=\n", BECOMESMUL, 0, ""},   {"*8\n", TIMES, 8, ""},
        {"/=\n", BECOMESDIV, 0, ""},   {"/3\n", SLASH, 3, ""},
        {"&\n", ANDSYM, 0, ""},         {"|\n", ORSYM, 0, ""},
        {"!\n", NOTSYM, 0, ""},         {"<>\n", NEQ, 0, ""},
        {"<=\n", LEQ, 0, ""},           {"<\n", LSS, 0, ""},
        {">=\n", GEQ, 0, ""},           {">\n", GTR, 0, ""},
        {"FOR\n", FORSYM, 0, "FOR"},   {"RETURN\n", RETURNSYM, 0, "RETURN"},
        {"STEP\n", STEPSYM, 0, "STEP"},{"UNTIL\n", UNTILSYM, 0, "UNTIL"},
        {"ELSE\n", ELSESYM, 0, "ELSE"},{"PROGRAM\n", PROGSYM, 0, "PROGRAM"},
        {"VAR\n", VARSYM, 0, "VAR"},   {"WHILE\n", WHILESYM, 0, "WHILE"},
        {":=\n", BECOMES, 0, ""},       {";\n", SEMICOLON, 0, ""},
    };

    int pass=0, fail=0;
    for (auto& t : tests) {
        const char* p = t.src;
        CC=0; LL=0; CH=' '; GetCh(p);
        GetSym(p);
        bool ok = (SYM==t.expect);
        if (ok && t.num!=0) ok = (NUM==t.num);
        if (ok && t.id[0]!=0) ok = (strcmp(ID,t.id)==0);
        if (ok) { printf("PASS: %-8s -> %s", t.src, symNames[SYM]); pass++; }
        else    { printf("FAIL: %-8s -> got %s, expected %s", t.src, symNames[SYM], symNames[t.expect]); fail++; }
        if (SYM==NUMBER) printf(" (%d)", NUM);
        if (SYM==IDENT||SYM>=FORSYM) printf(" [%s]", ID);
        printf("\n");
    }
    printf("\n=== 结果: %d 通过, %d 失败 ===\n", pass, fail);
    return fail ? 1 : 0;
}
