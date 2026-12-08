#pragma once
#include "parser.h"
#include "types.h"

value_and_partial EvaluateAndDerive(expression *Expression, expression *ExpressionList, variable *IndependentVariable);
