#include "function_evaluation.h"
#include <cmath>
#include <iostream>

real EvaluateUnaryOperator(unary_expression_type UnaryOperator, real Value)
{
	switch (UnaryOperator)
	{
	case unary_expression_type::Sin:		return std::sin(Value);
	case unary_expression_type::Cos:		return std::cos(Value);
	case unary_expression_type::Exp:		return std::exp(Value);
	case unary_expression_type::Log:		return std::log(Value);
	}
}

real EvaluateBinaryOperator(binary_expression_type BinaryOperator, real LeftValue, real RightValue)
{
	switch (BinaryOperator)
	{
	case binary_expression_type::Plus:		return LeftValue + RightValue;
	case binary_expression_type::Minus:		return LeftValue - RightValue;
	case binary_expression_type::Divide:	return LeftValue / RightValue;
	case binary_expression_type::Multiply:	return LeftValue * RightValue;
	case binary_expression_type::Pow:		return std::pow(LeftValue, RightValue);
	}
}

real Evaluate(expression *Expression, expression *ExpressionList)
{
	real Value;
	
	switch (Expression->Type)
	{

	case expression_type::Unary:
	{
		expression *Child = &ExpressionList[Expression->UnaryExpression.ChildIndex];
		real ChildValue = Evaluate(Child, ExpressionList);
		Value = EvaluateUnaryOperator(
			Expression->UnaryExpression.Type,
			ChildValue
			);
	} break;

	case expression_type::Binary:
	{
		expression *LeftChild = &ExpressionList[Expression->BinaryExpression.LeftChildIndex];
		real LeftChildValue = Evaluate(LeftChild, ExpressionList);

		expression *RightChild = &ExpressionList[Expression->BinaryExpression.RightChildIndex];
		real RightChildValue = Evaluate(RightChild, ExpressionList);
		
		Value = EvaluateBinaryOperator(
			Expression->BinaryExpression.Type,
			LeftChildValue,
			RightChildValue
			);
	} break;

	case expression_type::Variable:
	{
		Value = Expression->VariableExpression.Variable->Value;
	} break;

	case expression_type::Constant:
	{
	    Value = Expression->Constant.Value;
	} break;

	}

	return Value;
}
