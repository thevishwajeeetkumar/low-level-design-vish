#include <bits/stdc++.h>
using namespace std;

The Factory Method Design Pattern is a creational pattern that provides an interface for creating objects in a superclass,
but allows subclasses to alter the type of objects that will be created.

1.Product <<interface>>: This is the interface that defines the type of objects that the factory method will create.

    class Notification
{
public:
    virtual void send(const string &message) = 0;
    virtual ~Notification() {}
}

2.Concrete Products : These are the classes that implement the Product interface and represent the specific types of objects that can be created.

                      3.Define an Abstract Creator

                      class NotificationCreator
{
public:
    virtual Notification *createNotification() = 0;

    void send(const string &message)
    {
        Notification *notification = createNotification();
        notification->send(message);
        delete notification;
    }

    virtual ~NotificationCreator() {}
}

4.Concrete Creators : These are the classes that implement the Creator interface and provide specific implementations of the factory method to create different types of products.class EmailNotificationCreator : public NotificationCreator
{
public:
    Notification *createNotification() override
    {
        return new EmailNotification();
    }
}

5.client code that uses the factory method to create objects without specifying the exact class of object that will be created.

    int
    main()
{
    NotificationCreator *creator = new EmailNotificationCreator();
    creator->send("Hello, Factory Method!");
    delete creator;
    return 0;
}