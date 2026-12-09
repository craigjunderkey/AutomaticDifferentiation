#include <iostream>
#include <cstdlib>
#include <cmath>
#include <limits>
#include <string_view>
#include "lexer.h"
#include "parser.h"
#include "function_evaluation.h"
#include "forward_mode.h"
#include "finite_difference.h"
#include "latex_conversion.h"
#include "tests.h"

static constexpr real MACHINE_EPSILON = std::numeric_limits<real>::epsilon();

static void DoFunctionEvaluation(parse_token_stream_result *ParseResult)
{
	std::cout << "\n--Evaluation of f\n";
	real FunctionValue = Evaluate(ParseResult->Root, ParseResult->Expressions.data());
	std::cout << "f\t= " << FunctionValue << "\n";
}

static void DoGradientEvaluationWithForwardMode(parse_token_stream_result *ParseResult)
{
	std::cout << "\n--Evaluation of ∇f using forward mode\n";
	u32 VariableCount = ParseResult->Variables.size();
	for (u32 VariableIndex = 0; VariableIndex < VariableCount; VariableIndex++)
	{
		variable *IndependentVariable = &ParseResult->Variables[VariableIndex];
		value_and_partial ValueAndPartial = EvaluateAndDerive(ParseResult->Root, ParseResult->Expressions.data(), IndependentVariable);
		std::cout << "∂f/∂" << IndependentVariable->Symbol << "\t= " << ValueAndPartial.Partial << "\n";
	}
}

static void DoGradientEvaluationWithFiniteDifference(parse_token_stream_result *ParseResult)
{
	std::cout << "\n--Evaluation of ∇f using central difference\n";
	u32 VariableCount = ParseResult->Variables.size();
	real Spacing = std::sqrt(MACHINE_EPSILON);
	for (u32 VariableIndex = 0; VariableIndex < VariableCount; VariableIndex++)
	{
		variable *IndependentVariable = &ParseResult->Variables[VariableIndex];
		real Partial = EvaluateFiniteDifference(ParseResult->Root, ParseResult->Expressions.data(), IndependentVariable, Spacing);
		std::cout << "∂f/∂" << IndependentVariable->Symbol << "\t= " << Partial << "\n";
	}
}

static void DoLatexConversions(parse_token_stream_result *ParseResult)
{
	std::cout << "\n--Function decomposition converted to LaTeX forest\n";
	OutputSyntaxTree(ParseResult, std::cout);

	//std::cout << "\n--Parse tree converted to LaTeX computational graph\n";
	//OutputComputationalGraph(ParseResult, std::cout);
}

int main(int argc, char *argv[])
{
    if (argc < 2)
	{
		std::cout << "usage: autodiff <expression>\n";
		return EXIT_FAILURE;
	}
	else if (argc == 3)
	{
		if (std::string_view { argv[1] } == "--compare")
		{
			std::filesystem::path TestDirectory { argv[2] };
			DoTests(TestDirectory);
			return EXIT_SUCCESS;
		}
		else
		{
			return EXIT_FAILURE;
		}
	}
	
	// lex user input
	std::vector<token> Tokens = {};
	{
		SetLexerInput(argv[1]);

		bool FoundLexerError = false;
		token CurrentToken = {};
		token_result_info ResultInfo = {};
 
		while (NextToken(&CurrentToken, &ResultInfo))
		{
			// check for error
			if (ResultInfo.IsError)
			{
				FoundLexerError = true;

				std::cerr << "Lexer error @ offset " << CurrentToken.Offset
						  << " for \"" << CurrentToken.TextView << "\".\n";

				if (ResultInfo.ErrorExplanation)
				{
					std::cerr << '\t' << ResultInfo.ErrorExplanation << '\n';
				}
			}
			else
			{
				Tokens.emplace_back(std::move(CurrentToken));
			}
		}

		if (FoundLexerError)
		{
			std::cerr << "Encountered an error while lexing; ending early.\n";
			return EXIT_FAILURE;
		}
	}

	// parse tokens
	parse_token_stream_result ParseResult = ParseTokenStream(Tokens.data(), Tokens.size());
	{
		bool FoundParseError = false;
		parse_error ParseError = {};

		// check for errors
		if (NextParseError(&ParseError))
		{
			FoundParseError = true;

			std::cerr << "Parse error @ offsept " << ParseError.OffendingToken->Offset
					  << " for \"" << ParseError.OffendingToken->TextView << "\".\n";
			std::cerr << '\t' << ParseError.Explanation << '\n';

			// handle unexpected token errors
			if (ParseError.Type == parse_error_type::UnexpectedToken)
			{
				std::cerr << '\t' << "Expected "
						  << TokenTypeToString(ParseError.ExpectedToken) << " but found "
						  << TokenTypeToString(ParseError.OffendingToken->Type) << ".\n";
			}
		}

		if (FoundParseError)
		{
			std::cerr << "Encountered an error while parsing; ending early.\n";
			return EXIT_FAILURE;
		}
	}

	// print variables
	u32 VariableCount = ParseResult.Variables.size();
	{
		if (VariableCount > 0)
		{
			std::cout << "Variables: {";
			for (u32 VariableIndex = 0; VariableIndex < VariableCount; VariableIndex++)
			{
				std::cout << ParseResult.Variables[VariableIndex].Symbol;
				if (VariableIndex != VariableCount - 1)
				{
					std::cout << ", ";
				}
			}
			std::cout << "}.\n";
		}
		else
		{
			std::cout << "No variables found in expression.\n";
		}
	}

	// get values for variables
	for (u32 VariableIndex = 0; VariableIndex < VariableCount; VariableIndex++)
	{
		variable *Variable = &ParseResult.Variables[VariableIndex];
		std::cout << Variable->Symbol << " = ";
		std::cin >> Variable->Value;
	}

	// do analysis
	DoFunctionEvaluation(&ParseResult);
	if (VariableCount > 0)
	{
		DoGradientEvaluationWithForwardMode(&ParseResult);
		DoGradientEvaluationWithFiniteDifference(&ParseResult);
	}

	// do LaTeX conversions
	DoLatexConversions(&ParseResult);
	
	return EXIT_SUCCESS;
}
