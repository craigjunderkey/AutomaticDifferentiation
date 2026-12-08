#include "lexer.h"
#include <cassert>
#include <ctype.h>
#include <charconv>
#include <cstdlib>

static const char *inputStream = nullptr;
static const char *inputStreamStart = nullptr;

void SetLexerInput(const char *input)
{
	inputStream = input;
	inputStreamStart = input;
}

const char *GetLexerInput()
{
	return inputStreamStart;
}

static bool RangeContainsCharacter(const char *start, const char *end, char searchCharacter)
{
	assert(start != nullptr);
	assert(end != nullptr);

	while (start <= end)
	{
		if (*start == searchCharacter)
		{
			return true;
		}
		start++;
	}

	return false;
}

bool NextToken(Token *token, Token_Result_Info *resultInfo)
{
	assert(inputStream != nullptr);

	// skip any whitespace
    while (isblank(*inputStream) && *inputStream != '\0')
	{
		inputStream++;
	}

	// done if we found a null-terminating byte
	if (*inputStream == '\0')
	{
		return false;
	}

	// initialize token
	*token = Token {};
	*resultInfo = Token_Result_Info {};
	token->offset = static_cast<uint32_t>(inputStream - inputStreamStart);

	// advance until whitespace, (, ), or null-terminating byte
	const char *tokenStart = inputStream;
	while (!isblank(*inputStream)
		   && *inputStream != '('
		   && *inputStream != ')'
		   && *inputStream != '\0')
	{
		inputStream++;
	}

	if (inputStream == tokenStart)
	{
		inputStream++;
	}
	
	uint32_t tokenLength = static_cast<uint32_t>(inputStream - tokenStart);
	token->text = std::string_view(tokenStart, tokenLength);
	
	// identify new token
    if (*tokenStart == '(')
	{
		token->type = Token_Type::LeftParen;
	}
	else if (*tokenStart == ')')
	{
		token->type = Token_Type::RightParen;
	}
	else if (isdigit(*tokenStart))
	{
		std::from_chars_result parseResult;
		
	    if (RangeContainsCharacter(tokenStart, tokenStart + tokenLength, '.'))
		{
			token->type = Token_Type::RealLiteral;
			parseResult =
				std::from_chars(tokenStart, tokenStart + tokenLength, token->valueReal);
		}
		else
		{
			token->type = Token_Type::IntLiteral;
		    parseResult =
				std::from_chars(tokenStart, tokenStart + tokenLength, token->valueInt);
		}

		if (parseResult.ptr != tokenStart + tokenLength)
		{
			resultInfo->isError = true;
			resultInfo->errorExplanation = "Could not parse number.";
		}
	}
	else if (islower(*tokenStart) && tokenLength == 1)
	{
		token->type = Token_Type::Variable;
		token->valueChar = *tokenStart;
	}
	else
	{
		resultInfo->isError = true;
		resultInfo->errorExplanation = "Token not recognized.";
	}

	return true;
}
