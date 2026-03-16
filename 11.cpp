#include <iostream>
#include <string>
using namespace std;

// Абстрактные продукты (семейство UI-элементов)
class Button {
public:
    virtual std::string render() = 0;
    virtual std::string interact() = 0;
};

class ScrollBar {
public:
    virtual std::string render() = 0;
};


class CheckBox {    //квадратик с галочкой 
public:
    virtual std::string render() = 0;
};


// Конкретные продукты для Windows
class WinButton : public Button {
public:
    std::string render() override { return "Windows Кнопка"; }
    std::string interact() override { return "Windows кнопка Кнопка"; }
};

class WinScrollBar : public ScrollBar {
public:
    std::string render() override { return "Windows Скроллбар"; }
};


class WinCheckBox : public CheckBox {
public:
    std::string render() override { return "Windows Скроллбар"; }
};


// Конкретные продукты для macOS
class MacButton : public Button {
public:
    std::string render() override { return "macOS Кнопка"; }
};

class MacScrollBar : public ScrollBar {
public:
    std::string render() override { return "macOS Скроллбар"; }
};


class MacCheckBox : public CheckBox {
public:
    std::string render() override { return "macOS Чекбокс"; }
};


// Конкретные продукты для Linux
class LinuxButton : public Button {
public:
    std::string render() override { return "Linux Кнопка"; }
    std::string interact() override { return "Linux кнопка Кнопка"; }
};

class LinuxScrollBar : public ScrollBar {
public:
    std::string render() override { return "Linux Скроллбар"; }
};


class LinuxCheckBox : public CheckBox {
public:
    std::string render() override { return "Linux Чекбокс"; }
};



// Абстрактная фабрика
class UIFactory {
public:
    virtual Button* createButton() = 0;
    virtual ScrollBar* createScrollBar() = 0;
    virtual CheckBox* createCheckBox() = 0;
};

// Конкретные фабрики
class WinFactory : public UIFactory {
public:
    Button* createButton() override { return new WinButton(); }
    ScrollBar* createScrollBar() override { return new WinScrollBar(); }
    CheckBox* createCheckBox() override { return new WinCheckBox(); }
};

class MacFactory : public UIFactory {
public:
    Button* createButton() override { return new MacButton(); }
    ScrollBar* createScrollBar() override { return new MacScrollBar(); }
    CheckBox* createCheckBox() override { return new MacCheckBox(); }
};

class LinuxFactory : public UIFactory {
public:
    Button* createButton() override { return new LinuxButton(); }
    ScrollBar* createScrollBar() override { return new LinuxScrollBar(); }
    CheckBox* createCheckBox() override { return new LinuxCheckBox(); }
};

UIFactory* getFactory()
{
    string factory_user = "";
    cout << "Выберите ОС: win/mac/linux" << endl;
    cin >> factory_user;
    if (factory_user == "win")
    {
        return new WinFactory();
    }
    else if (factory_user == "mac")
    {
        return new MacFactory();
    }
    else if (factory_user == "linux")
    {
        return new LinuxFactory();
    }
    return nullptr;
}

int main() {
    setlocale(0, "");
    // Выбираем фабрику по платформе
    UIFactory* factory = getFactory();
    if (factory != nullptr) {
        Button* btn = factory->createButton();
        ScrollBar* sb = factory->createScrollBar();
        std::cout << btn->render() << " и " << sb->render() << std::endl;  // Вывод: Windows Кнопка и Windows Скроллбар
        cout << btn->interact() << endl;
        delete btn; delete sb; delete factory;
    }
    
    UIFactory* factory2 = getFactory(); 
    if (factory2 != nullptr) {
        Button* btn2 = factory2->createButton();
        ScrollBar* sb2 = factory2->createScrollBar();
        CheckBox* chb2 = factory2->createCheckBox();
        std::cout << btn2->render() << " и " << sb2->render() << " и " << chb2->render() << endl;
        cout << btn2->interact() << endl;
        delete btn2; delete chb2; delete sb2; delete factory2;
    }
    return 0;
}