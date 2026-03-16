#include <iostream>
#include <string>
using namespace std;

// Целевой интерфейс (новый ПК ожидает USB)
class USBPrinter {
public:
    virtual std::string printUSB(const std::string& data, const int& quality) = 0;
};

// Старый принтер с LPT-портом (несовместимый)
class OldLPTPrinter {
public:
    std::string printLPT(const std::string& data) {
        return "Старый принтер печатает по LPT: " + data;
    }
};

class USBScanner
{
public:
    virtual string scanUSB(const int & quality) = 0;
};

class OldLPTScanner
{
public:
    string scanLPT() {
        return "Старый сканер сканирует по LPT";
    }
};

// Адаптер: Оборачивает старый принтер для USB-интерфейса
class LPTToUSBAdapter : public USBPrinter, public USBScanner {
private:
    OldLPTPrinter* oldPrinter;
    OldLPTScanner* oldScaner;
public:
    LPTToUSBAdapter(OldLPTPrinter* p, OldLPTScanner* s) : oldPrinter(p), oldScaner(s) {}
    std::string printUSB(const std::string& data, const int& quality) override {
        // Адаптируем вызов
        return oldPrinter->printLPT(data + " (адаптировано для USB)" + " С качесвтом" + to_string(quality));
    }
    std::string scanUSB(const int& quality) override {
        // Адаптируем вызов
        return (oldScaner->scanLPT() + " (адаптировано для USB)" + " С качесвтом" + to_string(quality));
    }
};

int main() {
    setlocale(0, "");
    OldLPTPrinter oldPrinter;
    OldLPTScanner oldScaner;
    LPTToUSBAdapter* adapter = new LPTToUSBAdapter(&oldPrinter, &oldScaner);
    std::cout << adapter->printUSB("Документ", 320) << std::endl;
    std::cout << adapter->scanUSB(450) << std::endl;
    delete adapter;
    return 0;
}