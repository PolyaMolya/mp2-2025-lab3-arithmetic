// объ€вление функций и классов дл€ вычислени€ арифметических выражений
#define MaxLexemTextLen 32
#define MaxErrorLen 128

#include "stack.h"
#include <string>
#include <cctype>
#include <cstring>

enum LexemType {
    LexemNumber,
    LexemPerem,
    LexemOperation,
    LexemOpenParen,
    LexemCloseParen,
    LexemError
};

struct Lexem {
    LexemType type;
    char text[MaxLexemTextLen];
    double value;
    int position;
};

struct LexemList {
    Lexem* data;
    int count;
    int capacity;
};

struct CheckResult {
    int isValid;
    int errorPos;
    char message[MaxErrorLen];
};

struct PeremValue {
    char name[MaxLexemTextLen];
    double value;
};

void CopyLexemText(char* to, const char* from, int maxLen) {
    int i = 0;
    while (i < maxLen - 1 && from[i] != '\0') {
        to[i] = from[i];
        i++;
    }
    to[i] = '\0';
}

void AddLexem(LexemList* list, Lexem el) {
    if (list->count >= list->capacity) {
        int newCap;
        if (list->capacity == 0) {
            newCap = 16;
        }
        else {
            newCap = list->capacity * 2;
        }

        Lexem* temp = (Lexem*)realloc(list->data, sizeof(Lexem) * newCap);
        if (temp == NULL) {
            throw std::bad_alloc();
        }

        list->data = temp;
        list->capacity = newCap;
    }

    list->data[list->count] = el;
    list->count++;
}

LexemList SplitToLexems(const char* expr) {
    LexemList list;
    list.capacity = 16;
    list.count = 0;
    list.data = (Lexem*)malloc(sizeof(Lexem) * list.capacity);
    if (list.data == NULL) {
        throw std::bad_alloc();
    }
    int pos = 0;
    while (expr[pos] != '\0') {
        char ch = expr[pos];
        if (ch == ' ' || ch == '\t') {
            pos++;
            continue;
        }
        if (ch == '(') {
            Lexem el;
            el.type = LexemOpenParen;
            CopyLexemText(el.text, "(", MaxLexemTextLen);
            el.value = 0.0;
            el.position = pos;
            AddLexem(&list, el);
            pos++;
            continue;
        }
        if (ch == ')') {
            Lexem el;
            el.type = LexemCloseParen;
            CopyLexemText(el.text, ")", MaxLexemTextLen);
            el.value = 0.0;
            el.position = pos;
            AddLexem(&list, el);
            pos++;
            continue;
        }
        if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            char opBuf[2];
            opBuf[0] = ch;
            opBuf[1] = '\0';

            Lexem el;
            el.type = LexemOperation;
            CopyLexemText(el.text, opBuf, MaxLexemTextLen);
            el.value = 0.0;
            el.position = pos;
            AddLexem(&list, el);
            pos++;
            continue;
        }
        if (isdigit((unsigned char)ch)) {
            int startPos = pos;
            char numBuf[MaxLexemTextLen];
            int len = 0;
            int hasDot = 0;
            while (expr[pos] != '\0') {
                char cur = expr[pos];
                if (isdigit((unsigned char)cur)) {
                    if (len < MaxLexemTextLen - 1) {
                        numBuf[len] = cur;
                        len++;
                    }
                    pos++;
                }
                else if (cur == '.' && hasDot == 0) {
                    hasDot = 1;
                    if (len < MaxLexemTextLen - 1) {
                        numBuf[len] = cur;
                        len++;
                    }
                    pos++;
                }
                else {
                    break;
                }
            }
            numBuf[len] = '\0';
            Lexem el;
            el.type = LexemNumber;
            CopyLexemText(el.text, numBuf, MaxLexemTextLen);
            el.value = strtod(numBuf, NULL);
            el.position = startPos;
            AddLexem(&list, el);
            continue;
        }
        if (isalpha((unsigned char)ch)) {
            int startPos = pos;
            char nameBuf[MaxLexemTextLen];
            int len = 0;
            while (expr[pos] != '\0') {
                char cur = expr[pos];
                if (isalpha((unsigned char)cur)) {
                    if (len < MaxLexemTextLen - 1) {
                        nameBuf[len] = cur;
                        len++;
                    }
                    pos++;
                }
                else {
                    break;
                }
            }
            nameBuf[len] = '\0';
            Lexem el;
            el.type = LexemPerem;
            CopyLexemText(el.text, nameBuf, MaxLexemTextLen);
            el.value = 0.0;
            el.position = startPos;
            AddLexem(&list, el);
            continue;
        }
        char errBuf[2];
        errBuf[0] = ch;
        errBuf[1] = '\0';
        Lexem errEl;
        errEl.type = LexemError;
        CopyLexemText(errEl.text, errBuf, MaxLexemTextLen);
        errEl.value = 0.0;
        errEl.position = pos;
        AddLexem(&list, errEl);
        pos++;
    }
    return list;
}

int IsUnaryMinus(const LexemList* list, int idx) {
    if (list->data[idx].type != LexemOperation) {
        return 0;
    }
    if (strcmp(list->data[idx].text, "-") != 0) {
        return 0;
    }
    if (idx == 0) {
        return 1;
    }
    if (list->data[idx - 1].type == LexemOpenParen) {
        return 1;
    }
    return 0;
}

CheckResult CheckLexems(const LexemList* list) {
    CheckResult res;
    res.isValid = 1;
    res.errorPos = -1;
    CopyLexemText(res.message, "OK", MaxErrorLen);
    if (list->count == 0) {
        res.isValid = 0;
        res.errorPos = 0;
        CopyLexemText(res.message, "Empty expression", MaxErrorLen);
        return res;
    }
    MyStack<int> parenStack(MaxStackSize);
    parenStack.ClearStack();
    for (int i = 0; i < list->count; i++) {
        Lexem cur = list->data[i];
        if (cur.type == LexemError) {
            res.isValid = 0;
            res.errorPos = cur.position;
            CopyLexemText(res.message, "Invalid symbol", MaxErrorLen);
            return res;
        }
        if (cur.type == LexemOpenParen) {
            parenStack.Push(cur.position);
        }
        else if (cur.type == LexemCloseParen) {
            if (parenStack.IsEmpty()) {
                res.isValid = 0;
                res.errorPos = cur.position;
                CopyLexemText(res.message, "Unexpected closing parenthesis", MaxErrorLen);
                return res;
            }
            parenStack.Pop();
        }
    }
    if (!parenStack.IsEmpty()) {
        res.isValid = 0;
        res.errorPos = parenStack.Pop();
        CopyLexemText(res.message, "Unclosed opening parenthesis", MaxErrorLen);
        return res;
    }
    for (int i = 0; i < list->count; i++) {
        Lexem cur = list->data[i];
        if (i == 0) {
            if (cur.type == LexemCloseParen) {
                res.isValid = 0;
                res.errorPos = cur.position;
                CopyLexemText(res.message, "Expression cannot start with ')'", MaxErrorLen);
                return res;
            }
            if (cur.type == LexemOperation && !IsUnaryMinus(list, i)) {
                res.isValid = 0;
                res.errorPos = cur.position;
                CopyLexemText(res.message, "Invalid binary operator at start", MaxErrorLen);
                return res;
            }
        }
        if (i == list->count - 1) {
            if (cur.type == LexemOperation || cur.type == LexemOpenParen) {
                res.isValid = 0;
                res.errorPos = cur.position;
                CopyLexemText(res.message, "Expression ends unexpectedly", MaxErrorLen);
                return res;
            }
        }
        if (i + 1 < list->count) {
            Lexem next = list->data[i + 1];
            int curIsOperand = (cur.type == LexemNumber || cur.type == LexemPerem || cur.type == LexemCloseParen);
            int nextIsOperand = (next.type == LexemNumber || next.type == LexemPerem || next.type == LexemOpenParen);
            if (curIsOperand && nextIsOperand) {
                res.isValid = 0;
                res.errorPos = next.position;
                CopyLexemText(res.message, "Missing operator", MaxErrorLen);
                return res;
            }
            if (cur.type == LexemOpenParen && next.type == LexemCloseParen) {
                res.isValid = 0;
                res.errorPos = next.position;
                CopyLexemText(res.message, "Empty parentheses", MaxErrorLen);
                return res;
            }
            if (cur.type == LexemOpenParen && next.type == LexemOperation && !IsUnaryMinus(list, i + 1)) {
                res.isValid = 0;
                res.errorPos = next.position;
                CopyLexemText(res.message, "Operator after '('", MaxErrorLen);
                return res;
            }
            if (cur.type == LexemOperation && next.type == LexemCloseParen) {
                res.isValid = 0;
                res.errorPos = next.position;
                CopyLexemText(res.message, "Closing parenthesis after operator", MaxErrorLen);
                return res;
            }
            if (cur.type == LexemOperation && next.type == LexemOperation && !IsUnaryMinus(list, i + 1)) {
                res.isValid = 0;
                res.errorPos = next.position;
                CopyLexemText(res.message, "Two operators in a row", MaxErrorLen);
                return res;
            }
        }
    }
    return res;
}

class TPostfix {
private:
    LexemList postfix;
    int GetPriority(const char* op) {
        if (strcmp(op, "u-") == 0) {
            return 3;
        }
        if (strcmp(op, "*") == 0 || strcmp(op, "/") == 0) {
            return 2;
        }
        if (strcmp(op, "+") == 0 || strcmp(op, "-") == 0) {
            return 1;
        }
        return 0;
    }
    double FindPeremValue(const char* name, const PeremValue* vars, int varCount) {
        for (int i = 0; i < varCount; i++) {
            if (strcmp(vars[i].name, name) == 0) {
                return vars[i].value;
            }
        }
        throw std::runtime_error("Unknown variable");
    }
public:
    TPostfix() {
        postfix.data = NULL;
        postfix.count = 0;
        postfix.capacity = 0;
    }
    TPostfix(const TPostfix&) = delete;

    TPostfix& operator=(const TPostfix&) = delete;

    ~TPostfix() {
        free(postfix.data);
        postfix.data = NULL;
        postfix.count = 0;
        postfix.capacity = 0;
    }

    void ToPostfix(const LexemList* infix) {
        free(postfix.data);
        postfix.data = NULL;
        postfix.count = 0;
        postfix.capacity = 0;
        MyStack<Lexem> opStack(MaxStackSize);
        opStack.ClearStack();
        for (int i = 0; i < infix->count; i++) {
            Lexem cur = infix->data[i];
            if (cur.type == LexemNumber || cur.type == LexemPerem) {
                AddLexem(&postfix, cur);
            }
            else if (cur.type == LexemOpenParen) {
                opStack.Push(cur);
            }
            else if (cur.type == LexemCloseParen) {
                while (!opStack.IsEmpty() && opStack.TopView().type != LexemOpenParen) {
                    AddLexem(&postfix, opStack.Pop());
                }
                if (!opStack.IsEmpty() && opStack.TopView().type == LexemOpenParen) {
                    opStack.Pop();
                }
            }
            else if (cur.type == LexemOperation) {
                Lexem opEl = cur;
                if (IsUnaryMinus(infix, i)) {
                    CopyLexemText(opEl.text, "u-", MaxLexemTextLen);
                }
                int curPrio = GetPriority(opEl.text);
                while (!opStack.IsEmpty() && opStack.TopView().type == LexemOperation) {
                    int topPrio = GetPriority(opStack.TopView().text);
                    if (topPrio >= curPrio) {
                        AddLexem(&postfix, opStack.Pop());
                    }
                    else {
                        break;
                    }
                }
                opStack.Push(opEl);
            }
        }
        while (!opStack.IsEmpty()) {
            AddLexem(&postfix, opStack.Pop());
        }
    }

    double Calculate(const PeremValue* vars = NULL, int varCount = 0) {
        MyStack<double> valStack(MaxStackSize);
        valStack.ClearStack();
        for (int i = 0; i < postfix.count; i++) {
            Lexem cur = postfix.data[i];
            if (cur.type == LexemNumber) {
                valStack.Push(cur.value);
            }
            else if (cur.type == LexemPerem) {
                double v = FindPeremValue(cur.text, vars, varCount);
                valStack.Push(v);
            }
            else if (cur.type == LexemOperation) {
                if (strcmp(cur.text, "u-") == 0) {
                    double a = valStack.Pop();
                    valStack.Push(-a);
                }
                else {
                    double b = valStack.Pop();
                    double a = valStack.Pop();
                    double res = 0.0;

                    if (strcmp(cur.text, "+") == 0) {
                        res = a + b;
                    }
                    else if (strcmp(cur.text, "-") == 0) {
                        res = a - b;
                    }
                    else if (strcmp(cur.text, "*") == 0) {
                        res = a * b;
                    }
                    else if (strcmp(cur.text, "/") == 0) {
                        if (b == 0.0) {
                            throw std::runtime_error("Division by zro");
                        }
                        res = a / b;
                    }
                    valStack.Push(res);
                }
            }
            else {
                throw std::runtime_error("Unexpected lexem type in postfix");
            }
        }
        if (valStack.StackSize() != 1) {
            throw std::runtime_error("Invalid postfix expeerssion");
        }

        return valStack.Pop();
    }

    int GetCount() const {
        return postfix.count;
    }

    Lexem GetLexem(int idx) const {
        if (idx < 0 || idx >= postfix.count) {
            throw std::out_of_range("Postfix index out of range");
        }
        return postfix.data[idx];
    }
};