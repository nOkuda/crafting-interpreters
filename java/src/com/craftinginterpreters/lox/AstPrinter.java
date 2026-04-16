package com.craftinginterpreters.lox;

class AstPrinter {
    String print(Expr expr) {
        return switch(expr) {
            case Expr.Binary(Expr left, Token operator, Expr right) -> {
                yield parenthesize(operator.lexeme, left, right);
            }
            case Expr.Grouping(Expr expression) -> {
                yield parenthesize("group", expression);
            }
            case Expr.Literal(Object value) -> {
                if (value == null) yield "nil";
                yield value.toString();
            }
            case Expr.Unary(Token operator, Expr right) -> {
                yield parenthesize(operator.lexeme, right);
            }
            default -> throw new IllegalStateException("Unknown Expr: " + expr.toString());
        };
    }

    private String parenthesize(String name, Expr... exprs) {
        StringBuilder builder = new StringBuilder();

        builder.append("(").append(name);
        for (Expr expr : exprs) {
            builder.append(" ");
            builder.append(print(expr));
        }
        builder.append(")");

        return builder.toString();
    }

    public static void main(String[] args) {
        Expr expression = new Expr.Binary(
            new Expr.Unary(
                new Token(TokenType.MINUS, "-", null, 1),
                new Expr.Literal(123)
            ),
            new Token(TokenType.STAR, "*", null, 1),
            new Expr.Grouping(
                new Expr.Literal(45.67)
            )
        );

        System.out.println(new AstPrinter().print(expression));
    }
}
