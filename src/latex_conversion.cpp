#include "latex_conversion.h"
#include "lexer.h"

static void
OutputExpression(expression *Expression, parse_token_stream_result *ParseResult, std::ostream &OutStream)
{
	OutStream << "[";
	
	switch (Expression->Type)
	{
		
	case expression_type::Unary:
	{
		OutStream << TokenTypeToString(UnaryExpressionTypeToTokenType(Expression->UnaryExpression.Type))
				  << " ";
		
		OutputExpression(
			&ParseResult->Expressions[Expression->UnaryExpression.ChildIndex],
			ParseResult,
			OutStream);
		
	} break;

	case expression_type::Binary:
	{
		OutStream << TokenTypeToString(BinaryExpressionTypeToTokenType(Expression->BinaryExpression.Type))
				  << " ";

		OutputExpression(
			&ParseResult->Expressions[Expression->BinaryExpression.LeftChildIndex],
			ParseResult,
			OutStream);
		OutStream << " ";
		OutputExpression(
			&ParseResult->Expressions[Expression->BinaryExpression.RightChildIndex],
			ParseResult,
			OutStream);
	} break;

	case expression_type::Variable:
	{
		OutStream << "$" << Expression->VariableExpression.Variable->Symbol << "$";
	} break;

	case expression_type::Constant:
	{
		OutStream << Expression->Constant.Value;
	} break;
	
	}

	OutStream << "]";
}

void OutputSyntaxTree(parse_token_stream_result *ParseResult, std::ostream &OutStream)
{
	OutStream << "\\begin{forest}\n\t";

	OutStream << "[$f({";
	u32 VariableCount = ParseResult->Variables.size();
	for (u32 VariableIndex = 0; VariableIndex < VariableCount; VariableIndex++)
	{
		OutStream << ParseResult->Variables[VariableIndex].Symbol;
		if (VariableIndex < VariableCount - 1)
		{
			OutStream << ", ";
		}
	}
	OutStream << "})$ ";
	
	OutputExpression(ParseResult->Root, ParseResult, OutStream);
	OutStream << "]\n\\end{forest}\n";
}

void OutputComputationalGraph(parse_token_stream_result *ParseResult, std::ostream &OutStream)
{
}
