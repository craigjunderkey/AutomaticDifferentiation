#pragma once
#include "parser.h"
#include "types.h"

real EvaluateBinaryOperator(binary_expression_type BinaryOperator, real LeftValue, real RightValue);
real EvaluateUnaryOperator(unary_expression_type UnaryOperator, real Value);
real Evaluate(expression *Expression, expression *ExpressionList);
