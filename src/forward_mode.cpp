#include <cmath>
#include "forward_mode.h"

static value_and_partial
EvaluateAndDeriveUnaryExpression(expression *Expression, expression *ExpressionList, variable *IndependentVariable)
{
	unary_expression *UnaryExpression = &Expression->UnaryExpression;

	// evaluate and derive child
	expression *Child				= &ExpressionList[UnaryExpression->ChildIndex];
	value_and_partial ChildResult	= EvaluateAndDerive(Child, ExpressionList, IndependentVariable);

	// evaluate and derive this
	value_and_partial Output;

	switch (UnaryExpression->Type)
	{

	case unary_expression_type::Sin:
	{
		Output.Value	= std::sin(ChildResult.Value);
		Output.Partial	= std::cos(ChildResult.Value) * ChildResult.Partial;
	} break;

	case unary_expression_type::Cos:
	{
		Output.Value	= std::cos(ChildResult.Value);
		Output.Partial	= -std::sin(ChildResult.Value) * ChildResult.Partial;
	} break;

	case unary_expression_type::Exp:
	{
		Output.Value	= std::exp(ChildResult.Value);
		Output.Partial	= std::exp(ChildResult.Value) * ChildResult.Partial;
	} break;

	case unary_expression_type::Log:
	{
		Output.Value	= std::log(ChildResult.Value);
		Output.Partial	= ChildResult.Partial / ChildResult.Value;
	} break;
	
	}
	
	return Output;
}

static value_and_partial
EvaluateAndDeriveBinaryExpression(expression *Expression, expression *ExpressionList, variable *IndependentVariable)
{
	binary_expression *BinaryExpression = &Expression->BinaryExpression;

	// evaluate and derive children
	expression *LeftChild				= &ExpressionList[BinaryExpression->LeftChildIndex];
	expression *RightChild				= &ExpressionList[BinaryExpression->RightChildIndex];
	value_and_partial LeftChildResult	= EvaluateAndDerive(LeftChild, ExpressionList, IndependentVariable);
	value_and_partial RightChildResult	= EvaluateAndDerive(RightChild, ExpressionList, IndependentVariable);

	// evaluate and derive this
	value_and_partial Output;

	switch (BinaryExpression->Type)
	{

	case binary_expression_type::Plus:
	{
		Output.Value	= LeftChildResult.Value + RightChildResult.Value;
		Output.Partial	= LeftChildResult.Partial + RightChildResult.Partial;
	} break;

	case binary_expression_type::Minus:
	{
		Output.Value	= LeftChildResult.Value - RightChildResult.Value;
		Output.Partial	= LeftChildResult.Partial - RightChildResult.Partial;
	} break;

	case binary_expression_type::Divide:
	{
		Output.Value	= LeftChildResult.Value / RightChildResult.Value;
		Output.Partial	=
			(LeftChildResult.Partial * RightChildResult.Value - LeftChildResult.Value * RightChildResult.Partial)
			/ (RightChildResult.Value * RightChildResult.Value);
	} break;

	case binary_expression_type::Multiply:
	{
		Output.Value	= LeftChildResult.Value * RightChildResult.Value;
		Output.Partial	= LeftChildResult.Partial * RightChildResult.Value + LeftChildResult.Value * RightChildResult.Partial;
	} break;

	case binary_expression_type::Pow:
	{
		Output.Value	= std::pow(LeftChildResult.Value, RightChildResult.Value);
		Output.Partial  =
			RightChildResult.Value * std::pow(LeftChildResult.Value, RightChildResult.Value - 1.0f) * LeftChildResult.Partial
			+ std::pow(LeftChildResult.Value, RightChildResult.Value) * std::log(LeftChildResult.Value) * RightChildResult.Partial;
	} break;
	
	}
	
	return Output;
}

static value_and_partial
EvaluateAndDeriveVariableExpression(expression *Expression, expression *ExpressionList, variable *IndependentVariable)
{
	value_and_partial Output;
	variable *Variable = Expression->VariableExpression.Variable;
	
	Output.Value = Variable->Value;
	if (Variable == IndependentVariable)
	{
		Output.Partial = 1.0f;
	}
	else
	{
		Output.Partial = 0.0f;
	}	
	
	return Output;
}

static value_and_partial
EvaluateAndDeriveConstant(expression *Expression, expression *ExpressionList, variable *IndependentVariable)
{
	value_and_partial Output;

	Output.Value	= Expression->Constant.Value;
	Output.Partial	= 0.0f;
	
	return Output;
}

value_and_partial EvaluateAndDerive(expression *Expression, expression *ExpressionList, variable *IndependentVariable)
{
	switch (Expression->Type)
	{
	case expression_type::Unary:	return EvaluateAndDeriveUnaryExpression(Expression, ExpressionList, IndependentVariable);
	case expression_type::Binary:	return EvaluateAndDeriveBinaryExpression(Expression, ExpressionList, IndependentVariable);
	case expression_type::Variable: return EvaluateAndDeriveVariableExpression(Expression, ExpressionList, IndependentVariable);
	case expression_type::Constant: return EvaluateAndDeriveConstant(Expression, ExpressionList, IndependentVariable);
	}
}
