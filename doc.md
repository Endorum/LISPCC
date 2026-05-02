At first i need to plan the different subsections

# Lexer / Tokenizer
Should simply differentiate between Parenthesies numbers and "other" (named symbols in general)
Symbols include operators as Well!
Tokentypes:
- LPAREN
- RPAREN
- NUMBER (int and float)
- SYMBOL

# Parser
From the token stream, next the syntax tree is build.
The tree is generated pretty easily based on the parenthesies
and some syntax rules e.g.
(add 1 2)  
is a function call to function "add" with arguments 1 and 2.
And this is bascially IT!
Every argument can, it self ofcourse also be a fucntion call e.g.
(add 1 (mul 3 4))   
3*4 is evaluated first then
12 + 1 = 13.
Order of operations dont exist!

The file is parse as a set of function definitions,
and the main function is then called as an entry.
E.g. progarm code:
```lisp
(defun add (a b)
    (+ a b)
)

(defun mul (a b)
    (* a b)
)

(defun main ()
    (add (mul 4 5) 6)
)
```

the result of the last line of the funciton is retunred generally

# Generator

## First: IR Generation
there are multiple versions to choose from.
A common one is
TAC / Three Address Code   
Or Tuple based. e.g.
```assembly
(JUMP, L2)         //     goto L2
(LABEL, L1)        // L1:
(SHR, 3, x, t0)    //     t0 := 3 >> x
(DIV, y, t0, t1)   //     t1 := y / t0
(COPY, t1, x)      //     x := t1
(JZ, y, L3)        //     if y == 0 goto L3
(SUB, x, 3, t2)    //     t2 := x - 3
(PRINT, t2)        //     print t2
(LABEL, L3)        // L3:
(LABEL, L2)        // L2:
(MUL, 4, y, t4)    //     t4 := 4 * y
(LT, x, t4, t5)    //     t5 < t4
(JNZ, t5, L1)      //     if t5 != 0 goto L1
``` 
Or stackbased:
```assembly
    JUMP L2
L1:
    PUSH y
    PUSHC 3
    PUSH x
    SHR
    DIV
    STORE x
    PUSH y
    JZERO L3
    PUSH x
    PUSHC 3
    SUB
    PRINT
L3:
L2:
    PUSH x
    PUSHC 4
    PUSH y
    MUL
    LESS
    JNOTZERO L1
```

i like the Tuple based IR.

