#include <bits/stdc++.h>
using namespace std;

The Builder pattern separates the construction of a complex object from its representation.This allows the same construction process to create different representations of the object.The Builder pattern is useful when you want to create an object that
    requires multiple
steps to construct, and you want to be able to create different representations of the object using the same construction process.like optinal fields while making http request.

                        // But as the number of fields grows, this approach becomes hard to manage, error-prone, and violates the Single Responsibility Principle — mixing construction logic with business logic.
                        // This class is doing:
                        //  Storing request data
                        //  Validating inputs
                        //  Applying defaults
                        //  Sending request

                        It has five components : -

                                                 1. Product : The complex object that is being built.
                                                              // the actual http request
                                                              // storres data , doesn't know how it was built
                                                              class HttpRequest
{
public:
    string method;
    string url;
    string body;

    void print()
    {
        cout << method << " " << url << endl;
        cout << "Body: " << body << endl;
    }
}

2. Builder : An interface that defines the steps to build the product.
             // an abstract interface that defines the steps to build the product

             class HttpRequestBuilder
{
public:
    virtual void setMethod(const string &method) = 0;
    virtual void setUrl(const string &url) = 0;
    virtual void setBody(const string &body) = 0;
    virtual HttpRequest *getResult() = 0;
    }
    
3. Concrete Builder: A class that implements the Builder interface and provides specific implementations for the steps to build the product.

    class ConcreteHttpRequestBuilder : public HttpRequestBuilder
    {
    private:
        HttpRequest *request;

    public:
        ConcreteHttpRequestBuilder()
        {
            request = new HttpRequest();
        }
        void setMethod(const string &method) override
        {
            request->method = method;
        }
        void setUrl(const string &url) override
        {
            request->url = url;
        }
        void setBody(const string &body) override
        {
            request->body = body;
        }
        HttpRequest *getResult() override
        {
            return request;
        }
    } 
    //getResult return the final product after building it step by step using the builder interface.
    
4. Director: A class that constructs the product using the Builder interface. It is responsible for managing the construction process and ensuring that the steps are executed in the correct order.
//Director controls order of building.
//but in real, director is rarely used 
//instead of director, client can directly use builder to construct the product according to their own configuration.
//

    class HttpRequestDirector
    {
    private:
        HttpRequestBuilder *builder;

    public:
        HttpRequestDirector(HttpRequestBuilder *builder) : builder(builder) {}
        void construct()
        {
            builder->setMethod("POST");
            builder->setUrl("https://example.com/api");
            builder->setBody("{\"key\": \"value\"}");
        }
    }

5. Client: The client code that uses the Director to construct the product. The client is responsible for creating the Builder and Director objects and invoking the construction process.

    int main()
    {
        ConcreteHttpRequestBuilder *builder = new ConcreteHttpRequestBuilder();
        HttpRequestDirector *director = new HttpRequestDirector(builder);
        director->construct();
        HttpRequest *request = builder->getResult();
        request->print();

        delete builder;
        delete director;
        delete request;

        return 0;
    }

    // int main() {
    //     HttpRequest request = HttpRequestBuilder()
    //         .setMethod("POST")   return *this to allow chaining of method calls
    //         .setUrl("/users")
    //         .setBody("Hello")
    //         .build();

    //     request.print();
    //     return 0;
    // }
