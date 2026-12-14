// реализация пользовательского приложения
#include "arithmetic.h"
int main() {
    string userstr;
    cout <<"Podderzhivaemie operatsii: +, -, /,* and unarniy -"<<'\n'<< "Vvedite vyrazhenie: ";
    getline(cin, userstr);
    try {
        TPostfix p(userstr);
        cout << "Postfix: " << p.getpostfix() << endl;
        for (auto& var : p.get_variables()) {
            double val;
            cout << "Vvedite znachenie " << var.first << ": ";
            cin >> val;
            p.set_variable(var.first, val);
        }
        cout << "Result: " << p.result() << endl;
    }
    catch (const exception& e) {
        cout << e.what() << endl;
    }
}
