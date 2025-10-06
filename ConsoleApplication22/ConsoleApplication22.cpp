#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Flight {
    int flightNumber;          
    string destination;        
    string departureTime;      
    string aircraftType;       

    void print() const {
        cout << "Рейс №: " << flightNumber << endl;
        cout << "Пункт назначения: " << destination << endl;
        cout << "Время отправления: " << departureTime << endl;
        cout << "Тип самолёта: " << aircraftType << endl;
        cout << "--------------------------" << endl;
    }

    void writeToFile(ofstream& ofs) const {
        ofs << flightNumber << endl;
        ofs << destination << endl;
        ofs << departureTime << endl;
        ofs << aircraftType << endl;
    }

    void readFromFile(ifstream& ifs) {
        ifs >> flightNumber;
        ifs.ignore(); 
        getline(ifs, destination);
        getline(ifs, departureTime);
        getline(ifs, aircraftType);
    }
};
struct ChemicalElement {
    int atomicNumber;        
    string symbol;           
    string name;             
    double atomicWeight;     

    void print() const {
        cout << "№ атома: " << atomicNumber << endl;
        cout << "Символ: " << symbol << endl;
        cout << "Название: " << name << endl;
        cout << "Атомная масса: " << atomicWeight << endl;
        cout << "------------------------" << endl;
    }
    void saveToFile(ofstream& ofs) const {
        ofs << atomicNumber << endl;
        ofs << symbol << endl;
        ofs << name << endl;
        ofs << atomicWeight << endl;
    }
};
struct Complex {
    double real;    
    double imag;    

    void print() const {
        cout << real << " + " << imag << "i" << endl;
    }

    void saveToFile(ofstream& ofs) const {
        ofs << real << " " << imag << endl;
    }

    void readFromFile(ifstream& ifs) {
        ifs >> real >> imag;
    }
};

Complex add(const Complex& a, const Complex& b) {
    return { a.real + b.real, a.imag + b.imag };
}

Complex subtract(const Complex& a, const Complex& b) {
    return { a.real - b.real, a.imag - b.imag };
}

Complex multiply(const Complex& a, const Complex& b) {
    return {
        a.real * b.real - a.imag * b.imag,
        a.real * b.imag + a.imag * b.real
    };
}

Complex divide(const Complex& a, const Complex& b) {
    double denominator = b.real * b.real + b.imag * b.imag;
    return {
        (a.real * b.real + a.imag * b.imag) / denominator,
        (a.imag * b.real - a.real * b.imag) / denominator
    };
}
struct storage
{
    struct Detail {
        string name;
        int quantity;
        double cost;

        void print() const {
            cout << "Название: " << name << ", Количество: " << quantity << ", Стоимость за одну: " << cost << endl;
        }

        void save(ofstream& ofs) const {
            ofs << name << '\n' << quantity << '\n' << cost << '\n';
        }

        void load(ifstream& ifs) {
            getline(ifs, name);
            ifs >> quantity;
            ifs >> cost;
            ifs.ignore();
        }
    };
    void fillFile(const string& filename) {
        ofstream ofs(filename);
        if (!ofs) {
            cerr << "Ошибка при открытии файла для записи.\n";
            return;
        }
        int n;
        cout << "Введите количество записей: ";
        cin >> n;
        cin.ignore(); 

        for (int i = 0; i < n; ++i) {
            Detail d;
            cout << "Введите название детали: ";
            getline(cin, d.name);
            cout << "Введите количество: ";
            cin >> d.quantity;
            cout << "Введите стоимость за одну: ";
            cin >> d.cost;
            cin.ignore();

            d.save(ofs);
        }
        ofs.close();
    }

    vector<Detail> loadDetails(const string& filename) {
        vector<Detail> details;
        ifstream ifs(filename);
        if (!ifs) {
            cerr << "Ошибка при открытии файла.\n";
            return details;
        }
        while (ifs.peek() != EOF) {
            Detail d;
            d.load(ifs);
            details.push_back(d);
        }
        ifs.close();
        return details;
    }

    double totalCost(const vector<Detail>& details) {
        double sum = 0;
        for (const auto& d : details) {
            sum += d.quantity * d.cost;
        }
        return sum;
    }

    void findMinMax(const vector<Detail>& details, vector<Detail>& maxDetails, vector<Detail>& minDetails) {
        if (details.empty()) return;

        int maxQty = details[0].quantity;
        int minQty = details[0].quantity;

        for (const auto& d : details) {
            if (d.quantity > maxQty) maxQty = d.quantity;
            if (d.quantity < minQty) minQty = d.quantity;
        }

        for (const auto& d : details) {
            if (d.quantity == maxQty)
                maxDetails.push_back(d);
            if (d.quantity == minQty)
                minDetails.push_back(d);
        }
    }

    void showDetailsByName(const vector<Detail>& details, const string& name) {
        bool found = false;
        for (const auto& d : details) {
            if (d.name == name) {
                d.print();
                found = true;
            }
        }
        if (!found) {
            cout << "Деталь с таким названием не найдена.\n";
        }
    }

    void updateDetails(const string& filename, const string& name, int count) {
        vector<Detail> details = loadDetails(filename);
        bool found = false;

        for (auto it = details.begin(); it != details.end(); ++it) {
            if (it->name == name) {
                if (it->quantity < count) {
                    cout << "Недостаточно деталей на складе.\n";
                    return;
                }
                else {
                    it->quantity -= count;
                    cout << "Обновлено количество детали.\n";
                    if (it->quantity == 0) {
                        details.erase(it);
                    }
                    found = true;
                    break;
                }
            }
        }

        if (!found) {
            cout << "Деталь не найдена.\n";
            return;
        }

        ofstream ofs(filename);
        if (!ofs) {
            cerr << "Ошибка при открытии файла для записи.\n";
            return;
        }
        for (const auto& d : details) {
            d.save(ofs);
        }
        ofs.close();
    }

};
int main() {
    setlocale(LC_ALL,"Ru");

   /* Flight flights[] = {
        {101, "Москва", "10:00", "Airbus A320"},
        {202, "Париж", "12:30", "Boeing 747"},
        {303, "Лондон", "14:45", "Airbus A380"}
    };

    ofstream outFile("flights.txt");
    if (!outFile) {
        cerr << "Не удалось открыть файл для записи!" << endl;
        return 1;
    }

    for (const auto& flight : flights) {
        flight.writeToFile(outFile);
    }
    outFile.close();

    ifstream inFile("flights.txt");
    if (!inFile) {
        cerr << "Не удалось открыть файл для чтения!" << endl;
        return 1;
    }

    cout << "Сведения о рейсах:" << endl;
    cout << "--------------------------" << endl;

    for (int i = 0; i < 3; ++i) {
        Flight flight;
        flight.readFromFile(inFile);
        flight.print();
    }

    inFile.close();*/
    //zadanie 2
    /*const int size = 5;
    ChemicalElement elements[size] = {
        {1, "H", "Водород", 1.008},
        {2, "He", "Гелий", 4.0026},
        {3, "Li", "Литий", 6.94},
        {4, "Be", "Бериллий", 9.0122},
        {6, "C", "Углерод", 12.011}
    };

    for (int i = 0; i < size; i++) {
        elements[i].print();
    }

    ofstream outFile("elements.txt");
    if (!outFile) {
        cerr << "Не удалось открыть файл для записи!" << endl;
        return 1;
    }

    for (int i = 0; i < size; i++) {
        elements[i].saveToFile(outFile);
    }
    outFile.close(); 

    cout << "Данные сохранены в файл elements.txt" << endl;*/
    //zadanie 3
    /*Complex num1, num2, result;
    cout << "Введите первую комплексную величину (в формате: real imag): ";
    cin >> num1.real >> num1.imag;
    cout << "Введите вторую комплексную величину (в формате: real imag): ";
    cin >> num2.real >> num2.imag;

    result = add(num1, num2);
    cout << "Сложение: ";
    result.print();

    result = subtract(num1, num2);
    cout << "Вычитание: ";
    result.print();

    result = multiply(num1, num2);
    cout << "Умножение: ";
    result.print();

    if (num2.real != 0 || num2.imag != 0) {
        result = divide(num1, num2);
        cout << "Деление: ";
        result.print();
    }
    else {
        cout << "Деление на ноль невозможно." << endl;
    }
    ofstream outFile("complex_results.txt");
    if (!outFile) {
        cerr << "Не удалось открыть файл для записи!" << endl;
        return 1;
    }

    outFile << "Первое число: ";
    num1.saveToFile(outFile);
    outFile << "Второе число: ";
    num2.saveToFile(outFile);
    outFile << "Результаты операций:\n";

    Complex temp;
    temp = add(num1, num2);
    outFile << "Сложение: ";
    outFile << temp.real << " + " << temp.imag << "i\n";

    temp = subtract(num1, num2);
    outFile << "Вычитание: ";
    outFile << temp.real << " + " << temp.imag << "i\n";

    temp = multiply(num1, num2);
    outFile << "Умножение: ";
    outFile << temp.real << " + " << temp.imag << "i\n";

    if (num2.real != 0 || num2.imag != 0) {
        temp = divide(num1, num2);
        outFile << "Деление: ";
        outFile << temp.real << " + " << temp.imag << "i\n";
    }
    else {
        outFile << "Деление на ноль невозможно.\n";
    }

    outFile.close();

    cout << "Результаты сохранены в файл complex_results.txt" << endl;*/
    //задание 4
    storage store;
    string filename = "details.txt";

    int choice;

    do {
        cout << "\nМеню:\n";
        cout << "1. Заполнить файл информацией о деталях\n";
        cout << "2. Вычислить общую стоимость деталей\n";
        cout << "3. Найти детали с наибольшим и наименьшим количеством\n";
        cout << "4. Вывести информацию о деталях по названию\n";
        cout << "5. Списать определенное количество деталей со склада\n";
        cout << "0. Выйти\n";
        cout << "Введите ваш выбор: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
        case 1:
            store.fillFile(filename);
            break;
        case 2: {
            vector<storage::Detail> details = store.loadDetails(filename);
            double total = store.totalCost(details);
            cout << "Общая стоимость всех деталей: " << total << endl;
            break;
        }
        case 3: {
            vector<storage::Detail> details = store.loadDetails(filename);
            vector<storage::Detail> maxDetails, minDetails;
            store.findMinMax(details, maxDetails, minDetails);
            cout << "Детали в наибольшем количестве:\n";
            for (const auto& d : maxDetails)
                d.print();

            cout << "\nДетали в наименьшем количестве:\n";
            for (const auto& d : minDetails)
                d.print();
            break;
        }
        case 4: {
            string name;
            cout << "Введите название детали: ";
            getline(cin, name);
            vector<storage::Detail> details = store.loadDetails(filename);
            store.showDetailsByName(details, name);
            break;
        }
        case 5: {
            string name;
            int count;
            cout << "Введите название детали: ";
            getline(cin, name);
            cout << "Введите количество для списания: ";
            cin >> count;
            cin.ignore();

            store.updateDetails(filename, name, count);
            break;
        }
        case 0:
            cout << "Выход из программы.\n";
            break;
        default:
            cout << "Некорректный выбор. Попробуйте снова.\n";
        }

    } while (choice != 0);
    return 0;
}