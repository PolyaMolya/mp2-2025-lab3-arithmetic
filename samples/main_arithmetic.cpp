//реализаци€ пользовательского приложени€
#include "arithmetic.h"
#include <cstdio>

int main() {
    char expr[256];
    printf("Expression: ");
    if (fgets(expr, 256, stdin) == NULL) {
        return 1;
    }
    for (int i = 0; expr[i] != '\0'; i++) {
        if (expr[i] == '\n') {
            expr[i] = '\0';
            break;
        }
    }

    LexemList list = SplitToLexems(expr);
    CheckResult check = CheckLexems(&list);

    if (check.isValid == 0) {
        printf("Error at %d: %s\n", check.errorPos, check.message);
        free(list.data);
        return 1;
    }

    PeremValue vars[32];
    int varCount = 0;

    for (int i = 0; i < list.count; i++) {
        if (list.data[i].type == LexemPerem) {
            int found = 0;
            for (int j = 0; j < varCount; j++) {
                if (strcmp(vars[j].name, list.data[i].text) == 0) {
                    found = 1;
                    break;
                }
            }
            if (found == 0) {
                CopyLexemText(vars[varCount].name, list.data[i].text, MaxLexemTextLen);
                printf("%s = ", vars[varCount].name);
                scanf("%lf", &vars[varCount].value);
                varCount++;
            }
        }
    }

    TPostfix post;
    post.ToPostfix(&list);

    printf("OPZ: ");
    for (int i = 0; i < post.GetCount(); i++) {
        printf("%s ", post.GetLexem(i).text);
    }
    printf("\n");

    double res = post.Calculate(vars, varCount);
    printf("Result: %g\n", res);

    free(list.data);
}