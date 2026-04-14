package com.craftinginterpreters.lox;

abstract class ExprType {
    interface Expr {
        <R> R accept(Visitor<R> visitor);
    }

    interface Visitor<R> {
        R visitBinaryExpr(Binary expr);
        R visitGroupingExpr(Grouping expr);
        R visitLiteralExpr(Literal expr);
        R visitUnaryExpr(Unary expr);
    }

    static record Binary (
        Expr left,
        Token operator,
        Expr right
    ) implements Expr { 
        @Override
        public <R> R accept(Visitor<R> visitor) {
            return visitor.visitBinaryExpr(this);
        }
    }

    static record Grouping (
        Expr expression
    ) implements Expr { 
        @Override
        public <R> R accept(Visitor<R> visitor) {
            return visitor.visitGroupingExpr(this);
        }
    }

    static record Literal (
        Object value
    ) implements Expr {
        @Override
        public <R> R accept(Visitor<R> visitor) {
            return visitor.visitLiteralExpr(this);
        }
    }

    static record Unary (
        Token operator,
        Expr right
    ) implements Expr {
        @Override
        public <R> R accept(Visitor<R> visitor) {
            return visitor.visitUnaryExpr(this);
        }
    }
}

