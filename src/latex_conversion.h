#pragma once
#include <iostream>
#include "parser.h"

void OutputSyntaxTree(parse_token_stream_result *ParseResult, std::ostream &OutStream);
void OutputComputationalGraph(parse_token_stream_result *ParseResult, std::ostream &OutStream);
