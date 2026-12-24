// объявление функций и классов для вычисления арифметических выражений

#ifndef __ARITHMETIC_H__
#define __ARITHMETIC_H__

#include <cstddef>
#include <map>
#include <string>
#include <vector>

// Ошибка в выражении: позиция символа (нумерация с 0) и описание
struct TError
{
    size_t pos;
    std::string message;

    TError(size_t p, const std::string& m) : pos(p), message(m) {}
};

// Арифметическое выражение: проверка корректности, перевод в
// постфиксную форму (обратную польскую запись) и вычисление.
//
// Поддерживается: числа (вещественные), переменные (буквы, цифры, '_'),
// операции + - * /, скобки, унарный минус в начале выражения или после '(',
// функции sin, cos, tan, ln, exp, sqrt, abs.
class TPostfix
{
public:
    typedef std::map<std::string, double> TVariables;

    explicit TPostfix(const std::string& infix);

    const std::string& GetInfix() const { return infix; }

    // Проверка корректности выполняется при создании объекта
    bool IsCorrect() const { return errors.empty(); }
    const std::vector<TError>& GetErrors() const { return errors; }

    // Постфиксная запись, лексемы разделены пробелами.
    // Унарный минус обозначается символом '~'.
    // Для некорректного выражения - std::logic_error.
    std::string GetPostfix() const;

    // Имена переменных выражения без повторов, в порядке первого вхождения
    std::vector<std::string> GetVariables() const;

    // Вычисление. Исключения:
    //  std::logic_error   - выражение некорректно,
    //  std::runtime_error - не задано значение переменной,
    //  std::domain_error  - деление на ноль, ln/sqrt от недопустимого аргумента.
    double Calculate(const TVariables& vars = TVariables()) const;

private:
    enum TTokenType { NUMBER, VARIABLE, FUNCTION, OPERATOR, UNARY_MINUS, LPAREN, RPAREN };

    struct TToken
    {
        TTokenType type;
        std::string text;
        double value;
        size_t pos;

        TToken() : type(NUMBER), value(0), pos(0) {}
        TToken(TTokenType t, const std::string& s, double v, size_t p)
            : type(t), text(s), value(v), pos(p) {
        }
    };

    std::string infix;
    std::vector<TError> errors;
    std::vector<TToken> tokens;   // лексемы исходного выражения
    std::vector<TToken> postfix;  // лексемы в постфиксном порядке

    void Tokenize();
    void Check();
    void ToPostfix();
    static int Priority(const TToken& t);
};

#endif
