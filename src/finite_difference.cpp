#include "finite_difference.h"
#include "function_evaluation.h"

real EvaluateFiniteDifference(expression *Expression, expression *ExpressionList, variable *IndependentVariable, real Spacing)
{
	// cache original value of the independent variable
	real OriginalIndependentVariableValue = IndependentVariable->Value;

	// compute forward and backward values
	IndependentVariable->Value	= OriginalIndependentVariableValue - Spacing / 2.0f;
	real BackwardValue			= Evaluate(Expression, ExpressionList);

	IndependentVariable->Value	= OriginalIndependentVariableValue + Spacing / 2.0f;
	real ForwardValue			= Evaluate(Expression, ExpressionList);

	// restore independent variable to original value
	IndependentVariable->Value = OriginalIndependentVariableValue;

	return (ForwardValue - BackwardValue) / Spacing;
}
