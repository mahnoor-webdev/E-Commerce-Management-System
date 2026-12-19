#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// Function Template
template <class T>
void show(T value)
{
    cout << value << endl;
}

// Product Class
class Product
{
private:
    int id;
    string name;
    double price;

    static int count;

    friend void showPrice(Product p);
    friend class Admin;

protected:
    int stock;

public:
    static double totalSales;

    // Constructor
    Product(int i, string n, double p, int s)
    {
        id = i;
        name = n;
        price = p;
        stock = s;
        count++;
    }

    // Copy Constructor
    Product(const Product &p)
    {
        id = p.id;
        name = p.name;
        price = p.price;
        stock = p.stock;
    }

    // Public function to check stock
    bool inStock()
    {
        return stock > 0;
    }

    void reduceStock()
    {
        stock--;
    }

    int getId()
    {
        return id;
    }

    double getPrice()
    {
        return price;
    }

    string getName()
    {
        return name;
    }

    virtual void display()
    {
        cout << id << ". " << name
             << " | Price: Rs." << price
             << " | Stock: " << stock << endl;
    }

    static void showCount()
    {
        cout << "Total Products: " << count << endl;
    }

    virtual ~Product()
    {
    }
};

int Product::count = 0;
double Product::totalSales = 0;

// Friend Function
void showPrice(Product p)
{
    cout << "Product Price: Rs."
         << p.price << endl;
}

// Single Inheritance
class Phone : public Product
{
public:
    Phone() : Product(2, "Smart Phone", 45000, 15)
    {
    }

    void display()
    {
        cout << "2. Smart Phone"
             << " | Price: Rs.45000"
             << " | Stock: " << stock << endl;
    }
};

// Multiple Inheritance
class Person
{
protected:
    string name;

public:
    Person(string n)
    {
        name = n;
    }

    virtual void role() = 0;
};

class Loyalty
{
public:
    int points;

    Loyalty()
    {
        points = 100;
    }
};

class Customer : public Person, public Loyalty
{
public:
    Customer(string n) : Person(n)
    {
    }

    void role()
    {
        cout << "Customer Name: " << name << endl;
    }

    string getName()
    {
        return name;
    }
};

// Admin Class
class Admin
{
public:
    void updateStock(Product &p, int amount)
    {
        p.stock += amount;

        cout << "Stock Updated Successfully!" << endl;
    }
};

// Class Template
template <class T>
class Report
{
    T sales;

public:
    Report(T s)
    {
        sales = s;
    }

    void display()
    {
        cout << "Total Sales: Rs."
             << sales << endl;
    }
};

// Cart Class
class Cart
{
public:
    int laptopQty;
    int phoneQty;

    Cart()
    {
        laptopQty = 0;
        phoneQty = 0;
    }

    // Operator Overloading
    void operator+=(Product p)
    {
        if (p.getId() == 1)
            laptopQty++;

        else if (p.getId() == 2)
            phoneQty++;
    }

    void display()
    {
        cout << "\n------- YOUR CART -------\n";

        cout << "Laptop Quantity: "
             << laptopQty << endl;

        cout << "Phone Quantity: "
             << phoneQty << endl;
    }

    bool empty()
    {
        return laptopQty == 0 && phoneQty == 0;
    }

    void clear()
    {
        laptopQty = 0;
        phoneQty = 0;
    }
};

// Main Function
int main()
{
    Product laptop(1, "Laptop", 85000, 10);
    Phone phone;

    Product copyProduct = laptop;

    Admin admin;

    int choice;

    show("WELCOME TO E-COMMERCE SALES & MANAGEMENT SYSTEM");

    do
    {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Admin Dashboard\n";
        cout << "2. Customer Dashboard\n";
        cout << "3. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        // ADMIN LOGIN
        if (choice == 1)
        {
            string username, password;

            cout << "\n------- ADMIN LOGIN -------\n";

            cout << "Enter Username: ";
            getline(cin, username);

            cout << "Enter Password: ";
            getline(cin, password);

            if (username == "admin" && password == "1234")
            {
                int option;

                do
                {
                    cout << "\n======= ADMIN DASHBOARD =======\n";
                    cout << "1. View Products\n";
                    cout << "2. Update Laptop Stock\n";
                    cout << "3. Update Phone Stock\n";
                    cout << "4. Sales Report\n";
                    cout << "5. Total Products\n";
                    cout << "6. Logout\n";

                    cout << "Enter Choice: ";
                    cin >> option;

                    if (option == 1)
                    {
                        laptop.display();

                        Product *ptr = &phone;
                        ptr->display();
                    }

                    else if (option == 2)
                    {
                        int amount;

                        cout << "Enter Stock to Add: ";
                        cin >> amount;

                        if (amount > 0)
                            admin.updateStock(laptop, amount);
                        else
                            cout << "Invalid Quantity!\n";
                    }

                    else if (option == 3)
                    {
                        int amount;

                        cout << "Enter Stock to Add: ";
                        cin >> amount;

                        if (amount > 0)
                            admin.updateStock(phone, amount);
                        else
                            cout << "Invalid Quantity!\n";
                    }

                    else if (option == 4)
                    {
                        Report<double> r(Product::totalSales);
                        r.display();
                    }

                    else if (option == 5)
                    {
                        Product::showCount();
                    }

                } while (option != 6);
            }

            else
            {
                cout << "\nInvalid Username or Password!\n";
            }
        }

        // CUSTOMER DASHBOARD
        else if (choice == 2)
        {
            string customerName;

            cout << "\nEnter Your Name: ";
            getline(cin, customerName);

            if (customerName.empty())
            {
                cout << "Name cannot be empty!\n";
                continue;
            }

            Customer customer(customerName);
            customer.role();

            Cart cart;

            int option;

            do
            {
                cout << "\n======= CUSTOMER DASHBOARD =======\n";
                cout << "1. Browse Products\n";
                cout << "2. Add Laptop to Cart\n";
                cout << "3. Add Phone to Cart\n";
                cout << "4. View Cart\n";
                cout << "5. Checkout & Generate Invoice\n";
                cout << "6. Back to Main Menu\n";

                cout << "Enter Choice: ";
                cin >> option;

                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                if (option == 1)
                {
                    cout << "\n------- AVAILABLE PRODUCTS -------\n";

                    laptop.display();

                    Product *ptr = &phone;
                    ptr->display();

                    showPrice(laptop);
                }

                else if (option == 2)
                {
                    if (laptop.inStock())
                    {
                        cart += laptop;
                        laptop.reduceStock();

                        cout << "Laptop Added to Cart!\n";
                    }
                    else
                    {
                        cout << "Laptop is Out of Stock!\n";
                    }
                }

                else if (option == 3)
                {
                    if (phone.inStock())
                    {
                        cart += phone;
                        phone.reduceStock();

                        cout << "Phone Added to Cart!\n";
                    }
                    else
                    {
                        cout << "Phone is Out of Stock!\n";
                    }
                }

                else if (option == 4)
                {
                    cart.display();
                }

                else if (option == 5)
                {
                    if (cart.empty())
                    {
                        cout << "Your Cart is Empty!\n";
                    }

                    else
                    {
                        string address;

                        double subtotal =
                            cart.laptopQty * laptop.getPrice()
                            +
                            cart.phoneQty * phone.getPrice();

                        double discount = 0;

                        if (subtotal >= 50000)
                            discount = subtotal * 0.10;

                        double shipping = 250;

                        double total =
                            subtotal - discount + shipping;

                        cout << "\nEnter Shipping Address: ";
                        getline(cin, address);

                        static int orderNo = 1001;

                        cout << fixed << setprecision(2);

                        cout << "\n====================================\n";
                        cout << "          CUSTOMER INVOICE          \n";
                        cout << "====================================\n";

                        cout << "Order Number: " << orderNo << endl;

                        cout << "Customer Name: "
                             << customer.getName() << endl;

                        cout << "\n---------- ORDER DETAILS ----------\n";

                        if (cart.laptopQty > 0)
                        {
                            cout << "Laptop x "
                                 << cart.laptopQty
                                 << " = Rs."
                                 << cart.laptopQty * laptop.getPrice()
                                 << endl;
                        }

                        if (cart.phoneQty > 0)
                        {
                            cout << "Smart Phone x "
                                 << cart.phoneQty
                                 << " = Rs."
                                 << cart.phoneQty * phone.getPrice()
                                 << endl;
                        }

                        cout << "------------------------------------\n";

                        cout << "Subtotal: Rs."
                             << subtotal << endl;

                        cout << "Discount: Rs."
                             << discount << endl;

                        cout << "Shipping Charges: Rs."
                             << shipping << endl;

                        cout << "Total Amount: Rs."
                             << total << endl;

                        cout << "\n---------- SHIPPING DETAILS ----------\n";

                        cout << "Delivery Address: "
                             << address << endl;

                        cout << "Shipping Method: Standard Delivery\n";

                        cout << "Estimated Delivery: 3-5 Working Days\n";

                        cout << "Order Status: Confirmed\n";

                        cout << "====================================\n";
                        cout << "       THANK YOU FOR SHOPPING!       \n";
                        cout << "====================================\n";

                        Product::totalSales += total;

                        orderNo++;

                        cart.clear();
                    }
                }

            } while (option != 6);
        }

        else if (choice == 3)
        {
            cout << "\nThank You For Shopping With Us!\n";
        }

        else
        {
            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 3);

    return 0;
}
