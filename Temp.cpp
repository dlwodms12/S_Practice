#include <iostream>

using namespace std;

class IOperation {
public:
    // 가상 소멸자
    virtual ~IOperation() {};

    // 순수 가상 함수 선언
    virtual double operate(double x, double y) = 0; // 인터페이스
};

// Add 클래스
class Add : public IOperation {
public:
    double operate(double x, double y) override;
};

// 부모 클래스에 있는 순수 가상 함수 구현
double Add::operate(double x, double y) {
    return x + y;
}

// Sub 클래스
class Sub : public IOperation {
public:
    double operate(double x, double y) override;
};

// Sub 구현
double Sub::operate(double x, double y) {
    return x - y;
}

// Mul 클래스
class Mul : public IOperation {
public:
    double operate(double x, double y) override;
};

// Mul 구현
double Mul::operate(double x, double y) {
    return x * y;
}

// Div 클래스
class Div : public IOperation {
public:
    double operate(double x, double y) override;
};

// Div 구현
double Div::operate(double x, double y) {
    if (y == 0) {
        throw "0으로 나눌 수 없습니다.";
    }

    return x / y;
}

// 입력 함수
double inputNumber() {
    double input_number;

    while (true) {
        std::cout << "숫자를 입력해주세요. : ";
        cin >> input_number;
        std::cout << endl;

        if (cin.fail()) {
            cout << "다시 입력해주세요." << endl;
            cin.clear();                  // 버퍼 비움
            cin.ignore(1000, '\n');       // 잘못된 입력 제거
        }
        else {
            if (cin.peek() != '\n') {     // 숫자 뒤에 다른 문자가 있음
                cout << "숫자만 입력해주세요." << endl << endl;
                cin.ignore(1000, '\n');
            }
            else {
                cin.ignore(1000, '\n');   // 엔터까지 제거
                return input_number;
            }
        }
    }
}

int main() {

    double f_num;
    double s_num;
    char oper;
    IOperation* op = nullptr;
    int check;

    do {
        f_num = inputNumber();

        std::cout << "원하는 연산을 입력해주세요. : ";
        cin >> oper;
        cout << endl;

        s_num = inputNumber();

        try {
            // 입력받은 연산자에 맞는 객체 생성 후 업캐스팅
            switch (oper) {
            case '+':
                op = new Add();
                break;

            case '-':
                op = new Sub();
                break;

            case '*':
                op = new Mul();
                break;

            case '/':
                op = new Div();
                break;

            default:
                throw "잘못된 연산자입니다.";
            }

            double result = op->operate(f_num, s_num);

            std::cout << "연산 결과는 : " << result << endl << endl;
            std::cout << "종료하시려면 0, 계속하시려면 1을 입력해주세요. : ";
            cin >> check;

            delete op;
            op = nullptr;
        }
        catch (const char* msg) {
            std::cout << msg << endl << endl;
            std::cout << "종료하시려면 0, 계속하시려면 1을 입력해주세요. : ";
            cin >> check;

            delete op;
            op = nullptr;
        }

        cout << endl;

    } while (check == 1);

    return 0;
}