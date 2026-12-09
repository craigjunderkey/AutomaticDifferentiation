#pragma once
#include "lexer.h"
#include "types.h"
#include <vector>

struct variable
{
	char Symbol;
	real Value;
};

struct constant
{
	real Value;
};

struct variable_expression
{
	variable *Variable;
};

struct expression;

enum class unary_expression_type
{
	Sin,
	Cos,
	Exp,
	Log
};

struct unary_expression
{
	unary_expression_type Type;
	u32 ChildIndex;
};

enum class binary_expression_type
{
	Plus,
	Minus,
	Divide,
	Multiply,
	Pow
};

struct binary_expression
{
	binary_expression_type Type;
	u32 LeftChildIndex;
	u32 RightChildIndex;
};

enum class expression_type
{
	Unary,
	Binary,
	Variable,
	Constant
};

struct expression
{
	expression_type Type;
	union
	{
		unary_expression UnaryExpression;
		binary_expression BinaryExpression;
		variable_expression VariableExpression;
		constant Constant;
	};
};

enum class parse_error_type
{
	General,
	UnexpectedToken
};

struct parse_error
{
	parse_error_type Type;
	const token *OffendingToken;
	const char *Explanation;
	union
	{
		token_type ExpectedToken;
	};
};

struct parse_token_stream_result
{
	expression *Root;
	std::vector<expression> Expressions;
	std::vector<variable> Variables;
};

parse_token_stream_result ParseTokenStream(const token *Tokens, u32 TokenCount);

bool NextParseError(parse_error *Error);

binary_expression_type TokenTypeToBinaryExpressionType(token_type TokenType);
unary_expression_type TokenTypeToUnaryExpressionType(token_type TokenType);
token_type BinaryExpressionTypeToTokenType(binary_expression_type BinaryExpressionType);
token_type UnaryExpressionTypeToTokenType(unary_expression_type UnaryExpressionType);
