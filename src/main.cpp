#include <iostream>
#include <cstdlib>
#include "lexer.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
	{
		std::cout << "usage: autodiff <expression>\n";
		return EXIT_FAILURE;
	}

	SetLexerInput(argv[1]);

	bool foundError = false;
	Token token;
	Token_Result_Info resultInfo;

	while (NextToken(&token, &resultInfo))
	{
		// check for error
		if (resultInfo.isError)
		{
			foundError = true;
			
			std::cerr << "Lexer error @ offset " << token.offset
					  << " for \"" << token.text << "\".\n";

			if (resultInfo.errorExplanation)
			{
				std::cerr << '\t' << resultInfo.errorExplanation << '\n';
			}
		}

		// debug: print token type
		std::cout << "Found token: " << static_cast<uint32_t>(token.type)
				  << ", \"" << token.text << "\"\n";
	}
	
	return EXIT_SUCCESS;
}
