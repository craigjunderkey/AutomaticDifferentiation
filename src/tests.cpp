#include <fstream>
#include <vector>
#include <limits>
#include <cmath>
#include <chrono>
#include "tests.h"
#include "parser.h"
#include "lexer.h"
#include "types.h"
#include "forward_mode.h"
#include "finite_difference.h"

static constexpr real MACHINE_EPSILON = std::numeric_limits<real>::epsilon();

void DoTests(std::filesystem::path &OutputDirectory)
{
	const real Spacing = std::sqrt(MACHINE_EPSILON);
	
	// test 1: compare to finite difference for sin(x^x), x = 1..100
	{
		// set up output file
		std::ofstream OutFile = { OutputDirectory / "test1.csv" };
		OutFile << "X,ForwardModePartial,ForwardModeNumNanoseconds,"
				<< "FiniteDifferencePartial,FiniteDifferenceNumNanoseconds\n";
		
		// lex function
		SetLexerInput("(sin (pow x x))");
		std::vector<token> Tokens = {};
		token CurrentToken = {};
		while (NextToken(&CurrentToken, nullptr))
		{
			Tokens.emplace_back(std::move(CurrentToken));
		}

		// parse tokens
		parse_token_stream_result ParseResult = ParseTokenStream(Tokens.data(), Tokens.size());

		// take partial derivative of function wrt x for x = 1..100
		for (u32 Iterate = 1; Iterate <= 100; Iterate++)
		{
			real X = static_cast<real>(Iterate);
			variable *IndependentVariable = &ParseResult.Variables[0];
			IndependentVariable->Value = X;

			// forward mode
			std::chrono::time_point TimeBeforeStarting = std::chrono::high_resolution_clock::now();
			value_and_partial ForwardModeResult =
				EvaluateAndDerive(ParseResult.Root, ParseResult.Expressions.data(), IndependentVariable);
			std::chrono::nanoseconds ForwardModeNumNanoseconds =
				std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now() - TimeBeforeStarting);

			// finite difference
			TimeBeforeStarting = std::chrono::high_resolution_clock::now();
			real FiniteDifferenceResult =
				EvaluateFiniteDifference(ParseResult.Root, ParseResult.Expressions.data(),
										 IndependentVariable, Spacing);
			std::chrono::nanoseconds FiniteDifferenceNumNanoseconds =
				std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now() - TimeBeforeStarting);

			// write results
			OutFile << X << ',' << ForwardModeResult.Partial << ',' << ForwardModeNumNanoseconds.count()
					<< ',' << FiniteDifferenceResult << ',' << FiniteDifferenceNumNanoseconds.count() << '\n';
		}
	}

	// test 2: compare to finite difference for x + x^2 - x^3 + x^4 - x^5, x = 1..100
	{
		// set up output file
		std::ofstream OutFile { OutputDirectory / "test2.csv" };
		OutFile << "X,ForwardModePartial,ForwardModeNumNanoseconds,"
				<< "FiniteDifferencePartial,FiniteDifferenceNumNanoseconds\n";

		// lex function
		SetLexerInput("(+ x (- (pow x 2) (+ (pow x 3) (- (pow x 4) (pow x 5)))))");
		std::vector<token> Tokens = {};
		token CurrentToken = {};
		while (NextToken(&CurrentToken, nullptr))
		{
			Tokens.emplace_back(std::move(CurrentToken));
		}

		// parse tokens
		parse_token_stream_result ParseResult = ParseTokenStream(Tokens.data(), Tokens.size());

		// take partial derivative of function wrt x for x = 1..100
		for (u32 Iterate = 1; Iterate <= 100; Iterate++)
		{
			real X = static_cast<real>(Iterate);
			variable *IndependentVariable = &ParseResult.Variables[0];
			IndependentVariable->Value = X;

			// forward mode
			std::chrono::time_point TimeBeforeStarting = std::chrono::high_resolution_clock::now();
			value_and_partial ForwardModeResult =
				EvaluateAndDerive(ParseResult.Root, ParseResult.Expressions.data(), IndependentVariable);
			std::chrono::nanoseconds ForwardModeNumNanoseconds =
				std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now() - TimeBeforeStarting);

			// finite difference
			TimeBeforeStarting = std::chrono::high_resolution_clock::now();
			real FiniteDifferenceResult =
				EvaluateFiniteDifference(ParseResult.Root, ParseResult.Expressions.data(),
										 IndependentVariable, Spacing);
			std::chrono::nanoseconds FiniteDifferenceNumNanoseconds =
				std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now() - TimeBeforeStarting);

			// write results
			OutFile << X << ',' << ForwardModeResult.Partial << ',' << ForwardModeNumNanoseconds.count()
					<< ',' << FiniteDifferenceResult << ',' << FiniteDifferenceNumNanoseconds.count() << '\n';
		}
	}
}
