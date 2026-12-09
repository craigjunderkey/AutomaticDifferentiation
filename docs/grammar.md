```
<expression> ::= "(" <binary-op> <expression> <expression> ")"
	| "(" <unary-op> <expression> ")"
	| <variable>
	| <constant>
<unary-op> ::= "+" | "-" | "/" | "*" | "pow"
<binary-op> ::= "sin" | "cos" | "exp" | "log"
<constant> ::= <digit-list> "." <digit-list>
    | "-" <digit-list> "." <digit-list>
	| <digit-list>
	| "-" <digit-list>
<digit-list> ::= <digit> | <digit> <digit-list>
<digit> ::= "0" | ... | "9"
<variable> ::= "a" | ... | "z"
```
