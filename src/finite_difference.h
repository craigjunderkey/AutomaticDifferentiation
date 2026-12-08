#pragma once
#include "parser.h"
#include "types.h"

real EvaluateFiniteDifference(expression *Expression, expression *ExpressionList, variable *IndependentVariable, real Spacing);
