#pragma once

#include "types.h"
#include <string_view>

enum class token_type
{
	LeftParen,
	RightParen,
	Constant,
	Variable,

	// unary operators
	Sin,
	Cos,
	Exp,
	Log,

	// binary operators
	Plus,
	Minus,
	Divide,
	Multiply,
	Pow
};

struct token
{
	token_type Type;
	u32 Offset;
	std::string_view TextView;
	union
	{
		real ValueReal;
		char ValueChar;
	};
};

struct token_result_info
{
	bool IsError;
	const char *ErrorExplanation;
};

void SetLexerInput(const char *Input);
const char *GetLexerInput();

bool NextToken(token *Token, token_result_info *ResultInfo);

const char *TokenTypeToString(token_type TokenType);

bool IsUnaryOperator(token_type TokenType);
bool IsBinaryOperator(token_type TokenType);
