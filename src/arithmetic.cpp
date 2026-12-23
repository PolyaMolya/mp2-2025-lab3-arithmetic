// реализация функций и классов для вычисления арифметических выражений
#include "arithmetic.h"

//template <typename T>
//void TPostfix<T>::calculate() {
//	//вычисление постфиксного выражения	
//}
//template <typename T>
//std::istream& operator >> (std::istream& is, TPostfix<T>& obj) {
//	//перегрузка оператора >> для ввода постфиксного выражения
//	is >> obj.human;
//	return is;
//}
//template <typename T>	
//std::ostream& operator << (std::ostream& os, const TPostfix<T>& obj) {
//	//перегрузка оператора << для вывода постфиксного выражения
//	os << obj.postfix;
//	return os;
//}
//template <typename T>
//void TPostfix<T>::translate(std::string s) {   //перевод человеческой записи в постфиксную
//	int l = s.length();
//	for (int i = 0; i < l; i++) {
//		if (s[i] == ' ') continue;
//		//if(static_cast<int>(s[i]
//	}
//}
//template <typename T>
//std::vector<std::string> TPostfix<T>::divide_lecsems() {    //разделение на лексемы
//	int l = this->human.length();
//	std::vector<std::string> res;
//	for (int i = 0; i < l; i++) {
//		if (this->human[i] == ' ') continue;
//		//обработка чисел
//		if (static_cast<int>(this->human[i] >= 48 && this->human[i] <= 57)) {  //цифра
//			if (i + 1 < l && static_cast<int>(this->human[i + 1] >= 48 && this->human[i + 1] <= 57)) {  //цифра
//				std::string tmp;
//				tmp += this->human[i];
//				i++;
//				while (i < l && static_cast<int>(this->human[i] >= 48 && this->human[i] <= 57)) { //цифра
//					tmp += this->human[i];
//					i++;
//				}
//				//this->postfix += tmp + ' ';
//				res.push_back(tmp);  //добавление числа в вектор
//			}
//			else {
//				//this->postfix += this->human[i];
//				res.push_back(std::string(1, this->human[i]));
//			}
//
//		}
//		
//		return res;
//	}
//}  