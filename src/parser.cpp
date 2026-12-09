#include "parser.h"
#include <cassert>
#include <iostream>

static std::vector<parse_error> ParseErrors = {};
static u32 ErrorIndex = 0;

bool NextParseError(parse_error *Error)
{
    if (ParseErrors.size() - ErrorIndex == 0)
	{
		return false;
	}

	*Error = ParseErrors[ErrorIndex];
	ErrorIndex++;
	
	return true;
}

binary_expression_type TokenTypeToBinaryExpressionType(token_type TokenType)
{
	assert(IsBinaryOperator(TokenType));
	
	switch (TokenType)
	{
	case token_type::Plus:		return binary_expression_type::Plus;
	case token_type::Minus:		return binary_expression_type::Minus;
	case token_type::Divide:	return binary_expression_type::Divide;
	case token_type::Multiply:	return binary_expression_type::Multiply;
	case token_type::Pow:		return binary_expression_type::Pow;
	default:                    return {};
	}
}

unary_expression_type TokenTypeToUnaryExpressionType(token_type TokenType)
{
	assert(IsUnaryOperator(TokenType));
	
	switch (TokenType)
	{
	case token_type::Sin:		return unary_expression_type::Sin;
	case token_type::Cos:		return unary_expression_type::Cos;
	case token_type::Exp:		return unary_expression_type::Exp;
	case token_type::Log:		return unary_expression_type::Log;
	default:                    return {};
	}
}

token_type BinaryExpressionTypeToTokenType(binary_expression_type BinaryExpressionType)
{
	switch (BinaryExpressionType)
	{
	case binary_expression_type::Plus:		return token_type::Plus;
	case binary_expression_type::Minus:		return token_type::Minus;
	case binary_expression_type::Divide:	return token_type::Divide;
	case binary_expression_type::Multiply:	return token_type::Multiply;
	case binary_expression_type::Pow:		return token_type::Pow;
	default:                                return {};
	}
}

token_type UnaryExpressionTypeToTokenType(unary_expression_type UnaryExpressionType)
{
	switch (UnaryExpressionType)
	{
	case unary_expression_type::Sin:		return token_type::Sin;
	case unary_expression_type::Cos:		return token_type::Cos;
	case unary_expression_type::Exp:		return token_type::Exp;
	case unary_expression_type::Log:		return token_type::Log;
	default:                                return {};
	}
}

static bool ExpectToken(const token *Token, token_type ExpectedTokenType)
{
	if (Token->Type != ExpectedTokenType)
	{
		parse_error ParseError = {
			.Type = parse_error_type::UnexpectedToken,
			.OffendingToken = Token,
			.Explanation = "Unexpected token.",
			.ExpectedToken = ExpectedTokenType
		};
		ParseErrors.emplace_back(std::move(ParseError));
		return false;
	}
	else
	{
		return true;
	}
}

struct parse_expression_result
{
	bool IsError;
	const token *TokenCursor;
	u32 ExpressionIndex;
};

static parse_expression_result
ParseExpression(const token *Tokens, u32 TokensLeft,
				std::vector<expression> &Expressions, std::vector<variable> &Variables)
{
	const token *CurrentToken = &Tokens[0];
	expression ExpressionProduced;

	auto Advance = [&] () -> bool
	{
		if (TokensLeft == 0)
		{
			parse_error ParseError = {
				.OffendingToken = CurrentToken,
				.Explanation = "Missing tokens."
			};
			ParseErrors.emplace_back(std::move(ParseError));
			return false;
		}
		
		CurrentToken++;
		TokensLeft--;
		return true;
	};

	auto ParseChild = [&] () -> parse_expression_result
	{
		parse_expression_result ChildParseResult
			= ParseExpression(CurrentToken, TokensLeft, Expressions, Variables);

		if (!ChildParseResult.IsError)
		{
			u32 TokensConsumed = ChildParseResult.TokenCursor - CurrentToken;
			TokensLeft -= TokensConsumed;
			CurrentToken = ChildParseResult.TokenCursor;
		}

		return ChildParseResult;
	};

	// parse expression
	if (CurrentToken->Type == token_type::LeftParen)
	{
		// expect <unary-op> | <binary-op>
		if (!Advance())
		{
			return parse_expression_result { .IsError = true };
		}
		
		if (IsBinaryOperator(CurrentToken->Type))
		{
		    // parse binary expression
			binary_expression_type BinaryExpressionType
				= TokenTypeToBinaryExpressionType(CurrentToken->Type);
			if (!Advance())
			{
				return parse_expression_result { .IsError = true };
			}

			// parse left child
			parse_expression_result LeftChildParseResult = ParseChild();
			if (LeftChildParseResult.IsError)
			{
				return parse_expression_result { .IsError = true };
			}
			
			// parse right child
			parse_expression_result RightChildParseResult = ParseChild();
			if (RightChildParseResult.IsError)
			{
				return parse_expression_result { .IsError = true };
			}

			// produce expression
			ExpressionProduced = expression {
				.Type = expression_type::Binary,
				.BinaryExpression = binary_expression {
					.Type = BinaryExpressionType,
					.LeftChildIndex = LeftChildParseResult.ExpressionIndex,
					.RightChildIndex = RightChildParseResult.ExpressionIndex
				}
			};

			// check for closing paren
			if (ExpectToken(CurrentToken, token_type::RightParen))
			{
				Advance();
			}
		}
		else if (IsUnaryOperator(CurrentToken->Type))
		{
			// parse unary expression
			unary_expression_type UnaryExpressionType
				= TokenTypeToUnaryExpressionType(CurrentToken->Type);
			Advance();

			// parse child
			parse_expression_result ChildParseResult = ParseChild();
			if (ChildParseResult.IsError)
			{
				return parse_expression_result { .IsError = true };
			}

			// produce expression
			ExpressionProduced = expression {
				.Type = expression_type::Unary,
				.UnaryExpression = unary_expression {
					.Type = UnaryExpressionType,
					.ChildIndex = ChildParseResult.ExpressionIndex
				}
			};

			// check for closing paren
			if (ExpectToken(CurrentToken, token_type::RightParen))
			{
				Advance();
			}
		}
		else
		{
			parse_error ParseError = {
				.OffendingToken = CurrentToken,
				.Explanation = "Expected <unary-op> or <binary-op>."
			};
			ParseErrors.emplace_back(std::move(ParseError));
		}
	}
	else if (CurrentToken->Type == token_type::Variable)
	{
		// parse variable
		variable *Variable = &Variables[0];
		while (Variable->Symbol != CurrentToken->ValueChar)
		{
			Variable++;
		}

		// produce expression
		ExpressionProduced = expression {
			.Type = expression_type::Variable,
			.VariableExpression = variable_expression {
				.Variable = Variable
			}
		};

		Advance();
	}
	else if (CurrentToken->Type == token_type::Constant)
	{
		// parse constant
		constant Constant = {
			.Value = CurrentToken->ValueReal
		};

		// produce expression
		ExpressionProduced = expression {
			.Type = expression_type::Constant,
			.Constant = std::move(Constant)
		};

		Advance();
	}
	else
	{
		parse_error ParseError = {
			.OffendingToken = CurrentToken,
			.Explanation = "Expression must start with a '(', <variable>, or <constant>."
		};
		ParseErrors.emplace_back(std::move(ParseError));
	}
	
	// add expression to list
	Expressions.emplace_back(std::move(ExpressionProduced));
	parse_expression_result Result = {
		.TokenCursor = CurrentToken,
		.ExpressionIndex = static_cast<u32>(Expressions.size() - 1)
	};
	
	return Result;
}

parse_token_stream_result ParseTokenStream(const token *Tokens, u32 TokenCount)
{
	// reset error info
	ParseErrors = {};
	ErrorIndex = 0;

	// initialize result
	parse_token_stream_result ParseResult = {};
	
	// collect variables
	{
		ParseResult.Variables = {};
	    for (u32 TokenIndex = 0; TokenIndex < TokenCount; TokenIndex++)
		{
			token Token = Tokens[TokenIndex];
			if (Token.Type == token_type::Variable)
			{
				char VariableSymbol = Token.ValueChar;

				// check whether the variable symbol is already in the list
				bool VariableAlreadyInList = false;
				for (variable &Variable : ParseResult.Variables)
				{
					if (Variable.Symbol == VariableSymbol)
					{
						VariableAlreadyInList = true;
						break;
					}
				}

				// if not, add it
				if (!VariableAlreadyInList)
				{
					variable Variable = { .Symbol = VariableSymbol };
					ParseResult.Variables.emplace_back(std::move(Variable));
				}
			}
		}
	}

	// create parse tree
	parse_expression_result ParseExpressionResult
		= ParseExpression(Tokens, TokenCount, ParseResult.Expressions, ParseResult.Variables);
	ParseResult.Root = ParseResult.Expressions.data() + ParseResult.Expressions.size() - 1;

	// check for leftover tokens
    if (ParseExpressionResult.TokenCursor < Tokens + TokenCount)
	{
		parse_error ParseError = {
			.OffendingToken = ParseExpressionResult.TokenCursor - 1,
			.Explanation = "Found leftover tokens after parsing."
		};
		ParseErrors.emplace_back(std::move(ParseError));
	}

	return std::move(ParseResult);
}
