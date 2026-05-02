

# Generals

expr = list
     | atom

list = "(" expr < expr > ")"

# Literal types
int:  
e.g. (add 1 -2)

floats:  
e.g. (add 1.2 -3.4)

strings:  
e.g. (print "Hello World")

# Quote operator
(quote (+ 1 2)) returns "(+ 1 2)" so the LIST and not 3
its also the same as
'(+ 1 2)  
The reason is that in this way a list can be passed through to a function e.g.
(sort '(3 2 5 1)) -> (1 2 3 5)
instead of trying to "call" the function with name "3".
 


# Function definition
(defun name (< parameter >)
     ( ... )
     ( ... )
)
The value of the last expression is returned.

# Control flow
(if (< condition >)
     ( returned if true )
     ( returned if false )
)

(cond 
     (( < condition > ) ( retuned if true ) )
     (( < condition > ) ( retuned if true ) )
     (( < condition > ) ( retuned if true ) )
     (( < condition > ) ( retuned if true ) )
     (else ( retuned if false ) )
)

# local variables
(let name init_value)
to use inside functions


