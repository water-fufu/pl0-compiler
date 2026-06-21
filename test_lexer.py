#!/usr/bin/env python3
"""模拟 PL/0 课内实验词法分析器——验证所有新增符号"""

NORW = 19
SYMBOLS = {
    'NUL':0, 'IDENT':1, 'NUMBER':2, 'PLUS':3, 'MINUS':4, 'TIMES':5,
    'SLASH':6, 'ODDSYM':7, 'EQL':8, 'NEQ':9, 'LSS':10, 'LEQ':11, 'GTR':12, 'GEQ':13,
    'LPAREN':14, 'RPAREN':15, 'COMMA':16, 'SEMICOLON':17, 'PERIOD':18,
    'BECOMES':19, 'BECOMESMUL':20, 'BECOMESDIV':21,
    'PLUSPLUS':22, 'MINUSMINUS':23,
    'ANDSYM':24, 'ORSYM':25, 'NOTSYM':26,
    'BEGINSYM':27, 'ENDSYM':28, 'IFSYM':29, 'THENSYM':30,
    'ELSESYM':31, 'FORSYM':32, 'STEPSYM':33, 'UNTILSYM':34,
    'WHILESYM':35, 'WRITESYM':36, 'READSYM':37, 'DOSYM':38, 'CALLSYM':39,
    'CONSTSYM':40, 'VARSYM':41, 'PROCSYM':42, 'PROGSYM':43, 'RETURNSYM':44
}
IDX = {v:k for k,v in SYMBOLS.items()}

# 初始化与 C++ 代码完全一致
KWORD = [''] * (NORW + 1)
KWORD[1]='BEGIN'; KWORD[2]='CALL'; KWORD[3]='CONST'; KWORD[4]='DO'
KWORD[5]='ELSE'; KWORD[6]='END'; KWORD[7]='FOR'; KWORD[8]='IF'
KWORD[9]='ODD'; KWORD[10]='PROCEDURE'; KWORD[11]='PROGRAM'; KWORD[12]='READ'
KWORD[13]='RETURN'; KWORD[14]='STEP'; KWORD[15]='THEN'; KWORD[16]='UNTIL'
KWORD[17]='VAR'; KWORD[18]='WHILE'; KWORD[19]='WRITE'

WSYM = [0] * (NORW + 1)
WSYM[1]=SYMBOLS['BEGINSYM']; WSYM[2]=SYMBOLS['CALLSYM']; WSYM[3]=SYMBOLS['CONSTSYM']; WSYM[4]=SYMBOLS['DOSYM']
WSYM[5]=SYMBOLS['ELSESYM']; WSYM[6]=SYMBOLS['ENDSYM']; WSYM[7]=SYMBOLS['FORSYM']; WSYM[8]=SYMBOLS['IFSYM']
WSYM[9]=SYMBOLS['ODDSYM']; WSYM[10]=SYMBOLS['PROCSYM']; WSYM[11]=SYMBOLS['PROGSYM']; WSYM[12]=SYMBOLS['READSYM']
WSYM[13]=SYMBOLS['RETURNSYM']; WSYM[14]=SYMBOLS['STEPSYM']; WSYM[15]=SYMBOLS['THENSYM']; WSYM[16]=SYMBOLS['UNTILSYM']
WSYM[17]=SYMBOLS['VARSYM']; WSYM[18]=SYMBOLS['WHILESYM']; WSYM[19]=SYMBOLS['WRITESYM']

CH = ' '; CC = 0; LL = 0; LINE = ''
SYM = 0; ID = ''; NUM = 0

def GetCh(src_lines):
    global CH, CC, LL, LINE
    if CC == LL:
        if not src_lines: CH = chr(0); return
        line = src_lines.pop(0)
        LL = len(line); CC = 0; CH = ' '
        LINE = line + ' '
    CH = LINE[CC]; CC += 1

def GetSym(src_lines):
    global SYM, ID, NUM, CH, SSYM
    while CH <= ' ' and CH != chr(0): GetCh(src_lines)
    if CH == chr(0): SYM = SYMBOLS['NUL']; return
    if CH == '+':
        GetCh(src_lines)
        if CH == '+': SYM = SYMBOLS['PLUSPLUS']; GetCh(src_lines); return
        SYM = SYMBOLS['PLUS']; return
    if CH == '-':
        GetCh(src_lines)
        if CH == '-': SYM = SYMBOLS['MINUSMINUS']; GetCh(src_lines); return
        SYM = SYMBOLS['MINUS']; return
    if CH == '*':
        GetCh(src_lines)
        if CH == '=': SYM = SYMBOLS['BECOMESMUL']; GetCh(src_lines); return
        SYM = SYMBOLS['TIMES']; return
    if CH == '/':
        GetCh(src_lines)
        if CH == '=': SYM = SYMBOLS['BECOMESDIV']; GetCh(src_lines); return
        SYM = SYMBOLS['SLASH']; return
    if CH == '&': SYM = SYMBOLS['ANDSYM']; GetCh(src_lines); return
    if CH == '|': SYM = SYMBOLS['ORSYM']; GetCh(src_lines); return
    if CH == '!': SYM = SYMBOLS['NOTSYM']; GetCh(src_lines); return
    if 'A' <= CH <= 'Z':
        K = 0; A = ''
        while ('A' <= CH <= 'Z') or ('0' <= CH <= '9'):
            if K < 10: A += CH
            K += 1; GetCh(src_lines)
        ID = A
        i, j = 1, NORW; found = -1
        while i <= j:
            k = (i + j) // 2
            if A <= KWORD[k]: j = k - 1
            if A >= KWORD[k]: i = k + 1
            if A == KWORD[k]: found = k
        if found > 0: SYM = WSYM[found]
        else: SYM = SYMBOLS['IDENT']
        return
    if '0' <= CH <= '9':
        NUM = 0; SYM = SYMBOLS['NUMBER']
        while '0' <= CH <= '9':
            NUM = 10 * NUM + (ord(CH) - ord('0')); GetCh(src_lines)
        return
    if CH == ':':
        GetCh(src_lines)
        if CH == '=': SYM = SYMBOLS['BECOMES']; GetCh(src_lines)
        else: SYM = SYMBOLS['NUL']
        return
    if CH == '<':
        GetCh(src_lines)
        if CH == '>': SYM = SYMBOLS['NEQ']; GetCh(src_lines)
        elif CH == '=': SYM = SYMBOLS['LEQ']; GetCh(src_lines)
        else: SYM = SYMBOLS['LSS']
        return
    if CH == '>':
        GetCh(src_lines)
        if CH == '=': SYM = SYMBOLS['GEQ']; GetCh(src_lines)
        else: SYM = SYMBOLS['GTR']
        return
    if ord(CH) < 128: SYM = SSYM[ord(CH)]
    else: SYM = SYMBOLS['NUL']
    GetCh(src_lines)

# ===== 测试用例 =====
tests = [
    ("++ x", 'PLUSPLUS'), ("-- y", 'MINUSMINUS'), ("+ 5", 'PLUS'), ("- 3", 'MINUS'),
    ("*= 2", 'BECOMESMUL'), ("* 8", 'TIMES'), ("/= 4", 'BECOMESDIV'), ("/ 2", 'SLASH'),
    ("& a", 'ANDSYM'), ("| b", 'ORSYM'), ("! c", 'NOTSYM'),
    ("<> 0", 'NEQ'), ("<= 5", 'LEQ'), (">= 3", 'GEQ'), ("< 2", 'LSS'), ("> 1", 'GTR'),
    ("FOR", 'FORSYM'), ("RETURN", 'RETURNSYM'), ("STEP", 'STEPSYM'), ("UNTIL", 'UNTILSYM'),
    ("ELSE", 'ELSESYM'), ("PROGRAM", 'PROGSYM'), ("VAR", 'VARSYM'),
    (":= 5", 'BECOMES'), (";", 'SEMICOLON'), ("A123", 'IDENT'),
    ("123", 'NUMBER'), ("#", 'NUL'),
]

passed = 0; failed = 0
for source_str, expected_name in tests:
    lines = [source_str + '\n']; src = lines.copy()
    CH = ' '; CC = 0; LL = 0  # noqa: global variables already declared
    GetCh(src); GetSym(src)
    expected = SYMBOLS[expected_name]
    if SYM == expected:
        print(f"PASS: {source_str:20s} -> {IDX[SYM]}")
        passed += 1
    else:
        print(f"FAIL: {source_str:20s} -> got {IDX[SYM]}, expected {expected_name}")
        failed += 1

print(f"\n=== Result: {passed} passed, {failed} failed ===")
