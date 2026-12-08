#include "lexer.h"
#include <cassert>
#include <ctype.h>
#include <charconv>
#include <cstdlib>

static const char *InputStream = nullptr;
static const char *InputStreamStart = nullptr;

void SetLexerInput(const char *Input)
{
	InputStream = Input;
	InputStreamStart = Input;
}

const char *GetLexerInput()
{
	return InputStreamStart;
}

const char *TokenTypeToString(token_type TokenType)
{
	switch (TokenType)
	{
	case token_type::LeftParen:		return "(";
	case token_type::RightParen:	return ")";
	case token_type::Constant:		return "constant";
	case token_type::Variable:		return "variable";
	case token_type::Sin:			return "sin";
	case token_type::Cos:			return "cos";
	case token_type::Exp:			return "exp";
	case token_type::Log:			return "log";
	case token_type::Plus:			return "+";
	case token_type::Minus:			return "-";
	case token_type::Divide:		return  "/";
	case token_type::Multiply:		return "*";
	case token_type::Pow:			return "pow";
	}

	return nullptr;
}

bool NextToken(token *Token, token_result_info *ResultInfoOut)
{
	assert(InputStream != nullptr);

	// skip any whitespace
    while (isblank(*InputStream) && *InputStream != '\0')
	{
		InputStream++;
	}

	// done if we found a null-terminating byte
	if (*InputStream == '\0')
	{
		return false;
	}

	// initialize token
	*Token = token {};
	token_result_info ResultInfo = {};
	Token->Offset = static_cast<uint32_t>(InputStream - InputStreamStart);

	// advance until whitespace, (, ), or null-terminating byte
	const char *TokenStart = InputStream;
	while (!isblank(*InputStream)
		   && *InputStream != '('
		   && *InputStream != ')'
		   && *InputStream != '\0')
	{
		InputStream++;
	}

	if (InputStream == TokenStart)
	{
		InputStream++;
	}
	
	uint32_t TokenLength = static_cast<uint32_t>(InputStream - TokenStart);
	Token->TextView = std::string_view(TokenStart, TokenLength);
	
	// identify new token
    if (*TokenStart == '(')
	{
		Token->Type = token_type::LeftParen;
	}
	else if (*TokenStart == ')')
	{
		Token->Type = token_type::RightParen;
	}
	else if (isdigit(*TokenStart) || (*TokenStart == '-' && TokenLength > 1))
	{
		std::from_chars_result ParseResult;
		Token->Type = token_type::Constant;
		ParseResult =
			std::from_chars(TokenStart, TokenStart + TokenLength, Token->ValueReal);

		// check for parse errors
		if (ParseResult.ptr != TokenStart + TokenLength)
		{
			ResultInfo.IsError = true;
			ResultInfo.ErrorExplanation = "Could not parse number.";
		}
	}
	else if (islower(*TokenStart) && TokenLength == 1)
	{
		Token->Type = token_type::Variable;
		Token->ValueChar = *TokenStart;
	}
	// unary operators
	else if (Token->TextView == TokenTypeToString(token_type::Sin))
	{
		Token->Type = token_type::Sin;
	}
	else if (Token->TextView == TokenTypeToString(token_type::Cos))
	{
		Token->Type = token_type::Cos;
	}
	else if (Token->TextView == TokenTypeToString(token_type::Exp))
	{
		Token->Type = token_type::Exp;
	}
	else if (Token->TextView == TokenTypeToString(token_type::Log))
	{
		Token->Type = token_type::Log;
	}
	// binary operators
	else if (Token->TextView == TokenTypeToString(token_type::Plus))
	{
		Token->Type = token_type::Plus;
	}
	else if (Token->TextView == TokenTypeToString(token_type::Minus))
	{
		Token->Type = token_type::Minus;
	}
	else if (Token->TextView == TokenTypeToString(token_type::Divide))
	{
		Token->Type = token_type::Divide;
	}
	else if (Token->TextView == TokenTypeToString(token_type::Multiply))
	{
		Token->Type = token_type::Multiply;
	}
	else if (Token->TextView == TokenTypeToString(token_type::Pow))
	{
		Token->Type = token_type::Pow;
	}
	else
	{
		ResultInfo.IsError = true;
		ResultInfo.ErrorExplanation = "Token not recognized.";
	}

	// report result if the user supplied a pointer
	if (ResultInfoOut)
	{
		*ResultInfoOut = ResultInfo;
	}

	return true;
}

bool IsUnaryOperator(token_type TokenType)
{
	return TokenType == token_type::Sin
		|| TokenType == token_type::Cos
		|| TokenType == token_type::Exp
		|| TokenType == token_type::Log;
}

bool IsBinaryOperator(token_type TokenType)
{
	return TokenType == token_type::Plus
		|| TokenType == token_type::Minus
		|| TokenType == token_type::Divide
		|| TokenType == token_type::Multiply
		|| TokenType == token_type::Pow;
}
