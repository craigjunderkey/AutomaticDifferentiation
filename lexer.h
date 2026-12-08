#include <cstdint>
#include <string_view>

using real = double;

enum class Token_Type
{
	LeftParen,
	RightParen,
	IntLiteral,
	RealLiteral,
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

struct Token
{
	Token_Type type;
	uint32_t offset;
	std::string_view text;
	union
	{
		int valueInt;
		real valueReal;
		char valueChar;
	};
};

struct Token_Result_Info
{
	bool isError;
	const char *errorExplanation;
};

void SetLexerInput(const char *input);
const char *GetLexerInput();
bool NextToken(Token *token, Token_Result_Info *errorInfo);
