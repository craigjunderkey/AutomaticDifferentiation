<expression> ::= "(" <binary-op> <expression> <expression> ")"
	| "(" <unary-op> <expression> ")"
	| <variable>
	| <constant>
<unary-op> ::= "sin" | "cos" | "exp" | "log"
<binary-op> ::= "+" | "-" | "/" | "*" | "pow"
<constant> ::= <int-literal> | <float-literal>
<int-literal> ::= <digit-list> | "-" <digit-list>
<float-literal> ::= <digit-list> "." <digit-list>
<digit-list> ::= <digit> | <digit> <digit-list>
<digit> ::= "0" | ... | "9"
<variable> ::= "a" | ... | "z"

xy + cos(x) ~> (+ (* x y) (cos x))
