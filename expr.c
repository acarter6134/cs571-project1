#include "assert.h"
#include "expr.h"
#include "stdlib.h"
#include "stdio.h"

struct Expr *mk_plus(struct Expr *e1, struct Expr *e2)
{
	struct Expr *ret = malloc(sizeof(struct Expr));
	ret->type = PLUS;
	ret->subexprs.e1 = e1;
	ret->subexprs.e2 = e2;

	return ret;
}

struct Expr *mk_minus(struct Expr *e1, struct Expr *e2)
{
	struct Expr *ret = malloc(sizeof(struct Expr));
	ret->type = MINUS;
	ret->subexprs.e1 = e1;
	ret->subexprs.e2 = e2;

	return ret;
}

struct Expr *mk_times(struct Expr *e1, struct Expr *e2)
{
	struct Expr *ret =  malloc(sizeof(struct Expr));
	ret->type = TIMES;
	ret->subexprs.e1 = e1;
	ret->subexprs.e2 = e2;

	return ret;
}

struct Expr *mk_div(struct Expr *e1, struct Expr *e2)
{
	struct Expr *ret = malloc(sizeof(struct Expr));
	ret->type = DIV;
	ret->subexprs.e1 = e1;
	ret->subexprs.e2 = e2;

	return ret;
}

struct Expr *mk_float(float f)
{
	struct Expr *ret = malloc(sizeof(struct Expr));
	ret->type = FLOAT;
	ret->literal = f;

	return ret;
}

/* This function should create the expr (2 + (5 * 3))
 * using the above constructors.
 */
struct Expr *mk_expr1()
{
	return mk_plus(
		mk_float(2.0),
		mk_times(
			mk_float(5.0),
			mk_float(3.0)));
}

/* This function should create the expr (3 + (1 / 8))
 * using the above constructors.
 */
struct Expr *mk_expr2()
{
	return mk_plus(mk_float(3.0),
		       mk_div(mk_float(1.0),
			      mk_float(8.0)));
}

/* This function should create the expr ((4 / 3) - (4 / (2 + 3)))
 * using the above constructors.
 */
struct Expr *mk_expr3()
{
	return mk_minus(
		mk_div(mk_float(4.0),
		       mk_float(3.0)),
		mk_div(mk_float(4.0),
		       mk_plus(mk_float(2.0),
			       mk_float(3.0))));
}


/*
 * This function should free all memory associated
 * with the given AST.
 */
void free_expr(struct Expr* e)
{
	if (e -> type != FLOAT) {
		free_expr(e -> subexprs.e1);
		free_expr(e -> subexprs.e2);
	}
	free(e);
}

/*
 * This function should evaluate the given AST and
 * return the floating-point result.
 */
float eval(struct Expr* e)
{
	if (e -> type == FLOAT) {
		return e -> literal;
	}

	float left = eval(e -> subexprs.e1);
	float right = eval(e -> subexprs.e2);

	switch (e -> type) {
	case PLUS:
		return left + right;
	case MINUS:
		return left - right;
	case TIMES:
		return left * right;
	case DIV:
		return left / right;
	default:
		assert(0);
		return 0;
	};
}
