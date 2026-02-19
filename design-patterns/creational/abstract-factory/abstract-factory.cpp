The Abstract Factory Design Pattern is a creational pattern that provides an interface for creating families of related or dependent objects without specifying their concrete classes.
The Abstract Factory Pattern provides an interface for creating families of related or dependent objects without specifying their concrete classes.

1. Abstract Factory: An interface that declares a set of methods for creating abstract products.

    class GUIFactory
{
public:
    virtual Button *createButton() = 0;
    virtual Checkbox *createCheckbox() = 0;
    virtual ~GUIFactory() {}
    }

2. Concrete Factory: A class that implements the Abstract Factory interface and provides specific implementations for creating concrete products.

    class WinFactory : public GUIFactory
    {
    public:
        Button *createButton() override
        {
            return new WinButton();
        }
        Checkbox *createCheckbox() override
        {
            return new WinCheckbox();
        }
    }

3. Abstract Product: An interface that declares a set of methods for a type of product object.

    class Button
    {
    public:
        virtual void paint() = 0;
        virtual ~Button() {}
    } 4. Concrete Product : A class that implements the Abstract Product interface and represents a specific type of product object.class WinButton : public Button
    {
    public:
        void paint() override
        {
            cout << "Rendering a button in Windows style." << endl;
        }
    }

    5. Client : The client code that uses the Abstract Factory to create objects without specifying their concrete classes.class Application
    {
    private:
        Button *button;
        Checkbox *checkbox;

    public:
        Application(GUIFactory *factory)
        {
            button = factory->createButton();
            checkbox = factory->createCheckbox();
        }

        ~Application()
        {
            delete button;
            delete checkbox;
        }

        void renderUI()
        {
            button->paint();
            checkbox->paint();
        }
    };

    int main()
    {
        string os;
        cout << "Enter OS (Windows/Mac): ";
        getline(cin, os);

        GUIFactory *factory = nullptr;

        // Simulated platform detection
        transform(os.begin(), os.end(), os.begin(), ::tolower);
        if (os.find("windows") != string::npos)
        {
            factory = new WindowsFactory();
        }
        else
        {
            factory = new MacOSFactory();
        }

        Application app(factory);
        app.renderUI();

        delete factory;

        return 0;
    }