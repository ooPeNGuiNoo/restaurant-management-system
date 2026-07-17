//  Group Assignment: Restaurant Management System
//  Description:
//    A console-based system that allows STAFF to manage
//    the menu and orders, and CUSTOMERS to make reservations
//    and place orders using OOP concepts in C++.

#include <iostream>   // cout, cin
#include <string>     // string
#include <iomanip>    // setw, fixed, setprecision
#include <limits>     // numeric_limits
#include <ctime>      // time, localtime, strftime (for real-time date/time)
#include <vector>     // vector
#include <cassert>    // assert
using namespace std;

//  Forward Declarations
class Order;
class Payment;

//  BASE CLASS: MenuItem
//  Represents any item available in the restaurant menu.
class MenuItem {
protected:
    string itemID;    // unique ID: "F1"=Food1, "D1"=Drink1, "E1"=Dessert1
    string itemName;  // name shown on the menu
    double price;     // base price in RM
    string category;  // category label: "Food", "Drink", or "Dessert"

public:
    MenuItem() : itemID(""), itemName("Unknown"), price(0.0), category("General") {}

    MenuItem(const string& id, const string& name, double p, const string& cat)
        : itemID(id), itemName(name), price(p), category(cat) {}

    MenuItem(const MenuItem& other)
        : itemID(other.itemID), itemName(other.itemName),
          price(other.price), category(other.category) {}

    virtual ~MenuItem() {}

    string getItemID()   const { return itemID; }
    string getItemName() const { return itemName; }
    double getPrice()    const { return price; }
    string getCategory() const { return category; }

    void setItemName(const string& name) { itemName = name; }
    void setPrice(double p)              { price = p; }

    // Virtual display function (overridden by derived classes)
    virtual void display() const {
        cout << left
             << setw(6)  << itemID
             << setw(22) << itemName
             << setw(12) << category
             << "RM " << fixed << setprecision(2) << price << "\n";
    }

    // Friend function: display full item details (declared here, defined below)
    friend void displayItemDetail(const MenuItem& item);
};

// Friend function implementation
void displayItemDetail(const MenuItem& item) {
    cout << "  ID       : " << item.itemID   << "\n"
         << "  Name     : " << item.itemName << "\n"
         << "  Category : " << item.category << "\n"
         << "  Price    : RM " << fixed << setprecision(2) << item.price << "\n";
}

//  DERIVED CLASS: Food (from MenuItem)
//  Represents food items such as pasta, nasi goreng, burger.
class Food : public MenuItem {
private:
    string cuisine; // cuisine style, e.g. Western, Asian, Local

public:
    Food() : MenuItem(), cuisine("General") {}

    Food(const string& id, const string& name, double p, const string& cui)
        : MenuItem(id, name, p, "Food"), cuisine(cui) {}

    Food(const Food& other) : MenuItem(other), cuisine(other.cuisine) {}

    ~Food() override {}

    string getCuisine() const { return cuisine; }
    void   setCuisine(const string& c) { cuisine = c; }

    // Override display
    void display() const override {
        cout << left
             << setw(6)  << itemID
             << setw(22) << itemName
             << setw(14) << cuisine
             << "RM " << fixed << setprecision(2) << price << "\n";
    }
};

//  DERIVED CLASS: Drink

//  DERIVED CLASS: Drink (from MenuItem)
//  Represents drinks such as coffee, tea, juice, soft drinks.
//  Stores separate hot and cold prices; price field holds hot price.
class Drink : public MenuItem {
private:
    double hotPrice;   // price (RM) when served hot
    double coldPrice;  // price (RM) when served cold

public:
    Drink() : MenuItem(), hotPrice(0.0), coldPrice(0.0) {}

    // Parameterized constructor (price in base class = hotPrice for reference)
    Drink(const string& id, const string& name, double hp, double cp)
        : MenuItem(id, name, hp, "Drink"), hotPrice(hp), coldPrice(cp) {}

    Drink(const Drink& other)
        : MenuItem(other), hotPrice(other.hotPrice), coldPrice(other.coldPrice) {}

    ~Drink() override {}

    double getHotPrice() const { return hotPrice; }
    double getColdPrice()const { return coldPrice; }
    void   setHotPrice(double hp)     { hotPrice = hp;   price = hp; }
    void   setColdPrice(double cp)    { coldPrice = cp; }

    // Override display: show both hot and cold prices
    void display() const override {
        cout << left
             << setw(6)  << itemID
             << setw(22) << itemName
             << "Hot: RM " << fixed << setprecision(2) << hotPrice
             << "  Cold: RM " << fixed << setprecision(2) << coldPrice << "\n";
    }
};

//  DERIVED CLASS: Dessert (from MenuItem)
//  Represents desserts such as cake, ice cream, pudding.
class Dessert : public MenuItem {
public:
    Dessert() : MenuItem() {}

    Dessert(const string& id, const string& name, double p)
        : MenuItem(id, name, p, "Dessert") {}

    Dessert(const Dessert& other) : MenuItem(other) {}

    ~Dessert() override {}

    // Override display
    void display() const override {
        cout << left
             << setw(6)  << itemID
             << setw(22) << itemName
             << "RM " << fixed << setprecision(2) << price << "\n";
    }
};

//  BASE CLASS: Person
//  Stores general information about a person in the system.
class Person {
protected:
    int    personID;  // unique numeric ID for this person
    string name;      // full name
    string phone;     // contact phone number

public:
    Person() : personID(0), name("Unknown"), phone("N/A") {}

    Person(int id, const string& n, const string& ph)
        : personID(id), name(n), phone(ph) {}

    Person(const Person& other)
        : personID(other.personID), name(other.name), phone(other.phone) {}

    virtual ~Person() {}

    int    getPersonID() const { return personID; }
    string getName()     const { return name; }
    string getPhone()    const { return phone; }

    void setName(const string& n)  { name = n; }
    void setPhone(const string& p) { phone = p; }

    virtual void display() const {
        cout << left << setw(6) << personID << setw(20) << name << setw(15) << phone;
    }
};

//  DERIVED CLASS: Customer (from Person)
//  Represents a customer who can make reservations and place orders.
class Customer : public Person {
private:
    string email; // customer email address

public:
    Customer() : Person(), email("N/A") {}

    Customer(int id, const string& name, const string& phone,
             const string& email)
        : Person(id, name, phone), email(email) {}

    Customer(const Customer& other)
        : Person(other), email(other.email) {}

    ~Customer() override {}

    string getEmail()          const { return email; }
    void   setEmail(const string& e) { email = e; }

    void display() const override {
        Person::display();
        cout << setw(25) << email << "\n";
    }
};

//  DERIVED CLASS: Staff (from Person)
//  Represents restaurant staff who manage menu and reservations.
class Staff : public Person {
private:
    string role;     // job role, e.g. Manager, Cashier
    string password; // login password for authentication

public:
    Staff() : Person(), role("General"), password("1234") {}

    Staff(int id, const string& name, const string& phone,
          const string& role, const string& pw)
        : Person(id, name, phone), role(role), password(pw) {}

    Staff(const Staff& other)
        : Person(other), role(other.role), password(other.password) {}

    ~Staff() override {}

    string getRole() const { return role; }
    bool   authenticate(const string& pw) const { return password == pw; }
    void   setRole(const string& r) { role = r; }

    void display() const override {
        Person::display();
        cout << setw(12) << role << "\n";
    }
};

//  CLASS: Reservation
//  Handles table reservations made by customers.
class Reservation {
private:
    int    reservationID; // unique reservation number
    int    customerID;    // links to the Customer who made this booking
    string customerName;  // name of the customer (stored for quick display)
    string date;          // reservation date in YYYY-MM-DD format
    string time;          // reservation time in HH:MM format
    int    numGuests;     // number of guests attending
    bool   isConfirmed;   // true = Confirmed, false = Cancelled

public:
    Reservation()
        : reservationID(0), customerID(0), customerName("N/A"),
          date("N/A"), time("N/A"), numGuests(0), isConfirmed(false) {}

    Reservation(int rid, int cid, const string& cname,
                const string& d, const string& t, int guests)
        : reservationID(rid), customerID(cid), customerName(cname),
          date(d), time(t), numGuests(guests), isConfirmed(true) {}

    Reservation(const Reservation& other)
        : reservationID(other.reservationID), customerID(other.customerID),
          customerName(other.customerName), date(other.date), time(other.time),
          numGuests(other.numGuests),
          isConfirmed(other.isConfirmed) {}

    ~Reservation() {}

    int    getReservationID() const { return reservationID; }
    int    getCustomerID()    const { return customerID; }
    string getDate()          const { return date; }
    string getTime()          const { return time; }
    int    getNumGuests()     const { return numGuests; }
    bool   getConfirmed()     const { return isConfirmed; }

    void setDate(const string& d) { date = d; }
    void setTime(const string& t) { time = t; }
    void setGuests(int g)         { numGuests = g; }
    void setConfirmed(bool c)     { isConfirmed = c; }

    void display() const {
        cout << left
             << setw(6)  << reservationID
             << setw(20) << customerName
             << setw(12) << date
             << setw(8)  << time
             << setw(8)  << numGuests
             << (isConfirmed ? "Confirmed" : "Cancelled") << "\n";
    }
};

//  CLASS: OrderItem
//  Represents each item in an order with quantity and price.
class OrderItem {
private:
    int    itemID;    // menu item ID (used for reference)
    string itemName;  // name of the ordered item (may include " (H)" or " (C)" suffix for drinks)
    double unitPrice; // price per unit in RM
    int    quantity;  // number of this item ordered
    string remark;     // optional customer/staff remark, e.g. "less spicy"

public:
    OrderItem() : itemID(0), itemName("N/A"), unitPrice(0.0), quantity(0), remark("") {}

    OrderItem(int id, const string& name, double price, int qty, const string& rmk = "")
        : itemID(id), itemName(name), unitPrice(price), quantity(qty), remark(rmk) {}

    OrderItem(const OrderItem& other)
        : itemID(other.itemID), itemName(other.itemName),
          unitPrice(other.unitPrice), quantity(other.quantity), remark(other.remark) {}

    ~OrderItem() {}

    int    getItemID()    const { return itemID; }
    string getItemName()  const { return itemName; }
    double getUnitPrice() const { return unitPrice; }
    int    getQuantity()  const { return quantity; }
    string getRemark()    const { return remark; }
    double getSubtotal()  const { return unitPrice * quantity; }

    void setQuantity(int q) { quantity = q; }

    void display() const {
        cout << left
             << setw(26) << itemName
             << setw(8)  << quantity
             << "RM " << setw(10) << fixed << setprecision(2) << unitPrice
             << "RM " << fixed << setprecision(2) << getSubtotal() << "\n";
        if (!remark.empty())
            cout << "    " << left << setw(40) << ("Remark: " + remark) << "\n";
    }
};

//  CLASS: Order
//  Stores the order placed by a customer.
class Order {
private:
    int       orderID;
    int       reservationID;
    int       customerID;
    string    customerName;
    OrderItem* items;    // dynamic array of OrderItem
    int       itemCount;
    int       capacity;
    string    status;         // order state: "Pending", "Paid", or "Cancelled"
    // --- Payment info saved after payment is processed (for receipt reprinting) ---
    bool      hasPaid;        // true once payment has been processed
    double    paidSubtotal;   // order subtotal before tax/discount
    double    paidTax;        // tax amount (6% SST)
    double    paidDiscount;   // discount rate applied (0.0 = none, 0.1 = 10%)
    double    paidTotal;      // final amount after tax and discount
    string    paidMethod;     // payment method: Cash, Card, or E-Wallet
    string    paidDateTime;   // timestamp of when payment was made
    int       paidReceiptID;  // receipt number for this payment
    string    handledBy;      // who placed/handled this order: "Self-Order" (customer)
                               // or the waiter/staff name who assisted

public:
    Order()
        : orderID(0), reservationID(0), customerID(0), customerName("N/A"),
          items(nullptr), itemCount(0), capacity(10), status("Pending"),
          hasPaid(false), paidSubtotal(0), paidTax(0),
          paidDiscount(0), paidTotal(0), paidMethod(""), paidDateTime(""),
          paidReceiptID(0), handledBy("Self-Order") {
        items = new OrderItem[capacity];
    }

    Order(int oid, int rid, int cid, const string& cname, const string& handler = "Self-Order")
        : orderID(oid), reservationID(rid), customerID(cid), customerName(cname),
          items(nullptr), itemCount(0), capacity(10), status("Pending"),
          hasPaid(false), paidSubtotal(0), paidTax(0),
          paidDiscount(0), paidTotal(0), paidMethod(""), paidDateTime(""),
          paidReceiptID(0), handledBy(handler) {
        items = new OrderItem[capacity];
    }

    Order(const Order& other)
        : orderID(other.orderID), reservationID(other.reservationID),
          customerID(other.customerID), customerName(other.customerName),
          itemCount(other.itemCount), capacity(other.capacity), status(other.status),
          hasPaid(other.hasPaid), paidSubtotal(other.paidSubtotal), paidTax(other.paidTax),
          paidDiscount(other.paidDiscount), paidTotal(other.paidTotal),
          paidMethod(other.paidMethod), paidDateTime(other.paidDateTime),
          paidReceiptID(other.paidReceiptID),
          handledBy(other.handledBy) {
        items = new OrderItem[capacity];
        for (int i = 0; i < itemCount; i++)
            items[i] = other.items[i];
    }

    ~Order() {
        delete[] items; // release dynamic memory
    }

    int    getOrderID()      const { return orderID; }
    int    getReservID()     const { return reservationID; }
    int    getCustomerID()   const { return customerID; }
    string getCustomerName() const { return customerName; }
    string getStatus()       const { return status; }
    int    getItemCount()    const { return itemCount; }

    void setStatus(const string& s) { status = s; }

    bool   getHasPaid()       const { return hasPaid; }
    string getHandledBy()     const { return handledBy; }

    // Store payment summary on the order for later reprinting
    void storePayment(double sub, double tax, double disc, double total,
                      const string& method, const string& dt, int rcptID) {
        hasPaid       = true;
        paidSubtotal  = sub;
        paidTax       = tax;
        paidDiscount  = disc;
        paidTotal     = total;
        paidMethod    = method;
        paidDateTime  = dt;
        paidReceiptID = rcptID;
    }

    void printStoredReceipt() const {
        cout << "\n" << string(55, '*') << "\n";
        cout << "*       RESTORAN SEDAP SELALU                        *\n";
        cout << "*       Jalan Makanan, Johor Bahru, Johor            *\n";
        cout << "*       Tel: 07-1234567                              *\n";
        cout << string(55, '*') << "\n";
        cout << "Receipt #     : " << paidReceiptID  << "\n";
        cout << "Date/Time     : " << paidDateTime   << "\n";
        cout << "Customer      : " << customerName   << "\n";
        cout << "Order #       : " << orderID        << "\n";
        cout << "Reservation # : " << reservationID  << "\n";
        cout << "Handled By    : " << handledBy      << "\n";
        cout << string(55, '-') << "\n";
        displayItems();
        cout << fixed << setprecision(2);
        cout << "  Subtotal   : RM " << paidSubtotal << "\n";
        if (paidDiscount > 0)
            cout << "  Discount   : " << (paidDiscount * 100) << "%  (-RM "
                 << (paidSubtotal * paidDiscount) << ")\n";
        cout << "  Tax (6%)   : RM " << paidTax     << "\n";
        cout << "  Total      : RM " << paidTotal   << "\n";
        cout << "  Method     : "    << paidMethod  << "\n";
        cout << "\n     Thank you for dining with us!\n";
        cout << "     Please come again!\n";
        cout << string(55, '*') << "\n\n";
    }

    // Add item to order. If an item with the same name AND same remark
    // already exists in this order, its quantity is increased instead of
    // adding a new line — so ordering the same item twice shows as one
    // line with the combined quantity (e.g. qty 2) rather than two lines.
    void addItem(const OrderItem& item) {
        for (int i = 0; i < itemCount; i++) {
            if (items[i].getItemName() == item.getItemName() &&
                items[i].getRemark()   == item.getRemark()) {
                items[i].setQuantity(items[i].getQuantity() + item.getQuantity());
                return;
            }
        }
        if (itemCount < capacity)
            items[itemCount++] = item;
        else
            cout << "  [!] Order capacity full!\n";
    }

    // Calculate total
    double getTotal() const {
        double total = 0.0;
        for (int i = 0; i < itemCount; i++)
            total += items[i].getSubtotal();
        return total;
    }

    // Total quantity across all (now-merged) item lines — used for the
    // "Items" column so it still reflects how many items were ordered
    // even after duplicate lines have been combined into one.
    int getTotalQuantity() const {
        int total = 0;
        for (int i = 0; i < itemCount; i++)
            total += items[i].getQuantity();
        return total;
    }

    // Access items
    OrderItem& getItem(int index) { return items[index]; }

    void display() const {
        cout << left
             << setw(6)  << orderID
             << setw(6)  << reservationID
             << setw(20) << customerName
             << setw(10) << getTotalQuantity()
             << "RM " << setw(10) << fixed << setprecision(2) << getTotal()
             << setw(12) << status
             << handledBy << "\n";
    }

    void displayItems() const {
        cout << string(70, '-') << "\n";
        cout << left << setw(26) << "Item"
             << setw(8) << "Qty" << setw(14) << "Unit Price" << "Subtotal\n";
        cout << string(70, '-') << "\n";
        for (int i = 0; i < itemCount; i++)
            items[i].display();
        cout << string(70, '-') << "\n";
        cout << right << setw(54) << "TOTAL: RM "
             << fixed << setprecision(2) << getTotal() << "\n";
    }

    // Payment is a friend class: can access private members of Order
    friend class Payment;
};

//  CLASS: Payment  (friend class of Order)
//  Calculates total payment including tax and discount.
class Payment {
private:
    int    paymentID;     // unique payment record ID
    int    orderID;       // the order this payment is for
    double subtotal;      // total of all items before tax
    double taxRate;       // tax rate applied (0.06 = 6% SST)
    double discountRate;  // discount applied (0.0 – 1.0)
    double totalAmount;   // final payable amount after tax & discount
    string method;        // payment method chosen by customer
    bool   isPaid;        // true once processPayment() is called

public:
    Payment()
        : paymentID(0), orderID(0), subtotal(0.0), taxRate(0.06),
          discountRate(0.0), totalAmount(0.0), method("Cash"), isPaid(false) {}

    // Parameterized constructor — uses Order's private members (friend class)
    Payment(int pid, const Order& order, double discount, const string& payMethod)
        : paymentID(pid), orderID(order.orderID), subtotal(order.getTotal()),
          taxRate(0.06), discountRate(discount), method(payMethod), isPaid(false) {
        // total = subtotal * (1 + tax) * (1 - discount)
        totalAmount = subtotal * (1.0 + taxRate) * (1.0 - discountRate);
    }

    Payment(const Payment& other)
        : paymentID(other.paymentID), orderID(other.orderID), subtotal(other.subtotal),
          taxRate(other.taxRate), discountRate(other.discountRate),
          totalAmount(other.totalAmount), method(other.method), isPaid(other.isPaid) {}

    ~Payment() {}

    int    getPaymentID()   const { return paymentID; }
    int    getOrderID()     const { return orderID; }
    double getSubtotal()    const { return subtotal; }
    double getTotalAmount() const { return totalAmount; }
    bool   getIsPaid()      const { return isPaid; }

    void processPayment() { isPaid = true; }

    void display() const {
        cout << "\n" << string(50, '=') << "\n";
        cout << "          PAYMENT SUMMARY\n";
        cout << string(50, '=') << "\n";
        cout << left << setw(25) << "Payment ID"     << ": " << paymentID << "\n";
        cout << left << setw(25) << "Order ID"       << ": " << orderID   << "\n";
        cout << left << setw(25) << "Subtotal"       << ": RM " << fixed << setprecision(2) << subtotal << "\n";
        cout << left << setw(25) << "Tax (6%)"       << ": RM " << fixed << setprecision(2) << subtotal * taxRate << "\n";
        cout << left << setw(25) << "Discount"       << ": " << (int)(discountRate * 100) << "%\n";
        cout << left << setw(25) << "Total Amount"   << ": RM " << fixed << setprecision(2) << totalAmount << "\n";
        cout << left << setw(25) << "Payment Method" << ": " << method << "\n";
        cout << left << setw(25) << "Status"         << ": " << (isPaid ? "PAID" : "UNPAID") << "\n";
        cout << string(50, '=') << "\n";
    }
};

//  CLASS: Receipt
//  Generates and displays the receipt for an order.
class Receipt {
private:
    int     receiptID;  // unique receipt number
    Order*  orderRef;   // pointer to the Order (arrow operator: orderRef->method())
    Payment payment;    // copy of the Payment details for display
    string  dateTime;   // timestamp when receipt was generated

public:
    Receipt(int rid, Order* ord, const Payment& pay, const string& dt)
        : receiptID(rid), orderRef(ord), payment(pay), dateTime(dt) {}

    // Destructor — orderRef is NOT owned by Receipt, so we do not delete it here
    ~Receipt() {}

    void print() const {
        cout << "\n" << string(55, '*') << "\n";
        cout << "*       RESTORAN SEDAP SELALU                        *\n";
        cout << "*       Jalan Makanan, Johor Bahru, Johor            *\n";
        cout << "*       Tel: 07-1234567                              *\n";
        cout << string(55, '*') << "\n";
        cout << "Receipt #     : " << receiptID                    << "\n";
        cout << "Date/Time     : " << dateTime                     << "\n";
        cout << "Customer      : " << orderRef->getCustomerName()  << "\n";
        cout << "Order #       : " << orderRef->getOrderID()       << "\n";
        cout << "Reservation # : " << (*orderRef).getReservID()    << "\n";
        cout << "Handled By    : " << orderRef->getHandledBy()     << "\n";
        cout << string(55, '-') << "\n";

        orderRef->displayItems(); // arrow operator to call method on pointer

        payment.display();

        cout << "\n     Thank you for dining with us!\n";
        cout << "     Please come again!\n";
        cout << string(55, '*') << "\n\n";
    }
};

//  CLASS: MenuManagement
//  Staff can add, edit, delete, and display menu items.
class MenuManagement {
private:
    Food*    foods;     // dynamic array holding all food items
    Drink*   drinks;    // dynamic array holding all drink items
    Dessert* desserts;  // dynamic array holding all dessert items
    int      foodCount,    drinkCount,    dessertCount; // current number of items in each array
    int      foodCap,      drinkCap,      dessertCap;   // current capacity of each array (doubles when full)
    int      nextFoodID, nextDrinkID, nextDessertID; // auto-incrementing ID counters (F1,F2.. / D1,D2.. / E1,E2..)

    void expandFoods() {
        foodCap *= 2;
        Food* temp = new Food[foodCap];
        for (int i = 0; i < foodCount; i++) temp[i] = foods[i];
        delete[] foods;
        foods = temp;
    }
    void expandDrinks() {
        drinkCap *= 2;
        Drink* temp = new Drink[drinkCap];
        for (int i = 0; i < drinkCount; i++) temp[i] = drinks[i];
        delete[] drinks;
        drinks = temp;
    }
    void expandDesserts() {
        dessertCap *= 2;
        Dessert* temp = new Dessert[dessertCap];
        for (int i = 0; i < dessertCount; i++) temp[i] = desserts[i];
        delete[] desserts;
        desserts = temp;
    }

public:
    MenuManagement()
        : foodCount(0), drinkCount(0), dessertCount(0),
          foodCap(10), drinkCap(10), dessertCap(10),
          nextFoodID(1), nextDrinkID(1), nextDessertID(1) {
        foods    = new Food[foodCap];
        drinks   = new Drink[drinkCap];
        desserts = new Dessert[dessertCap];
    }

    ~MenuManagement() {
        delete[] foods;
        delete[] drinks;
        delete[] desserts;
    }

    // --- ADD ---
    void addFood(const string& name, double price, const string& cuisine, bool silent = false) {
        if (foodCount >= foodCap) expandFoods();
        string id = "F" + to_string(nextFoodID++);
        foods[foodCount++] = Food(id, name, price, cuisine);
        if (!silent) cout << "  [+] Food '" << name << "' added (ID: " << id << ").\n";
    }
    void addDrink(const string& name, double hotPrice, double coldPrice, bool silent = false) {
        // Safety net: Cold price must always be higher than Hot price.
        // (Interactive Add/Edit Drink already enforces this at input time,
        // but this guard protects any other caller — e.g. seeded data —
        // from silently breaking the rule.)
        assert(coldPrice > hotPrice && "Cold price must be higher than Hot price");
        if (drinkCount >= drinkCap) expandDrinks();
        string id = "D" + to_string(nextDrinkID++);
        drinks[drinkCount++] = Drink(id, name, hotPrice, coldPrice);
        if (!silent) cout << "  [+] Drink '" << name << "' added (ID: " << id << ").\n";
    }
    void addDessert(const string& name, double price, bool silent = false) {
        if (dessertCount >= dessertCap) expandDesserts();
        string id = "E" + to_string(nextDessertID++);
        desserts[dessertCount++] = Dessert(id, name, price);
        if (!silent) cout << "  [+] Dessert '" << name << "' added (ID: " << id << ").\n";
    }

    // --- CHECK DUPLICATE NAME ---
    // Converts both names to lowercase before comparing to catch e.g. "Nasi" == "nasi"
    bool nameExists(const string& name) const {
        string lower = name;
        for (char& c : lower) c = tolower(c);
        for (int i = 0; i < foodCount; i++) {
            string n = foods[i].getItemName();
            for (char& c : n) c = tolower(c);
            if (n == lower) return true;
        }
        for (int i = 0; i < drinkCount; i++) {
            string n = drinks[i].getItemName();
            for (char& c : n) c = tolower(c);
            if (n == lower) return true;
        }
        for (int i = 0; i < dessertCount; i++) {
            string n = desserts[i].getItemName();
            for (char& c : n) c = tolower(c);
            if (n == lower) return true;
        }
        return false;
    }

    // --- DISPLAY ---
    void displayAllMenu() const {
        cout << "\n" << string(65, '=') << "\n";
        cout << "                    RESTAURANT MENU\n";
        cout << string(65, '=') << "\n";

        if (foodCount > 0) {
            cout << "\n--- FOOD ---\n";
            cout << left << setw(6) << "ID" << setw(22) << "Name"
                 << setw(14) << "Cuisine" << "Price\n";
            cout << string(55, '-') << "\n";
            for (int i = 0; i < foodCount; i++) foods[i].display();
        }
        if (drinkCount > 0) {
            cout << "\n--- DRINK ---\n";
            cout << left << setw(6) << "ID" << setw(22) << "Name"
                 << "Price (Hot / Cold)\n";
            cout << string(55, '-') << "\n";
            for (int i = 0; i < drinkCount; i++) drinks[i].display();
        }
        if (dessertCount > 0) {
            cout << "\n--- DESSERT ---\n";
            cout << left << setw(6) << "ID" << setw(22) << "Name"
                 << "Price\n";
            cout << string(55, '-') << "\n";
            for (int i = 0; i < dessertCount; i++) desserts[i].display();
        }
        if (foodCount + drinkCount + dessertCount == 0)
            cout << "  (No menu items available)\n";
        cout << "\n";
    }

    // --- FIND by string ID ---
    MenuItem* findItemByID(const string& id) {
        for (int i = 0; i < foodCount;    i++) if (foods[i].getItemID()    == id) return &foods[i];
        for (int i = 0; i < drinkCount;   i++) if (drinks[i].getItemID()   == id) return &drinks[i];
        for (int i = 0; i < dessertCount; i++) if (desserts[i].getItemID() == id) return &desserts[i];
        return nullptr;
    }

    // --- EDIT FOOD ---
    bool editFood(const string& id, const string& newName, double newPrice, const string& newCuisine) {
        for (int i = 0; i < foodCount; i++) {
            if (foods[i].getItemID() == id) {
                foods[i].setItemName(newName);
                foods[i].setPrice(newPrice);
                foods[i].setCuisine(newCuisine);
                return true;
            }
        }
        return false;
    }

    // --- EDIT DRINK ---
    bool editDrink(const string& id, const string& newName, double newHotPrice, double newColdPrice) {
        // Safety net: Cold price must always be higher than Hot price.
        assert(newColdPrice > newHotPrice && "Cold price must be higher than Hot price");
        for (int i = 0; i < drinkCount; i++) {
            if (drinks[i].getItemID() == id) {
                drinks[i].setItemName(newName);
                drinks[i].setHotPrice(newHotPrice);
                drinks[i].setColdPrice(newColdPrice);
                return true;
            }
        }
        return false;
    }

    // --- EDIT DESSERT ---
    bool editDessert(const string& id, const string& newName, double newPrice) {
        for (int i = 0; i < dessertCount; i++) {
            if (desserts[i].getItemID() == id) {
                desserts[i].setItemName(newName);
                desserts[i].setPrice(newPrice);
                return true;
            }
        }
        return false;
    }

    // --- IDENTIFY ITEM TYPE by string ID ---
    string getItemType(const string& id) const {
        for (int i = 0; i < foodCount;    i++) if (foods[i].getItemID()    == id) return "Food";
        for (int i = 0; i < drinkCount;   i++) if (drinks[i].getItemID()   == id) return "Drink";
        for (int i = 0; i < dessertCount; i++) if (desserts[i].getItemID() == id) return "Dessert";
        return "";
    }

    // --- FIND typed pointers ---
    Food*    findFood(const string& id)    { for (int i=0;i<foodCount;   i++) if(foods[i].getItemID()   ==id) return &foods[i];    return nullptr; }
    Drink*   findDrink(const string& id)   { for (int i=0;i<drinkCount;  i++) if(drinks[i].getItemID()  ==id) return &drinks[i];   return nullptr; }
    Dessert* findDessert(const string& id) { for (int i=0;i<dessertCount;i++) if(desserts[i].getItemID()==id) return &desserts[i]; return nullptr; }

    // --- DELETE ---
    bool deleteFoodByID(const string& id) {
        for (int i = 0; i < foodCount; i++) {
            if (foods[i].getItemID() == id) {
                for (int j = i; j < foodCount - 1; j++) foods[j] = foods[j + 1];
                foodCount--;
                return true;
            }
        }
        return false;
    }
    bool deleteDrinkByID(const string& id) {
        for (int i = 0; i < drinkCount; i++) {
            if (drinks[i].getItemID() == id) {
                for (int j = i; j < drinkCount - 1; j++) drinks[j] = drinks[j + 1];
                drinkCount--;
                return true;
            }
        }
        return false;
    }
    bool deleteDessertByID(const string& id) {
        for (int i = 0; i < dessertCount; i++) {
            if (desserts[i].getItemID() == id) {
                for (int j = i; j < dessertCount - 1; j++) desserts[j] = desserts[j + 1];
                dessertCount--;
                return true;
            }
        }
        return false;
    }
    bool deleteItemByID(const string& id) {
        if (deleteFoodByID(id))    return true;
        if (deleteDrinkByID(id))   return true;
        if (deleteDessertByID(id)) return true;
        return false;
    }

    // Get item info by string ID (for order building)
    bool getItemInfo(const string& id, string& outName, double& outPrice) {
        MenuItem* item = findItemByID(id);
        if (!item) return false;
        outName  = item->getItemName();
        outPrice = item->getPrice();
        return true;
    }

    // Get drink info: returns true if item is a Drink, and fills hotPrice/coldPrice
    bool getDrinkInfo(const string& id, string& outName, double& outHotPrice, double& outColdPrice) {
        Drink* d = findDrink(id);
        if (!d) return false;
        outName      = d->getItemName();
        outHotPrice  = d->getHotPrice();
        outColdPrice = d->getColdPrice();
        return true;
    }

    bool hasItems() const {
        return (foodCount + drinkCount + dessertCount) > 0;
    }
};

//  CLASS: ReservationManager
//  Manages all customer reservations.
//  Stores and manages all restaurant reservations.
//  Uses a dynamic array that doubles in size when full.
class ReservationManager {
private:
    Reservation* reservations; // dynamic array
    int          count;
    int          capacity;
    int          nextResID;

public:
    ReservationManager() : count(0), capacity(20), nextResID(1001) {
        reservations = new Reservation[capacity]; // dynamic allocation
    }

    ~ReservationManager() {
        delete[] reservations;
        cout << "[ReservationManager] Destructor: freed reservations array.\n";
    }

    // ADD
    int addReservation(int cid, const string& cname,
                       const string& date, const string& time,
                       int guests) {
        if (count >= capacity) {
            capacity *= 2;
            Reservation* temp = new Reservation[capacity];
            for (int i = 0; i < count; i++) temp[i] = reservations[i];
            delete[] reservations;
            reservations = temp;
        }
        reservations[count++] = Reservation(nextResID, cid, cname, date, time, guests);
        return nextResID++;
    }

    // DISPLAY ALL
    void displayAll() const {
        if (count == 0) { cout << "  No reservations found.\n"; return; }

        // Sort by date (and time) ascending — build a sorted index array
        int* idx = new int[count];
        for (int i = 0; i < count; i++) idx[i] = i;
        // Bubble sort on date string (YYYY-MM-DD lexicographic = chronological)
        for (int i = 0; i < count - 1; i++)
            for (int j = 0; j < count - i - 1; j++) {
                string da = reservations[idx[j]].getDate()     + reservations[idx[j]].getTime();
                string db = reservations[idx[j+1]].getDate()   + reservations[idx[j+1]].getTime();
                if (da > db) { int tmp = idx[j]; idx[j] = idx[j+1]; idx[j+1] = tmp; }
            }

        cout << "\n" << string(75, '=') << "\n";
        cout << "                      ALL RESERVATIONS\n";
        cout << string(65, '=') << "\n";
        cout << left << setw(6) << "RID" << setw(20) << "Customer"
             << setw(12) << "Date" << setw(8) << "Time"
             << setw(8) << "Guests" << "Status\n";
        cout << string(65, '-') << "\n";
        for (int i = 0; i < count; i++) reservations[idx[i]].display();
        cout << "\n";
        delete[] idx;
    }

    // EDIT
    bool editReservation(int rid, const string& date, const string& time, int guests) {
        for (int i = 0; i < count; i++) {
            if (reservations[i].getReservationID() == rid) {
                reservations[i].setDate(date);
                reservations[i].setTime(time);
                reservations[i].setGuests(guests);
                return true;
            }
        }
        return false;
    }

    // CANCEL (soft delete)
    bool cancelReservation(int rid) {
        for (int i = 0; i < count; i++) {
            if (reservations[i].getReservationID() == rid) {
                reservations[i].setConfirmed(false);
                return true;
            }
        }
        return false;
    }

    Reservation* findByID(int rid) {
        for (int i = 0; i < count; i++)
            if (reservations[i].getReservationID() == rid) return &reservations[i];
        return nullptr;
    }

    int getCount() const { return count; }

    // Check if a customer has at least one reservation
    bool customerHasReservation(int cid) const {
        for (int i = 0; i < count; i++)
            if (reservations[i].getCustomerID() == cid) return true;
        return false;
    }

    // Check if a customer has at least one CONFIRMED (non-cancelled) reservation
    bool customerHasConfirmedReservation(int cid) const {
        for (int i = 0; i < count; i++)
            if (reservations[i].getCustomerID() == cid && reservations[i].getConfirmed())
                return true;
        return false;
    }

    // Display only CONFIRMED reservations for a specific customer
    void displayConfirmedByCustomer(int cid) const {
        int matchCount = 0;
        for (int i = 0; i < count; i++)
            if (reservations[i].getCustomerID() == cid && reservations[i].getConfirmed()) matchCount++;

        if (matchCount == 0) { cout << "  No confirmed reservations found.\n"; return; }

        int* idx = new int[matchCount]; int k = 0;
        for (int i = 0; i < count; i++)
            if (reservations[i].getCustomerID() == cid && reservations[i].getConfirmed()) idx[k++] = i;

        for (int i = 0; i < matchCount-1; i++)
            for (int j = 0; j < matchCount-i-1; j++) {
                string da = reservations[idx[j]].getDate() + reservations[idx[j]].getTime();
                string db = reservations[idx[j+1]].getDate() + reservations[idx[j+1]].getTime();
                if (da > db) { int tmp = idx[j]; idx[j] = idx[j+1]; idx[j+1] = tmp; }
            }

        cout << "\n" << string(65, '=') << "\n";
        cout << "      CONFIRMED RESERVATIONS FOR CUSTOMER ID: " << cid << "\n";
        cout << string(65, '=') << "\n";
        cout << left << setw(6) << "RID" << setw(20) << "Customer"
             << setw(12) << "Date" << setw(8) << "Time"
             << setw(8) << "Guests" << "Status\n";
        cout << string(65, '-') << "\n";
        for (int i = 0; i < matchCount; i++) reservations[idx[i]].display();
        cout << "\n";
        delete[] idx;
    }

    // Display reservations for a specific customer ID only (sorted by date/time).
    void displayByCustomer(int cid) const {
        // Count matching reservations first
        int matchCount = 0;
        for (int i = 0; i < count; i++)
            if (reservations[i].getCustomerID() == cid) matchCount++;

        if (matchCount == 0) {
            cout << "  No reservations found for this customer.\n";
            return;
        }

        // Build sorted index of matching records
        int* idx = new int[matchCount];
        int  k   = 0;
        for (int i = 0; i < count; i++)
            if (reservations[i].getCustomerID() == cid) idx[k++] = i;

        // Bubble sort by date+time ascending
        for (int i = 0; i < matchCount - 1; i++)
            for (int j = 0; j < matchCount - i - 1; j++) {
                string da = reservations[idx[j]].getDate()   + reservations[idx[j]].getTime();
                string db = reservations[idx[j+1]].getDate() + reservations[idx[j+1]].getTime();
                if (da > db) { int tmp = idx[j]; idx[j] = idx[j+1]; idx[j+1] = tmp; }
            }

        cout << "\n" << string(65, '=') << "\n";
        cout << "           RESERVATIONS FOR CUSTOMER ID: " << cid << "\n";
        cout << string(65, '=') << "\n";
        cout << left << setw(6) << "RID" << setw(20) << "Customer"
             << setw(12) << "Date" << setw(8) << "Time"
             << setw(8) << "Guests" << "Status\n";
        cout << string(65, '-') << "\n";
        for (int i = 0; i < matchCount; i++) reservations[idx[i]].display();
        cout << "\n";
        delete[] idx;
    }
};

// Forward declarations — these functions are defined later in the file
// but are needed here by OrderManager::processPayment()
string getCurrentDate();      // returns today's date as "YYYY-MM-DD"
string getCurrentTime();      // returns current time as "HH:MM"
string getCurrentDateTime();  // returns "YYYY-MM-DD HH:MM:SS" for receipts

//  CLASS: OrderManager
//  Manages all customer orders using dynamic pointer array.
class OrderManager {
private:
    Order** orders;      // dynamic array of Order pointers (each Order is new'd individually)
    int     count;       // number of orders currently stored
    int     capacity;    // current array capacity (doubles when full)
    int     nextOrderID;    // auto-incrementing order number (starts at 2001)
    int     nextPayID;      // auto-incrementing payment ID
    int     nextReceiptID;  // auto-incrementing receipt number

public:
    OrderManager()
        : count(0), capacity(20), nextOrderID(2001),
          nextPayID(3001), nextReceiptID(4001) {
        orders = new Order*[capacity]; // dynamic allocation of pointer array
    }

    ~OrderManager() {
        for (int i = 0; i < count; i++)
            delete orders[i];   // free each Order object
        delete[] orders;        // free pointer array
    }

    // CREATE new order (dynamic allocation)
    Order* createOrder(int rid, int cid, const string& cname, const string& handler = "Self-Order") {
        if (count >= capacity) {
            capacity *= 2;
            Order** temp = new Order*[capacity];
            for (int i = 0; i < count; i++) temp[i] = orders[i];
            delete[] orders;
            orders = temp;
        }
        Order* newOrder = new Order(nextOrderID++, rid, cid, cname, handler); // dynamic allocation
        orders[count++] = newOrder;
        return newOrder;
    }

    // DISPLAY ALL
    void displayAll() const {
        if (count == 0) { cout << "  No orders found.\n"; return; }
        cout << "\n" << string(80, '=') << "\n";
        cout << "                      ALL ORDERS\n";
        cout << string(80, '=') << "\n";
        cout << left << setw(6) << "OID" << setw(6) << "RID"
             << setw(20) << "Customer" << setw(10) << "Items"
             << setw(14) << "Total" << setw(12) << "Status" << "Handled By\n";
        cout << string(80, '-') << "\n";
        for (int i = 0; i < count; i++)
            orders[i]->display();
        cout << "\n";
    }

    // DISPLAY orders for a specific customer only
    void displayByCustomer(int cid) const {
        bool found = false;
        cout << "\n" << string(80, '=') << "\n";
        cout << "                   YOUR ORDERS\n";
        cout << string(80, '=') << "\n";
        cout << left << setw(6) << "OID" << setw(6) << "RID"
             << setw(20) << "Customer" << setw(10) << "Items"
             << setw(14) << "Total" << setw(12) << "Status" << "Handled By\n";
        cout << string(80, '-') << "\n";
        for (int i = 0; i < count; i++) {
            if (orders[i]->getCustomerID() == cid) {
                orders[i]->display();
                found = true;
            }
        }
        if (!found) cout << "  (No orders found for this customer)\n";
        cout << "\n";
    }

    // FIND by ID
    Order* findByID(int oid) {
        for (int i = 0; i < count; i++)
            if (orders[i]->getOrderID() == oid) return orders[i]; // arrow operator
        return nullptr;
    }

    // FIND an existing unpaid order for a given reservation ID.
    // Used so that placing a new order under a reservation that already
    // has a Pending order merges items into the same order instead of
    // creating a separate one. If the existing order for this reservation
    // is already Paid, this returns nullptr so the caller creates a NEW
    // order ID instead of reopening a paid one.
    Order* findByReservID(int rid) {
        for (int i = 0; i < count; i++)
            if (orders[i]->getReservID() == rid && orders[i]->getStatus() == "Pending")
                return orders[i];
        return nullptr;
    }

    // EDIT status — uses indirection dot operator
    bool editOrderStatus(int oid, const string& status) {
        Order* o = findByID(oid);
        if (!o) return false;
        (*o).setStatus(status); // indirection dot operator
        return true;
    }

    // CHECK if a customer has any unpaid (Pending) orders
    bool hasUnpaidOrders(int cid) const {
        for (int i = 0; i < count; i++)
            if (orders[i]->getCustomerID() == cid && orders[i]->getStatus() == "Pending")
                return true;
        return false;
    }

    // DELETE order
    bool deleteOrder(int oid) {
        for (int i = 0; i < count; i++) {
            if (orders[i]->getOrderID() == oid) {
                delete orders[i]; // free Order object
                for (int j = i; j < count - 1; j++) orders[j] = orders[j + 1];
                count--;
                return true;
            }
        }
        return false;
    }

    // Process payment: create Payment + Receipt, print receipt, mark order as Paid
    // Uses indirection dot operator: (*o).getItemCount()
    // Also demonstrates dynamic allocation: new Payment, new Receipt, then delete
    void processPayment(int oid, double discount, const string& payMethod) {
        Order* o = findByID(oid);
        if (!o) { cout << "  [!] Order not found!\n"; return; }
        if ((*o).getItemCount() == 0) { cout << "  [!] Order has no items!\n"; return; } // indirection dot operator

        Payment* pay  = new Payment(nextPayID++, *o, discount, payMethod);
        pay->processPayment();

        string dt = getCurrentDateTime();
        int rcptID = nextReceiptID++;

        Receipt* rcpt = new Receipt(rcptID, o, *pay, dt);
        rcpt->print();

        double sub  = o->getTotal();
        double tax  = sub * 0.06;
        double tot  = sub * (1.0 + 0.06) * (1.0 - discount);
        (*o).storePayment(sub, tax, discount, tot, payMethod, dt, rcptID);
        (*o).setStatus("Paid");

        delete rcpt;
        delete pay;
    }

    int getCount() const { return count; }
};

//  HELPER FUNCTIONS
//  Utility functions used throughout the program:
//  - printHeader : displays a formatted section title
//  - pause       : waits for user to press Enter
//  - readInt / readDouble / readDoubleRange : validated numeric input
//  - readYesNo   : accepts only y / Y / n / N
//  - readAlphaOnly / readNonEmptyString : validated text input
//  - readMalaysianPhone / readEmail : format-checked contact input
//  - readMenuID  : accepts only F#, D#, E# format
//  - readPrice   : menu price limited to RM 0.50 – RM 100.00
//  - readDate / readTime / readFutureDate / readFutureTime : date/time with real-time validation
//  - getCurrentDate / getCurrentTime / getCurrentDateTime : system clock
void printHeader(const string& title) {
    cout << "\n" << string(55, '=') << "\n";
    cout << "    " << title << "\n";
    cout << "    Today: " << getCurrentDateTime() << "\n";
    cout << string(55, '=') << "\n";
}

void pause() {
    // Show the prompt immediately, then flush any leftover buffer and wait
    cout << "\n  Press ENTER to continue...";
    cout.flush();
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//  INPUT VALIDATION HELPERS
// Read an integer between minVal and maxVal.
// Rejects letters, symbols, and out-of-range values.
// cin.clear() + cin.ignore() flushes bad input from the buffer.
int readInt(const string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

// Read a decimal number >= minVal. Used for prices and discount values.
double readDouble(const string& prompt, double minVal) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Please enter a number >= " << minVal << ".\n";
    }
}

// Read a valid double within [minVal, maxVal]. Keeps prompting on bad input.
double readDoubleRange(const string& prompt, double minVal, double maxVal) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "  [!] Invalid input. Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
    }
}

// Read a voucher code and return the discount rate it applies.
// Pre-set voucher codes (staff-issued to customers):
//   SAVE10 = 10% off,  SAVE20 = 20% off,  SAVE50 = 50% off
// Pressing Enter skips (no discount). Entering 0 returns -1 (signals caller to go back).
double readVoucher(const string& prompt) {
    string val;
    while (true) {
        cout << "  (Enter: SAVE10 / SAVE20 / SAVE50, press ENTER = skip, 0=back)\n" << prompt;
        getline(cin, val);
        for (char& c : val) c = toupper(c);
        if (val == "0")      return -1.0;
        if (val.empty())     { cout << "  [i] No discount applied.\n"; return 0.0; }
        if (val == "SAVE10") { cout << "  [i] SAVE10: 10% discount applied.\n"; return 0.10; }
        if (val == "SAVE20") { cout << "  [i] SAVE20: 20% discount applied.\n"; return 0.20; }
        if (val == "SAVE50") { cout << "  [i] SAVE50: 50% discount applied.\n"; return 0.50; }
        cout << "  [!] Invalid voucher. Use SAVE10, SAVE20, SAVE50, or press ENTER to skip.\n";
    }
}

// Read a menu price within RM 0.50 – RM 100.00.
// Entering 0 returns -1.0 (signals the caller to go back without saving).
// Helper: returns true if the string is a valid price format (must have digit before decimal point).
// Rejects inputs like ".55", ".", "abc". Allows "12", "12.5", "0.50", "100.00".
bool isValidPriceFormat(const string& s) {
    if (s.empty()) return false;
    // Must not start with '.' — requires at least one digit before decimal
    if (s[0] == '.') return false;
    bool hasDot = false;
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] == '.') {
            if (hasDot) return false; // two dots
            hasDot = true;
        } else if (!isdigit(s[i])) {
            return false;
        }
    }
    return true;
}

double readPrice(const string& prompt) {
    string line;
    while (true) {
        cout << prompt << " (RM 0.50 - RM 100.00, 0=back) : ";
        getline(cin, line);
        size_t s = line.find_first_not_of(" \t");
        if (s == string::npos) { cout << "  [!] Input cannot be empty. Enter a valid price.\n"; continue; }
        line = line.substr(s);
        size_t e = line.find_last_not_of(" \t");
        if (e != string::npos) line = line.substr(0, e + 1);
        if (line == "0") return -1.0;
        if (!isValidPriceFormat(line)) {
            cout << "  [!] Invalid format. Enter a valid price (e.g. 12.50, not .55).\n";
            continue;
        }
        try {
            double val = stod(line);
            if (val >= 0.50 && val <= 100.00) return val;
            cout << "  [!] Price must be between RM 0.50 and RM 100.00.\n";
        } catch (...) {
            cout << "  [!] Invalid input. Enter a valid price (e.g. 12.50).\n";
        }
    }
}

// Read a price for editing: shows current value in brackets.
// Pressing Enter keeps the current value; 0 also keeps it; normal price range applies.
double readPriceOrKeep(const string& prompt, double current) {
    while (true) {
        cout << "  (RM 0.50 - RM 100.00, press Enter to keep current value)\n"
             << prompt << " [RM " << fixed << setprecision(2) << current << "] : ";
        string line;
        getline(cin, line);
        size_t s = line.find_first_not_of(" \t");
        if (s == string::npos) return current; // blank Enter → keep
        line = line.substr(s);
        size_t e = line.find_last_not_of(" \t");
        if (e != string::npos) line = line.substr(0, e + 1);
        if (line == "0") return current;        // 0 → keep (back-compatible)
        if (!isValidPriceFormat(line)) {
            cout << "  [!] Invalid format. Enter a valid price (e.g. 12.50, not .55).\n";
            continue;
        }
        try {
            double val = stod(line);
            if (val >= 0.50 && val <= 100.00) return val;
            cout << "  [!] Price must be between RM 0.50 and RM 100.00.\n";
        } catch (...) {
            cout << "  [!] Invalid input. Enter a number or press Enter to keep.\n";
        }
    }
}
// Read a Yes/No answer. Only the exact tokens y, Y, n, N
// are accepted (after trimming surrounding whitespace) — anything else,
// e.g. "yes" or "no", is rejected and re-prompted.
char readYesNo(const string& prompt) {
    string val;
    while (true) {
        cout << prompt;
        getline(cin, val);
        size_t s = val.find_first_not_of(" \t");
        if (s != string::npos) {
            size_t e = val.find_last_not_of(" \t");
            string trimmed = val.substr(s, e - s + 1);
            if (trimmed == "y" || trimmed == "Y") return 'y';
            if (trimmed == "n" || trimmed == "N") return 'n';
        }
        cout << "  [!] Please enter y/Y or n/N.\n";
    }
}

// Read a Hot/Cold choice. Only accepts H/h or C/c (single character, trimmed).
// Returns true for Hot, false for Cold.
bool readHotCold(const string& prompt) {
    string val;
    while (true) {
        cout << prompt;
        getline(cin, val);
        size_t s = val.find_first_not_of(" \t");
        if (s != string::npos) {
            val = val.substr(s);
            size_t e = val.find_last_not_of(" \t");
            if (e != string::npos) val = val.substr(0, e + 1);
        }
        if (val.size() == 1 && (val[0] == 'H' || val[0] == 'h')) return true;
        if (val.size() == 1 && (val[0] == 'C' || val[0] == 'c')) return false;
        cout << "  [!] Invalid input. Please enter H (Hot) or C (Cold) only.\n";
    }
}

string readNonEmptyString(const string& prompt) {
    string val;
    while (true) {
        cout << prompt << " (0=back) : ";
        getline(cin, val);
        if (val == "0") return "";
        size_t start = val.find_first_not_of(" \t");
        if (start != string::npos) {
            val = val.substr(start);
            size_t end = val.find_last_not_of(" \t");
            if (end != string::npos) val = val.substr(0, end + 1);
            if (!val.empty()) return val;
        }
        cout << "  [!] Input cannot be empty. Please try again.\n";
    }
}

// Same as readNonEmptyString(), but pressing Enter keeps the current value.
// Entering 0 still cancels (returns "").
string readNonEmptyStringOrKeep(const string& prompt, const string& current) {
    string val;
    while (true) {
        cout << prompt << " [" << current << "] : ";
        getline(cin, val);
        if (val == "0") return "";
        if (val.empty()) return current;
        size_t start = val.find_first_not_of(" \t");
        if (start != string::npos) {
            val = val.substr(start);
            size_t end = val.find_last_not_of(" \t");
            if (end != string::npos) val = val.substr(0, end + 1);
            if (!val.empty()) return val;
        }
        cout << "  [!] Input cannot be empty. Please try again.\n";
    }
}

string readAlphaOnly(const string& prompt) {
    string val;
    while (true) {
        cout << prompt << " (0=back) : ";
        getline(cin, val);
        if (val == "0") return "";
        size_t start = val.find_first_not_of(" \t");
        if (start == string::npos) {
            cout << "  [!] Input cannot be empty. Please try again.\n";
            continue;
        }
        val = val.substr(start);
        size_t end = val.find_last_not_of(" \t");
        if (end != string::npos) val = val.substr(0, end + 1);
        bool valid = true;
        for (char c : val)
            if (!isalpha(c) && c != ' ') { valid = false; break; }
        if (valid && !val.empty()) return val;
        cout << "  [!] Only letters and spaces allowed (no digits or symbols).\n";
    }
}

// Read a Cuisine choice from a fixed list (e.g. 1=Western, 2=Chinese, ...).
// Returns the cuisine name as a string, or "" if the user chooses to go back.
string readCuisine(const string& prompt = "  Select Cuisine: ") {
    static const vector<string> cuisines = {
        "Local", "Western", "Japanese"
    };
    cout << "\n  --- Cuisine Options ---\n";
    for (size_t i = 0; i < cuisines.size(); i++)
        cout << "  " << (i + 1) << ". " << cuisines[i] << "\n";
    cout << "  0. Back\n";
    int choice = readInt(prompt, 0, static_cast<int>(cuisines.size()));
    if (choice == 0) return "";
    return cuisines[choice - 1];
}

// Same as readCuisine(), but blank/0 keeps the current value.
string readCuisineOrKeep(const string& prompt, const string& current) {
    static const vector<string> cuisines = {
        "Local", "Western", "Japanese"
    };
    cout << "\n  --- Cuisine Options ---\n";
    for (size_t i = 0; i < cuisines.size(); i++)
        cout << "  " << (i + 1) << ". " << cuisines[i] << "\n";
    cout << "   (Press Enter to keep current: " << current << ")\n";
    cout << prompt;
    string line;
    getline(cin, line);
    if (line.empty()) return current;

    // Validate it's a plain integer string
    bool numeric = !line.empty();
    for (char c : line) if (!isdigit(static_cast<unsigned char>(c))) { numeric = false; break; }
    if (!numeric) {
        cout << "  [!] Invalid input. Keeping current value.\n";
        return current;
    }
    int choice = stoi(line);
    if (choice < 1 || choice > static_cast<int>(cuisines.size())) {
        cout << "  [!] Invalid choice. Keeping current value.\n";
        return current;
    }
    return cuisines[choice - 1];
}

// Read a Malaysian phone number in the format 0XX-XXXXXXXX.
// Validates: prefix starts with 0, dash present, suffix is 7-8 digits.
string readMalaysianPhone(const string& prompt) {
    string val;
    while (true) {
        cout << prompt << " (Format: 0XX-XXXXXXXX, e.g. 012-12345678, 0=back) : ";
        getline(cin, val);
        if (val == "0") return "";
        size_t start = val.find_first_not_of(" \t");
        if (start != string::npos) val = val.substr(start);
        if (val.empty()) { cout << "  [!] Input cannot be empty.\n"; continue; }
        size_t dash = val.find('-');
        if (dash != string::npos) {
            string prefix = val.substr(0, dash);
            string suffix = val.substr(dash + 1);
            bool prefixOk = (prefix.size() >= 2 && prefix.size() <= 4 && prefix[0] == '0');
            if (prefixOk) for (char c : prefix) if (!isdigit(c)) { prefixOk = false; break; }
            bool suffixOk = (suffix.size() >= 7 && suffix.size() <= 8);
            if (suffixOk) for (char c : suffix) if (!isdigit(c)) { suffixOk = false; break; }
            if (prefixOk && suffixOk) return val;
        }
        cout << "  [!] Invalid format. Use: 0XX-XXXXXXXX (e.g. 012-12345678).\n";
    }
}

// Read a menu item ID in the format F#, D#, or E# (e.g. F1, D3, E2).
// F = Food group, D = Drink group, E = Dessert group.
// Entering 0 returns "" (signals the caller to go back).
string readMenuID(const string& prompt) {
    string val;
    while (true) {
        cout << prompt << " (F#/D#/E#, e.g. F1, 0=back) : ";
        getline(cin, val);
        if (val == "0") return "";
        if (val.empty()) { cout << "  [!] Input cannot be empty.\n"; continue; }
        size_t start = val.find_first_not_of(" \t");
        if (start != string::npos) val = val.substr(start);
        if (val.size() >= 2) {
            char prefix = toupper(val[0]);
            string numPart = val.substr(1);
            bool numOk = !numPart.empty();
            for (char c : numPart) if (!isdigit(c)) { numOk = false; break; }
            if ((prefix == 'F' || prefix == 'D' || prefix == 'E') && numOk) {
                val[0] = prefix;
                return val;
            }
        }
        cout << "  [!] Invalid ID. Use F# for Food, D# for Drink, E# for Dessert (e.g. F1, D2, E3).\n";
    }
}

// Returns today's date from the system clock as "YYYY-MM-DD".
// Used for date validation and receipt timestamps.
string getCurrentDate() {
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", t);
    return string(buf);
}

// Returns the current time from the system clock as "HH:MM".
// Used to reject past times when booking for today.
string getCurrentTime() {
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    char buf[6];
    strftime(buf, sizeof(buf), "%H:%M", t);
    return string(buf);
}

// Returns the full date and time as "YYYY-MM-DD HH:MM:SS".
// Used to timestamp receipts with the exact moment of payment.
string getCurrentDateTime() {
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", t);
    return string(buf);
}

// Compare date strings "YYYY-MM-DD": returns true if a >= b
bool dateGE(const string& a, const string& b) { return a >= b; }

// Read a reservation date in YYYY-MM-DD format.
// Rules: must be today or future, cannot exceed 2028-12-31, month/day must be valid.
// Entering 0 returns "" (signals the caller to cancel the action).
string readFutureDate(const string& prompt) {
    string today = getCurrentDate();
    string maxDate = "2028-12-31";
    string val;
    while (true) {
        cout << prompt << " (YYYY-MM-DD, today: " << today << ", max: 2028-12-31, 0=back) : ";
        getline(cin, val);
        if (val == "0") return "";
        // Check format: YYYY-MM-DD
        if (val.size() == 10 && val[4] == '-' && val[7] == '-') {
            bool fmtOk = true;
            for (int i = 0; i < 10 && fmtOk; i++)
                if (i != 4 && i != 7 && (val[i] < '0' || val[i] > '9'))
                    fmtOk = false;
            if (fmtOk) {
                int yy = stoi(val.substr(0, 4));
                int mm = stoi(val.substr(5, 2));
                int dd = stoi(val.substr(8, 2));
                // Validate month range
                if (mm < 1 || mm > 12) {
                    cout << "  [!] Invalid month (" << mm << "). Month must be 01-12.\n";
                    continue;
                }
                // Days per month (account for leap year)
                int daysInMonth[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
                if ((yy % 4 == 0 && yy % 100 != 0) || yy % 400 == 0)
                    daysInMonth[2] = 29; // leap year
                if (dd < 1 || dd > daysInMonth[mm]) {
                    cout << "  [!] Invalid day (" << dd << ") for month " << mm << ". Max days: " << daysInMonth[mm] << ".\n";
                    continue;
                }
                if (!dateGE(val, today)) {
                    cout << "  [!] Date must be today or in the future (>= " << today << ").\n";
                    continue;
                }
                if (val > maxDate) {
                    cout << "  [!] Date cannot exceed 2028-12-31.\n";
                    continue;
                }
                return val;
            }
        }
        if (val.empty())
            cout << "  [!] Input cannot be empty. Please use YYYY-MM-DD.\n";
        else
            cout << "  [!] Invalid date format. Please use YYYY-MM-DD (e.g. 2026-07-15).\n";
    }
}

// Read a reservation time in HH:MM format.
// If the chosen date is today, the time must be >= the current system time.
// Opening hours: 10:00 AM – 10:00 PM (last call); times outside this range are rejected.
// Entering 0 returns "" (signals the caller to cancel the action).
string readFutureTime(const string& prompt, const string& chosenDate) {
    const string OPEN_TIME  = "10:00"; // restaurant opens at 10:00 AM
    const string CLOSE_TIME = "22:00"; // last reservation accepted at 10:00 PM
    string today   = getCurrentDate();
    string nowTime = getCurrentTime();
    string val;
    while (true) {
        if (chosenDate == today) {
            cout << prompt << " (HH:MM, hours: " << OPEN_TIME << "-" << CLOSE_TIME
                 << ", now: " << nowTime << ", 0=back) : ";
        } else {
            cout << prompt << " (HH:MM, hours: " << OPEN_TIME << "-" << CLOSE_TIME
                 << ", e.g. 19:30, 0=back) : ";
        }
        getline(cin, val);
        if (val == "0") return "";
        if (val.size() == 5 && val[2] == ':') {
            bool valid = true;
            for (int i = 0; i < 5 && valid; i++)
                if (i != 2 && (val[i] < '0' || val[i] > '9'))
                    valid = false;
            int hh = stoi(val.substr(0, 2));
            int mm = stoi(val.substr(3, 2));
            if (valid && hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59) {
                // Check opening hours
                if (val < OPEN_TIME) {
                    cout << "  [!] Restaurant opens at " << OPEN_TIME << ". Please choose a later time.\n";
                    continue;
                }
                if (val > CLOSE_TIME) {
                    cout << "  [!] Last reservation time is " << CLOSE_TIME << ". Please choose an earlier time.\n";
                    continue;
                }
                // If today, check it's in the future
                if (chosenDate == today && val < nowTime) {
                    cout << "  [!] Time must be in the future (>= " << nowTime << ") for today's date.\n";
                    continue;
                }
                return val;
            }
        }
        if (val.empty())
            cout << "  [!] Input cannot be empty. Please use HH:MM.\n";
        else
            cout << "  [!] Invalid time format. Please use HH:MM (e.g. 19:30).\n";
    }
}

// Read a positive integer for number of guests (must be a whole number, no decimals).
// Only accepts digits; decimals and letters are rejected.
int readGuests(const string& prompt, int minVal, int maxVal) {
    string line;
    while (true) {
        cout << prompt << " (" << minVal << " - " << maxVal << " guests, 0=back) : ";
        getline(cin, line);
        size_t s = line.find_first_not_of(" \t");
        if (s == string::npos) { cout << "  [!] Input cannot be empty.\n"; continue; }
        line = line.substr(s);
        size_t e = line.find_last_not_of(" \t");
        if (e != string::npos) line = line.substr(0, e + 1);
        // Ensure all characters are digits (no decimal point allowed)
        bool allDigits = !line.empty();
        for (char c : line) if (!isdigit(c)) { allDigits = false; break; }
        if (!allDigits) {
            cout << "  [!] Please enter a whole number (no decimals or letters).\n";
            continue;
        }
        int val = stoi(line);
        if (val >= minVal && val <= maxVal) return val;
        cout << "  [!] Number of guests must be between " << minVal << " and " << maxVal << ".\n";
    }
}
// Read a date >= today (old readDate kept for backward compat — now wraps future version)
string readDate(const string& prompt) { return readFutureDate(prompt); }

// Same as readFutureDate(), but pressing Enter keeps the current value.
// Entering 0 still cancels (returns "").
string readFutureDateOrKeep(const string& prompt, const string& current) {
    string today = getCurrentDate();
    string maxDate = "2028-12-31";
    string val;
    while (true) {
        cout << prompt << " (YYYY-MM-DD, today: " << today << ", max: " << maxDate << ", Enter=keep, 0=back) : ";
        getline(cin, val);
        if (val.empty()) return current;
        if (val == "0") return "";
        if (val.size() == 10 && val[4] == '-' && val[7] == '-') {
            bool fmtOk = true;
            for (int i = 0; i < 10 && fmtOk; i++)
                if (i != 4 && i != 7 && (val[i] < '0' || val[i] > '9'))
                    fmtOk = false;
            if (fmtOk) {
                int yy = stoi(val.substr(0, 4));
                int mm = stoi(val.substr(5, 2));
                int dd = stoi(val.substr(8, 2));
                if (mm < 1 || mm > 12) {
                    cout << "  [!] Invalid month (" << mm << "). Month must be 01-12.\n";
                    continue;
                }
                int daysInMonth[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
                if ((yy % 4 == 0 && yy % 100 != 0) || yy % 400 == 0)
                    daysInMonth[2] = 29;
                if (dd < 1 || dd > daysInMonth[mm]) {
                    cout << "  [!] Invalid day (" << dd << ") for month " << mm << ". Max days: " << daysInMonth[mm] << ".\n";
                    continue;
                }
                if (!dateGE(val, today)) {
                    cout << "  [!] Date must be today or in the future (>= " << today << ").\n";
                    continue;
                }
                if (val > maxDate) {
                    cout << "  [!] Date cannot exceed 2028-12-31.\n";
                    continue;
                }
                return val;
            }
        }
        cout << "  [!] Invalid date format. Please use YYYY-MM-DD (e.g. 2026-07-15).\n";
    }
}

// Same as readFutureTime(), but pressing Enter keeps the current value.
// Entering 0 still cancels (returns "").
string readFutureTimeOrKeep(const string& prompt, const string& chosenDate, const string& current) {
    const string OPEN_TIME  = "10:00";
    const string CLOSE_TIME = "22:00";
    string today   = getCurrentDate();
    string nowTime = getCurrentTime();
    string val;
    while (true) {
        cout << prompt << " (HH:MM, hours: " << OPEN_TIME << "-" << CLOSE_TIME << ", Enter=keep, 0=back) : ";
        getline(cin, val);
        if (val.empty()) return current;
        if (val == "0") return "";
        if (val.size() == 5 && val[2] == ':') {
            bool valid = true;
            for (int i = 0; i < 5 && valid; i++)
                if (i != 2 && (val[i] < '0' || val[i] > '9'))
                    valid = false;
            int hh = stoi(val.substr(0, 2));
            int mm = stoi(val.substr(3, 2));
            if (valid && hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59) {
                if (val < OPEN_TIME) {
                    cout << "  [!] Restaurant opens at " << OPEN_TIME << ". Please choose a later time.\n";
                    continue;
                }
                if (val > CLOSE_TIME) {
                    cout << "  [!] Last reservation time is " << CLOSE_TIME << ". Please choose an earlier time.\n";
                    continue;
                }
                if (chosenDate == today && val < nowTime) {
                    cout << "  [!] Time must be in the future (>= " << nowTime << ") for today's date.\n";
                    continue;
                }
                return val;
            }
        }
        cout << "  [!] Invalid time format. Please use HH:MM (e.g. 19:30).\n";
    }
}

// Same as readGuests(), but pressing Enter keeps the current value.
int readGuestsOrKeep(const string& prompt, int minVal, int maxVal, int current) {
    string line;
    while (true) {
        cout << prompt << " (" << minVal << " - " << maxVal << " guests, Enter=keep, 0=back) : ";
        getline(cin, line);
        size_t s = line.find_first_not_of(" \t");
        if (s == string::npos) return current; // blank Enter → keep
        line = line.substr(s);
        size_t e = line.find_last_not_of(" \t");
        if (e != string::npos) line = line.substr(0, e + 1);
        bool allDigits = !line.empty();
        for (char c : line) if (!isdigit(c)) { allDigits = false; break; }
        if (!allDigits) {
            cout << "  [!] Please enter a whole number (no decimals or letters).\n";
            continue;
        }
        int val = stoi(line);
        if (val >= minVal && val <= maxVal) return val;
        cout << "  [!] Number of guests must be between " << minVal << " and " << maxVal << ".\n";
    }
}

string readTime(const string& prompt)  {
    // fallback without date context — just validate format, no future check
    string val;
    while (true) {
        cout << prompt << " (HH:MM, 0=back) : ";
        getline(cin, val);
        if (val == "0") return "";
        if (val.size() == 5 && val[2] == ':') {
            bool valid = true;
            for (int i = 0; i < 5 && valid; i++)
                if (i != 2 && (val[i] < '0' || val[i] > '9'))
                    valid = false;
            int hh = stoi(val.substr(0, 2));
            int mm = stoi(val.substr(3, 2));
            if (valid && hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59)
                return val;
        }
        if (val.empty()) cout << "  [!] Input cannot be empty. Please use HH:MM.\n";
        else             cout << "  [!] Invalid time format. Please use HH:MM (e.g. 19:30).\n";
    }
}

// Read an email address (must contain '@' and '.').
string readEmail(const string& prompt) {
    string val;
    while (true) {
        cout << prompt << " (Format: user@email.com, 0=back) : ";
        getline(cin, val);
        if (val == "0") return "";
        if (val.empty()) { cout << "  [!] Input cannot be empty.\n"; continue; }
        size_t atPos  = val.find('@');
        size_t dotPos = val.rfind('.');
        if (atPos != string::npos && dotPos != string::npos
            && atPos > 0 && dotPos > atPos + 1 && dotPos < val.size() - 1)
            return val;
        cout << "  [!] Invalid email. Please enter a valid email (e.g. user@email.com).\n";
    }
}

// ---- "OrKeep" variants for Edit Customer ----
// Press Enter to keep the current value; otherwise same validation applies.
// Keep-or-update name (letters and spaces only).
string readAlphaOnlyOrKeep(const string& prompt, const string& current) {
    while (true) {
        cout << prompt;
        string val;
        getline(cin, val);
        if (val == "0") return "";          // signal: back / cancel
        if (val.empty()) return current;    // blank Enter → keep
        size_t s = val.find_first_not_of(" \t");
        if (s == string::npos) return current;
        val = val.substr(s);
        size_t e = val.find_last_not_of(" \t");
        if (e != string::npos) val = val.substr(0, e + 1);
        bool valid = !val.empty();
        for (char c : val) if (!isalpha(c) && c != ' ') { valid = false; break; }
        if (valid) return val;
        cout << "  [!] Only letters and spaces allowed.\n";
    }
}

// Keep-or-update Malaysian phone number.
string readMalaysianPhoneOrKeep(const string& prompt, const string& current) {
    while (true) {
        cout << prompt;
        string val;
        getline(cin, val);
        if (val == "0") return "";
        if (val.empty()) return current;
        size_t s = val.find_first_not_of(" \t");
        if (s != string::npos) val = val.substr(s);
        size_t dash = val.find('-');
        if (dash != string::npos) {
            string prefix = val.substr(0, dash);
            string suffix = val.substr(dash + 1);
            bool prefixOk = (prefix.size() >= 2 && prefix.size() <= 4 && prefix[0] == '0');
            if (prefixOk) for (char c : prefix) if (!isdigit(c)) { prefixOk = false; break; }
            bool suffixOk = (suffix.size() >= 7 && suffix.size() <= 8);
            if (suffixOk) for (char c : suffix) if (!isdigit(c)) { suffixOk = false; break; }
            if (prefixOk && suffixOk) return val;
        }
        cout << "  [!] Invalid format. Use: 0XX-XXXXXXXX (e.g. 012-12345678).\n";
    }
}

// Keep-or-update email address.
string readEmailOrKeep(const string& prompt, const string& current) {
    while (true) {
        cout << prompt;
        string val;
        getline(cin, val);
        if (val == "0") return "";
        if (val.empty()) return current;
        size_t atPos  = val.find('@');
        size_t dotPos = val.rfind('.');
        if (atPos != string::npos && dotPos != string::npos
            && atPos > 0 && dotPos > atPos + 1 && dotPos < val.size() - 1)
            return val;
        cout << "  [!] Invalid email. Please enter a valid email (e.g. user@email.com).\n";
    }
}

// Read payment method: must be Cash, Card, or E-Wallet (case-insensitive).
string readPaymentMethod(const string& prompt) {
    (void)prompt;
    while (true) {
        cout << "  Payment Method:\n";
        cout << "    1. Cash\n";
        cout << "    2. Card\n";
        cout << "    3. E-Wallet\n";
        int choice = readInt("  Choose (1-3): ", 1, 3);
        if (choice == 1) return "Cash";
        if (choice == 2) return "Card";
        if (choice == 3) return "E-Wallet";
    }
}

//  SUBMENU: Menu Management  (Staff only)
//  Allows staff to add, edit, delete, and display menu items.
//  Food IDs start with F, Drink IDs with D, Dessert IDs with E.
//  Duplicate names are rejected; prices must be RM 0.50 – RM 100.00.
void menuManagementMenu(MenuManagement& menu) {
    int choice;
    do {
        printHeader("MENU MANAGEMENT");
        cout << "  1. Add Food Item\n";
        cout << "  2. Add Drink Item\n";
        cout << "  3. Add Dessert Item\n";
        cout << "  4. Edit Menu Item\n";
        cout << "  5. Delete Menu Item\n";
        cout << "  6. Display All Menu Items\n";
        cout << "  0. Back\n";
        choice = readInt("\n  Your choice: ", 0, 6);

        if (choice == 1) {
            string name = readNonEmptyString("  Food Name"); if (name.empty()) { pause(); continue; }
            if (menu.nameExists(name)) { cout << "  [!] '" << name << "' already exists.\n"; pause(); continue; }
            string cuisine = readCuisine("  Select Cuisine (number): ");
            if (cuisine.empty()) { pause(); continue; }
            double price = readPrice("  Price (RM)"); if (price < 0) { pause(); continue; }
            menu.addFood(name, price, cuisine);
        } else if (choice == 2) {
            string name = readNonEmptyString("  Drink Name"); if (name.empty()) { pause(); continue; }
            if (menu.nameExists(name)) { cout << "  [!] '" << name << "' already exists.\n"; pause(); continue; }
            double hotP  = readPrice("  Hot Price (RM)"); if (hotP < 0) { pause(); continue; }
            double coldP;
            while (true) {
                coldP = readPrice("  Cold Price (RM)");
                if (coldP < 0) break; // user backed out
                if (coldP <= hotP) {
                    cout << "  [!] Cold Price (RM " << fixed << setprecision(2) << coldP
                         << ") must be higher than Hot Price (RM " << hotP << "). Please try again.\n";
                    continue;
                }
                break;
            }
            if (coldP < 0) { pause(); continue; }
            menu.addDrink(name, hotP, coldP);
        } else if (choice == 3) {
            string name = readNonEmptyString("  Dessert Name"); if (name.empty()) { pause(); continue; }
            if (menu.nameExists(name)) { cout << "  [!] '" << name << "' already exists.\n"; pause(); continue; }
            double price = readPrice("  Price (RM)"); if (price < 0) { pause(); continue; }
            menu.addDessert(name, price);
        } else if (choice == 4) {
            menu.displayAllMenu();
            string id = readMenuID("  Item ID to edit"); if (id.empty()) { pause(); continue; }
            string type = menu.getItemType(id);

            if (type == "Food") {
                Food* f = menu.findFood(id);
                cout << "  Current Name    : " << f->getItemName() << "\n";
                cout << "  Current Cuisine : " << f->getCuisine()  << "\n";
                cout << "  Current Price   : RM " << fixed << setprecision(2) << f->getPrice() << "\n";
                cout << "  (Press Enter to keep current value, 0=back)\n";
                // Allow blank = keep current
                cout << "  New Name    [" << f->getItemName() << "] :"; string newName; getline(cin, newName);
                if (newName.empty()) newName = f->getItemName();
                string newCuisine = readCuisineOrKeep("  Select Cuisine (number): ", f->getCuisine());
                double newPrice = readPriceOrKeep("  New Price  ", f->getPrice());
                menu.editFood(id, newName, newPrice, newCuisine);
                cout << "  [OK] Food item updated.\n";
            } else if (type == "Drink") {
                Drink* d = menu.findDrink(id);
                cout << "  Current Name       : " << d->getItemName() << "\n";
                cout << "  Current Hot Price  : RM " << fixed << setprecision(2) << d->getHotPrice() << "\n";
                cout << "  Current Cold Price : RM " << fixed << setprecision(2) << d->getColdPrice() << "\n";
                cout << "  (Press Enter to keep current value, 0=back)\n";
                string newName;
                while (true) {
                    newName = readNonEmptyStringOrKeep("  New Name", d->getItemName());
                    if (newName.empty()) { pause(); break; } // 0 = cancel whole edit
                    if (newName != d->getItemName() && menu.nameExists(newName)) {
                        cout << "  [!] '" << newName << "' already exists. Please choose another name.\n";
                        continue;
                    }
                    break;
                }
                if (newName.empty()) continue;
                double newHotP  = readPriceOrKeep("  New Hot Price ", d->getHotPrice());
                double newColdP;
                while (true) {
                    newColdP = readPriceOrKeep("  New Cold Price", d->getColdPrice());
                    if (newColdP <= newHotP) {
                        cout << "  [!] Cold Price (RM " << fixed << setprecision(2) << newColdP
                             << ") must be higher than Hot Price (RM " << newHotP << "). Please try again.\n";
                        continue;
                    }
                    break;
                }
                menu.editDrink(id, newName, newHotP, newColdP);
                cout << "  [OK] Drink item updated.\n";
            } else if (type == "Dessert") {
                Dessert* ds = menu.findDessert(id);
                cout << "  Current Name  : " << ds->getItemName() << "\n";
                cout << "  Current Price : RM " << fixed << setprecision(2) << ds->getPrice() << "\n";
                cout << "  (Press Enter to keep current value, 0=back)\n";
                cout << "  New Name [" << ds->getItemName() << "] :"; string newName; getline(cin, newName);
                if (newName.empty()) newName = ds->getItemName();
                double newPrice = readPriceOrKeep("  New Price ", ds->getPrice());
                menu.editDessert(id, newName, newPrice);
                cout << "  [OK] Dessert item updated.\n";
            } else {
                cout << "  [!] Item ID not found.\n";
            }
        } else if (choice == 5) {
            menu.displayAllMenu();
            string id = readMenuID("  Item ID to delete"); if (id.empty()) { pause(); continue; }
            if (menu.deleteItemByID(id))
                cout << "  [OK] Item deleted.\n";
            else
                cout << "  [!] Item ID not found.\n";
        } else if (choice == 6) {
            menu.displayAllMenu();
        }

        if (choice != 0) pause();
    } while (choice != 0);
}

//  CUSTOMER SESSION STATE
//  These two global variables track who is currently signed in.
//  signedInCustID = -1  means no customer is logged in.
//  Both are reset to default when the customer signs out.
int    signedInCustID   = -1; // -1 = nobody signed in; set to customer's ID on sign-in
string signedInCustName = ""; // stores the signed-in customer's name for display

//  STAFF SESSION STATE
//  Staff no longer needs to sign in; this is kept only so
//  existing code paths (e.g. orderMgr.createOrder) still compile.
string signedInStaffName = "Staff";

// Helper: print the current session status on the top of any menu
// Shows the current sign-in status at the top of customer menus.
// Reminds the user who they are logged in as, or tells them to sign in.
void printSessionStatus() {
    if (signedInCustID != -1)
        cout << "  [Signed in as: " << signedInCustName
             << "  (ID: " << signedInCustID << ")]\n";
    else
        cout << "  [No customer signed in]\n";
}

//  FUNCTION: customerSignIn
//  Lets a customer sign into the session by entering their ID.
//  Only one customer can be signed in at a time.
// Allows a customer to sign in by entering their Customer ID.
// Only one customer can be signed in at a time.
void customerSignIn(Customer* customers, int custCount) {
    if (signedInCustID != -1) {
        cout << "\n  [!] A customer is already signed in ("
             << signedInCustName << "). Please sign out first.\n";
        return;
    }

    if (custCount == 0) {
        cout << "  [!] No registered customers found.\n";
        return;
    }

    // Show all registered customers so the user can pick their ID
    cout << "\n  Registered Customers:\n";
    cout << string(40, '-') << "\n";
    cout << left << setw(8) << "ID" << "Name\n";
    cout << string(40, '-') << "\n";
    for (int i = 0; i < custCount; i++)
        cout << "  " << left << setw(6) << customers[i].getPersonID()
             << customers[i].getName() << "\n";
    cout << "\n";

    cout << "  (0 to go back)\n";
    int id = readInt("  Enter your Customer ID: : ", 0, 99999);

    if (id == 0) {
        cout << "  Sign in cancelled.\n";
        return;
    }

    // Find the customer in the array
    bool found = false;
    for (int i = 0; i < custCount; i++) {
        if (customers[i].getPersonID() == id) {
            signedInCustID   = id;
            signedInCustName = customers[i].getName();
            found = true;
            cout << "\n  [OK] Welcome, " << signedInCustName << "!\n";
            cout << "  You are now signed in. Your ID will be used automatically.\n";
            break;
        }
    }
    if (!found)
        cout << "  [!] Customer ID not found. Please try again.\n";
}

//  FUNCTION: customerSignOut
//  Signs out the currently signed-in customer.
// Signs out the currently signed-in customer.
// Resets the session variables so another customer can sign in.
void customerSignOut() {
    if (signedInCustID == -1) {
        cout << "\n  [!] No customer is currently signed in.\n";
        return;
    }
    cout << "\n  [OK] Goodbye, " << signedInCustName << "! You have been signed out.\n";
    signedInCustID   = -1;   // reset to "no one signed in"
    signedInCustName = "";   // clear the stored name
}

//  SUBMENU: Reservation Management
//  isStaff=true  : Staff can book for any customer; selects by Customer ID
//  isStaff=false : Customer must be signed in; bookings linked to their own ID
//  Date validation : must be today or future, max 2028-12-31
//  Time validation : if today's date, time must be >= current system time
//  Staff sees ALL reservations; Customer sees only their own
void reservationMenu(ReservationManager& resMgr, Customer* customers, int custCount, bool isStaff, OrderManager& orderMgr) {
    int choice;
    do {
        printHeader("RESERVATION MANAGEMENT");
        if (!isStaff) printSessionStatus();
        cout << "  1. Make Reservation\n";
        cout << "  2. View All Reservations\n";
        cout << "  3. Edit Reservation\n";
        cout << "  4. Cancel Reservation\n";
        cout << "  0. Back\n";
        choice = readInt("\n  Your choice: ", 0, 4);

        if (choice == 1) {
            int cid; string cname = "Unknown";
            if (isStaff) {
                if (custCount == 0) { cout << "  [!] No customers registered.\n"; pause(); continue; }
                cout << "\n  --- Registered Customers ---\n";
                for (int i = 0; i < custCount; i++)
                    cout << "  ID: " << customers[i].getPersonID() << " | " << customers[i].getName() << "\n";
                while (true) {
                    cout << "  (0 to go back)\n";
                    cid = readInt("  Customer ID: ", 0, 99999);
                    if (cid == 0) break;
                    bool found = false;
                    for (int i = 0; i < custCount; i++)
                        if (customers[i].getPersonID() == cid) { cname = customers[i].getName(); found = true; break; }
                    if (found) { cout << "  [OK] Customer: " << cname << "\n"; break; }
                    cout << "  [!] Customer ID not found.\n";
                }
                if (cid == 0) { pause(); continue; }
            } else {
                if (signedInCustID == -1) { cout << "  [!] Please sign in first.\n"; pause(); continue; }
                cid = signedInCustID; cname = signedInCustName;
                cout << "\n  [Session] Customer: " << cname << " (ID: " << cid << ")\n";
            }
            string date = readDate("  Date"); if (date.empty()) { pause(); continue; }
            string time = readFutureTime("  Time", date); if (time.empty()) { pause(); continue; }
            int guests  = readGuests("  No. of Guests", 1, 15);
            int rid = resMgr.addReservation(cid, cname, date, time, guests);
            cout << "  [OK] Reservation #" << rid << " created.\n";
        } else if (choice == 2) {
            if (isStaff) resMgr.displayAll();
            else         resMgr.displayByCustomer(signedInCustID);
        } else if (choice == 3) {
            bool hasRes = isStaff ? (resMgr.getCount() > 0) : resMgr.customerHasReservation(signedInCustID);
            if (!hasRes) { cout << "  [!] No reservations to edit.\n"; pause(); continue; }
            if (isStaff) resMgr.displayAll(); else resMgr.displayByCustomer(signedInCustID);
            int rid;
            while (true) {
                cout << "  (0 to go back)\n";
                rid = readInt("  Reservation ID to edit: ", 0, 99999);
                if (rid == 0) break;
                Reservation* r = resMgr.findByID(rid);
                bool belongs = r && (isStaff || r->getCustomerID() == signedInCustID);
                if (belongs) break;
                if (!r) cout << "  [!] Reservation ID not found.\n";
                else    cout << "  [!] That reservation does not belong to you.\n";
            }
            if (rid == 0) { pause(); continue; }
            Reservation* r = resMgr.findByID(rid);
            cout << "  (Press Enter to keep current value, 0=back)\n";
            string date = readFutureDateOrKeep("  New Date", r->getDate());
            if (date.empty()) { pause(); continue; }
            string time = readFutureTimeOrKeep("  New Time", date, r->getTime());
            if (time.empty()) { pause(); continue; }
            int guests  = readGuestsOrKeep("  New No. of Guests", 1, 15, r->getNumGuests());
            if (resMgr.editReservation(rid, date, time, guests))
                cout << "  [OK] Reservation updated.\n";
        } else if (choice == 4) {
            bool hasRes = isStaff ? (resMgr.getCount() > 0) : resMgr.customerHasReservation(signedInCustID);
            if (!hasRes) { cout << "  [!] No reservations to cancel.\n"; pause(); continue; }
            if (isStaff) resMgr.displayAll(); else resMgr.displayByCustomer(signedInCustID);
            int rid;
            while (true) {
                cout << "  (0 to go back)\n";
                rid = readInt("  Reservation ID to cancel: ", 0, 99999);
                if (rid == 0) break;
                Reservation* r = resMgr.findByID(rid);
                bool belongs = r && (isStaff || r->getCustomerID() == signedInCustID);
                if (belongs) break;
                if (!r) cout << "  [!] Reservation ID not found.\n";
                else    cout << "  [!] That reservation does not belong to you.\n";
            }
            if (rid == 0) { pause(); continue; }
            // Refuse to cancel if the reservation has unpaid (Pending) orders.
            Reservation* rc = resMgr.findByID(rid);
            if (rc && orderMgr.hasUnpaidOrders(rc->getCustomerID())) {
                cout << "  [!] Cannot cancel: This reservation has unpaid order(s). Please settle all orders first.\n";
                pause(); continue;
            }
            if (resMgr.cancelReservation(rid))
                cout << "  [OK] Reservation cancelled.\n";
        }

        if (choice != 0) pause();
    } while (choice != 0);
}

//  SHARED HELPERS for Place Order (used by both the customer
//  self-order flow and the staff waiter-assist flow below, so the
//  item-picking / reservation-resolving / order-creation logic only
//  needs to be written once).
struct TempItem { string name; double price; int qty; string remark; };

// Prompt-loop: lets the user pick items off the menu and collect them
// into tempItems[] (drinks ask Hot/Cold; every item can take a remark).
void collectOrderItems(MenuManagement& menu, TempItem tempItems[], int& tempCount) {
    char addMore = 'y';
    while (addMore == 'y') {
        menu.displayAllMenu();
        cout << "  (0=back)\n";
        string itemID = readMenuID("  Item ID"); if (itemID.empty()) break;
        int qty = readInt("  Quantity : ", 1, 9999);
        string iName; double iPrice;
        string drinkHotN; double drinkHotP, drinkColdP;
        if (menu.getDrinkInfo(itemID, drinkHotN, drinkHotP, drinkColdP)) {
            cout << "  (H = Hot, C = Cold)\n";
            bool isHot = readHotCold("  Hot or Cold? (H/C) : ");
            iName  = drinkHotN + (isHot ? " (H)" : " (C)");
            iPrice = isHot ? drinkHotP : drinkColdP;
            cout << "  (Press Enter to skip remark)\n";
            cout << "  Remark : ";
            string remark; getline(cin, remark);
            if (tempCount < 100) {
                tempItems[tempCount++] = {iName, iPrice, qty, remark};
                cout << "  [+] Added " << qty << " x " << iName << "\n";
            }
        } else if (menu.getItemInfo(itemID, iName, iPrice)) {
            cout << "  (Press Enter to skip remark)\n";
            cout << "  Remark : ";
            string remark; getline(cin, remark);
            if (tempCount < 100) {
                tempItems[tempCount++] = {iName, iPrice, qty, remark};
                cout << "  [+] Added " << qty << " x " << iName << "\n";
            }
        } else {
            cout << "  [!] Item not found.\n";
        }
        addMore = readYesNo("  Add more? (y/n): ");
    }
}

// Resolve (or create) a CONFIRMED reservation ID for a customer before
// placing an order. Returns the reservation ID, or -1 if the user backed
// out / cancelled at any step (caller should pause() and continue).
int resolveReservationForOrder(ReservationManager& resMgr, int cid, const string& cname, bool isStaff) {
    int rid;
    if (!resMgr.customerHasConfirmedReservation(cid)) {
        cout << "  [i] " << (isStaff ? "This customer has" : "You have")
             << " no active reservation. Let's create one now.\n";
        string date = readDate("  Date (YYYY-MM-DD)    : "); if (date.empty()) return -1;
        string time = readFutureTime("  Time (HH:MM)         : ", date); if (time.empty()) return -1;
        int guests  = readGuests("  No. of Guests : ", 1, 15);
        rid = resMgr.addReservation(cid, cname, date, time, guests);
        cout << "  [OK] Reservation #" << rid << " created.\n";
        return rid;
    }
    resMgr.displayConfirmedByCustomer(cid);
    while (true) {
        cout << "  (0 to go back)\n";
        rid = readInt("  Reservation ID: ", 0, 99999);
        if (rid == 0) return -1;
        Reservation* r = resMgr.findByID(rid);
        if (!r) { cout << "  [!] Reservation ID not found.\n"; continue; }
        if (r->getCustomerID() != cid) {
            cout << "  [!] That reservation does not belong to " << (isStaff ? "this customer" : "you") << ".\n";
            continue;
        }
        if (!r->getConfirmed()) { cout << "  [!] That reservation is Cancelled and cannot be used.\n"; continue; }
        return rid;
    }
}

// Find-or-create the order for this reservation, add the collected items,
// and print the confirmation message. `handler` is the staff name when
// placed via Waiter Assist, or "" for a customer self-order.
void placeOrderItems(OrderManager& orderMgr, int rid, int cid, const string& cname,
                      TempItem tempItems[], int tempCount, const string& handler = "") {
    Order* newOrder = orderMgr.findByReservID(rid);
    bool isNewOrder = (newOrder == nullptr);
    if (isNewOrder)
        newOrder = handler.empty() ? orderMgr.createOrder(rid, cid, cname)
                                    : orderMgr.createOrder(rid, cid, cname, handler);
    for (int ti = 0; ti < tempCount; ti++)
        newOrder->addItem(OrderItem(0, tempItems[ti].name, tempItems[ti].price, tempItems[ti].qty, tempItems[ti].remark));

    if (handler.empty()) {
        if (isNewOrder)
            cout << "  [OK] Order #" << newOrder->getOrderID() << " placed.\n";
        else
            cout << "  [OK] Items added to existing Order #" << newOrder->getOrderID()
                 << " for Reservation #" << rid << ".\n";
    } else {
        if (isNewOrder)
            cout << "  [OK] Order #" << newOrder->getOrderID() << " placed for " << cname
                 << " (Handled by: " << handler << ").\n";
        else
            cout << "  [OK] Items added to existing Order #" << newOrder->getOrderID()
                 << " for Reservation #" << rid << " (Handled by: " << handler << ").\n";
    }
}

//  SUBMENU: Order Management
//  isStaff=true  : View all orders, edit status, print receipt, delete order
//  isStaff=false : Place order, view own orders, process payment
//  Payment applies 6% SST tax + optional discount (0.0–1.0)
//  Once paid, status changes to "Paid" and receipt can be reprinted
void orderMenu(OrderManager& orderMgr, ReservationManager& resMgr,
               MenuManagement& menu, Customer* customers, int custCount, bool isStaff,
               Staff* staffList, int staffCount) {
    int choice;
    do {
        printHeader("ORDER MANAGEMENT");
        if (!isStaff) printSessionStatus();

        if (isStaff) {
            cout << "  1. View All Orders\n";
            cout << "  2. View Order Details\n";
            cout << "  3. Print Receipt\n";
            cout << "  4. Delete Order\n";
            cout << "  5. Place Order for Customer\n";
        } else {
            cout << "  1. Place New Order\n";
            cout << "  2. View Order Details\n";
            cout << "  3. Process Payment & Print Receipt\n";
        }
        cout << "  0. Back\n";
        int maxChoice = isStaff ? 5 : 3;
        choice = readInt("\n  Your choice: ", 0, maxChoice);

        // ---- STAFF CHOICES ----
        if (isStaff) {
            if (choice == 1) {
                // View All Orders
                orderMgr.displayAll();
            } else if (choice == 2) {
                // View Order Details
                if (orderMgr.getCount() == 0) { cout << "  [!] No orders found.\n"; pause(); continue; }
                orderMgr.displayAll();
                cout << "  (0 to go back)\n";
                int oid = readInt("  Order ID: : ", 0, 99999);
                if (oid == 0) { pause(); continue; }
                Order* o = orderMgr.findByID(oid);
                if (o) {
                    cout << "\n  Customer   : " << o->getCustomerName() << "\n";
                    cout << "  Status     : " << (*o).getStatus() << "\n";
                    cout << "  Handled By : " << o->getHandledBy() << "\n";
                    o->displayItems();
                } else {
                    cout << "  [!] Order not found.\n";
                }
            } else if (choice == 3) {
                // Print Receipt
                if (orderMgr.getCount() == 0) { cout << "  [!] No orders found.\n"; pause(); continue; }
                orderMgr.displayAll();
                int oid;
                while (true) {
                    cout << "  (0 to go back)\n";
                    oid = readInt("  Order ID: ", 0, 99999);
                    if (oid == 0) break;
                    if (orderMgr.findByID(oid)) break;
                    cout << "  [!] Order ID not found.\n";
                }
                if (oid == 0) { pause(); continue; }
                Order* o = orderMgr.findByID(oid);
                if (o->getStatus() == "Cancelled") {
                    cout << "  [!] This order is Cancelled. No receipt available.\n";
                } else if (o->getStatus() == "Paid") {
                    o->printStoredReceipt();
                } else {
                    cout << "  [!] This order has not been paid yet. No receipt available.\n";
                    cout << "      (Customer must complete payment first.)\n";
                }
            } else if (choice == 4) {
                // Delete Order
                if (orderMgr.getCount() == 0) { cout << "  [!] No orders found.\n"; pause(); continue; }
                orderMgr.displayAll();
                cout << "  (0 to go back)\n";
                int oid = readInt("  Order ID to delete: : ", 0, 99999);
                if (oid == 0) { pause(); continue; }
                if (orderMgr.deleteOrder(oid))
                    cout << "  [OK] Order deleted.\n";
                else
                    cout << "  [!] Order not found.\n";
            } else if (choice == 5) {
                // Place Order for Customer (Waiter Assist)
                if (custCount == 0) { cout << "  [!] No registered customers found.\n"; pause(); continue; }

                cout << "\n  Registered Customers:\n";
                cout << string(40, '-') << "\n";
                cout << left << setw(8) << "ID" << "Name\n";
                cout << string(40, '-') << "\n";
                for (int i = 0; i < custCount; i++)
                    cout << "  " << left << setw(6) << customers[i].getPersonID()
                         << customers[i].getName() << "\n";
                cout << "\n  (0 to go back)\n";
                int cid = readInt("  Customer ID: ", 0, 99999);
                if (cid == 0) { pause(); continue; }

                Customer* custPtr = nullptr;
                for (int i = 0; i < custCount; i++)
                    if (customers[i].getPersonID() == cid) { custPtr = &customers[i]; break; }
                if (!custPtr) { cout << "  [!] Customer ID not found.\n"; pause(); continue; }
                string cname = custPtr->getName();

                int rid = resolveReservationForOrder(resMgr, cid, cname, true);
                if (rid == -1) { pause(); continue; }

                if (!menu.hasItems()) { cout << "  [!] No menu items available.\n"; pause(); continue; }

                TempItem tempItems[100]; int tempCount = 0;
                collectOrderItems(menu, tempItems, tempCount);

                if (tempCount == 0) {
                    cout << "  [i] No items selected. Order cancelled.\n";
                    pause(); continue;
                }

                placeOrderItems(orderMgr, rid, cid, cname, tempItems, tempCount, signedInStaffName);
            }

        // ---- CUSTOMER CHOICES ----
        } else {
            if (choice == 1) {
                // Place New Order
                if (signedInCustID == -1) { cout << "  [!] Please sign in first.\n"; pause(); continue; }
                int cid = signedInCustID;
                string cname = signedInCustName;
                cout << "\n  [Session] Customer: " << cname << " (ID: " << cid << ")\n";

                int rid = resolveReservationForOrder(resMgr, cid, cname, false);
                if (rid == -1) { pause(); continue; }

                if (!menu.hasItems()) {
                    cout << "  [!] No menu items available.\n";
                    pause(); continue;
                }

                // Collect items first before creating the order
                // so backing out doesn't leave an empty order
                TempItem tempItems[100]; int tempCount = 0;
                collectOrderItems(menu, tempItems, tempCount);

                if (tempCount == 0) {
                    // User backed out without adding anything — no order created
                    cout << "  [i] No items selected. Order cancelled.\n";
                    pause(); continue;
                }

                placeOrderItems(orderMgr, rid, cid, cname, tempItems, tempCount);
            } else if (choice == 2) {
                // View Order Details (own orders only)
                if (orderMgr.getCount() == 0) { cout << "  [!] No orders found.\n"; pause(); continue; }
                orderMgr.displayByCustomer(signedInCustID);
                cout << "  (0 to go back)\n";
                int oid = readInt("  Order ID: : ", 0, 99999);
                if (oid == 0) { pause(); continue; }
                Order* o = orderMgr.findByID(oid);
                if (o && o->getCustomerID() == signedInCustID) {
                    cout << "\n  Customer   : " << o->getCustomerName() << "\n";
                    cout << "  Status     : " << (*o).getStatus() << "\n";
                    cout << "  Handled By : " << o->getHandledBy() << "\n";
                    o->displayItems();
                } else if (!o) {
                    cout << "  [!] Order not found.\n";
                } else {
                    cout << "  [!] That order does not belong to you.\n";
                }
            } else if (choice == 3) {
                // Process Payment & Print Receipt (own orders only)
                if (orderMgr.getCount() == 0) { cout << "  [!] No orders found.\n"; pause(); continue; }
                orderMgr.displayByCustomer(signedInCustID);
                int oid;
                while (true) {
                    cout << "  (0 to go back)\n";
                    oid = readInt("  Order ID: ", 0, 99999);
                    if (oid == 0) break;
                    Order* r = orderMgr.findByID(oid);
                    if (r && r->getCustomerID() == signedInCustID) break;
                    if (!r) cout << "  [!] Order ID not found.\n";
                    else    cout << "  [!] That order does not belong to you.\n";
                }
                if (oid == 0) { pause(); continue; }
                Order* o = orderMgr.findByID(oid);
                if (o->getStatus() == "Cancelled") {
                    cout << "  [!] This order is Cancelled. No receipt available.\n";
                } else if (o->getStatus() == "Paid") {
                    cout << "  [i] Reprinting stored receipt...\n";
                    o->printStoredReceipt();
                } else {
                    string method   = readPaymentMethod("  Payment Method (Cash/Card/E-Wallet): ");
                    double discount = readVoucher("  Voucher Code : ");
                    if (discount < 0) { pause(); continue; }
                    double sub = o->getTotal();
                    double tax = sub * 0.06;
                    double tot = sub * (1.0 + 0.06) * (1.0 - discount);
                    cout << "\n  --- Payment Summary ---\n";
                    cout << fixed << setprecision(2);
                    cout << "  Subtotal  : RM " << sub << "\n";
                    if (discount > 0)
                        cout << "  Discount  : " << (int)(discount*100) << "% (-RM " << sub*discount << ")\n";
                    cout << "  Tax (6%)  : RM " << tax*(1.0-discount) << "\n";
                    cout << "  TOTAL     : RM " << tot << "\n";
                    cout << "  Method    : " << method << "\n";
                    cout << "  Handled By: " << o->getHandledBy() << "\n";
                    char confirm = readYesNo("  Payment done? (y/n)  : ");
                    if (confirm == 'n') { cout << "  [i] Payment cancelled.\n"; pause(); continue; }
                    orderMgr.processPayment(oid, discount, method);
                }
            }
        }

        if (choice != 0) pause();
    } while (choice != 0);
}

//  SUBMENU: Customer Management  (Staff only)
//  Staff can register new customers, view the customer list,
//  edit customer details (name, phone, email), or delete a customer.
//  Customer array is dynamically allocated and doubles in size when full.
void customerMenu(Customer*& customers, int& custCount, int& custCap, OrderManager& orderMgr) {
    int choice;
    do {
        printHeader("CUSTOMER MANAGEMENT");
        cout << "  1. Register New Customer\n";
        cout << "  2. View All Customers\n";
        cout << "  3. Edit Customer\n";
        cout << "  4. Delete Customer\n";
        cout << "  0. Back\n";
        choice = readInt("\n  Your choice: ", 0, 4);

        if (choice == 1) {
            if (custCount >= custCap) {
                custCap *= 2;
                Customer* temp = new Customer[custCap];
                for (int i = 0; i < custCount; i++) temp[i] = customers[i];
                delete[] customers;
                customers = temp;
            }
            int id = 100 + custCount + 1;
            string name  = readAlphaOnly     ("  Name"); if (name.empty())  { pause(); continue; }
            string phone = readMalaysianPhone("  Phone"); if (phone.empty()) { pause(); continue; }
            string email = readEmail         ("  Email"); if (email.empty()) { pause(); continue; }
            customers[custCount++] = Customer(id, name, phone, email);
            cout << "  [OK] Customer registered. ID: " << id << "\n";
        } else if (choice == 2) {
            if (custCount == 0) { cout << "  No customers found.\n"; }
            else {
                cout << "\n" << string(60, '=') << "\n";
                cout << "                   CUSTOMER LIST\n";
                cout << string(60, '=') << "\n";
                cout << left << setw(6) << "ID" << setw(20) << "Name"
                     << setw(15) << "Phone" << "Email\n";
                cout << string(60, '-') << "\n";
                for (int i = 0; i < custCount; i++) customers[i].display();
                cout << "\n";
            }
        } else if (choice == 3) {
            if (custCount == 0) { cout << "  No customers found.\n"; pause(); continue; }
            cout << "\n" << string(60, '=') << "\n";
            cout << "                   CUSTOMER LIST\n";
            cout << string(60, '=') << "\n";
            cout << left << setw(6) << "ID" << setw(20) << "Name"
                 << setw(15) << "Phone" << "Email\n";
            cout << string(60, '-') << "\n";
            for (int i = 0; i < custCount; i++) customers[i].display();
            cout << "\n";
            cout << "  (0 to go back)\n";
            int id = readInt("  Customer ID to edit: : ", 0, 99999);
            cout << "\n";
            if (id == 0) { pause(); continue; }
            bool found = false;
            for (int i = 0; i < custCount; i++) {
                if (customers[i].getPersonID() == id) {
                    cout << "  Current Name  : " << customers[i].getName()  << "\n";
                    cout << "  Current Phone : " << customers[i].getPhone() << "\n";
                    cout << "  Current Email : " << customers[i].getEmail() << "\n";
                    cout << " (Press Enter to keep current value, 0=back)\n";
                    string name  = readAlphaOnlyOrKeep     ("  New Name : ", customers[i].getName());
                    if (name.empty())  { found = true; break; }
                    string phone = readMalaysianPhoneOrKeep("  New Phone (0XX-XXXXXXXX)   : ", customers[i].getPhone());
                    if (phone.empty()) { found = true; break; }
                    string email = readEmailOrKeep         ("  New Email (user@email.com) : ", customers[i].getEmail());
                    if (email.empty()) { found = true; break; }
                    customers[i].setName(name);
                    customers[i].setPhone(phone);
                    customers[i].setEmail(email);
                    cout << "  [OK] Customer updated.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "  [!] Customer not found.\n";
        } else if (choice == 4) {
            if (custCount == 0) { cout << "  No customers found.\n"; pause(); continue; }
            cout << "\n" << string(60, '=') << "\n";
            cout << "                   CUSTOMER LIST\n";
            cout << string(60, '=') << "\n";
            cout << left << setw(6) << "ID" << setw(20) << "Name"
                 << setw(15) << "Phone" << "Email\n";
            cout << string(60, '-') << "\n";
            for (int i = 0; i < custCount; i++) customers[i].display();
            cout << "\n";
            cout << "  (0 to go back)\n";
            int id = readInt("  Customer ID to delete: : ", 0, 99999);
            if (id == 0) { pause(); continue; }
            bool found = false;
            for (int i = 0; i < custCount; i++) {
                if (customers[i].getPersonID() == id) {
                    found = true;
                    // Refuse to delete a customer who is currently signed in.
                    if (signedInCustID == id) {
                        cout << "  [!] Cannot delete: Customer " << signedInCustName
                             << " is currently signed in.\n";
                        break;
                    }
                    // Refuse to delete a customer who has unpaid (Pending) orders.
                    if (orderMgr.hasUnpaidOrders(id)) {
                        cout << "  [!] Cannot delete: Customer has unpaid order(s). Please settle all orders before deleting.\n";
                        break;
                    }
                    for (int j = i; j < custCount - 1; j++) customers[j] = customers[j + 1];
                    custCount--;
                    cout << "  [OK] Customer deleted.\n";
                    break;
                }
            }
            if (!found) cout << "  [!] Customer not found.\n";
        }

        if (choice != 0) pause();
    } while (choice != 0);
}

//  MAIN FUNCTION
//  Entry point of the program. Responsibilities:
//  1. Allocate dynamic arrays for customers and staff
//  2. Pre-load sample data (staff, customers, menu items)
//  3. Demonstrate OOP concepts: constructors, friend function,
//     arrow operator (ptr->method()), indirection dot ((*ptr).method())
//  4. Show role selection screen: Staff or Customer
//  5. Run the appropriate menu loop until the user exits
int main() {
    cout << "\n";
    cout << "  =============================================\n";
    cout << "       RESTAURANT MANAGEMENT SYSTEM\n";
    cout << "       Restoran Sedap Selalu\n";
    cout << "       CCP4124 - OOP Group Assignment\n";
    cout << "  =============================================\n\n";

    //  Dynamic allocation: Customer array
    int custCap   = 20;
    int custCount = 0;
    Customer* customers = new Customer[custCap]; // dynamic allocation

    // Pre-load 3 sample customers
    customers[custCount++] = Customer(101, "Ali Ahmad",    "011-1234567", "ali@email.com");
    customers[custCount++] = Customer(102, "Siti Rahimah", "012-9876543", "siti@email.com");
    customers[custCount++] = Customer(103, "Raj Kumar",    "016-5551234", "raj@email.com");

    //  Dynamic allocation: Staff array of objects
    const int STAFF_CAP = 5;
    int staffCount = 0;
    Staff* staffList = new Staff[STAFF_CAP]; // dynamic allocation
    staffList[staffCount++] = Staff(201, "Manager Lim",  "010-1111111", "Manager", "manager123");
    staffList[staffCount++] = Staff(202, "Waiter Ahmad", "010-2222222", "Waiter",  "waiter123");

    //  Core system managers
    MenuManagement    menuMgr;
    ReservationManager resMgr;
    OrderManager      orderMgr;

    //  Pre-load sample menu (loaded silently — not shown to the user)
    menuMgr.addFood("Nasi Goreng Kampung", 12.00, "Local",   true);
    menuMgr.addFood("Chicken Burger",      15.50, "Western", true);
    menuMgr.addFood("Mee Goreng",          11.00, "Local",   true);
    menuMgr.addDrink("Teh Tarik",           3.50, 4.00,      true);
    menuMgr.addDrink("Mango Juice",         5.00, 5.50,      true);
    menuMgr.addDrink("Iced Coffee",         4.50, 5.00,      true);
    menuMgr.addDessert("Cendol",         4.00, true);
    menuMgr.addDessert("Chocolate Cake", 7.50, true);

    //  Role Selection + Main menu loop
    bool running = true;

    while (running) {
        // ---- Role selection screen ----
        cout << "\n" << string(55, '=') << "\n";
        cout << "    RESTORAN SEDAP SELALU\n";
        cout << string(55, '=') << "\n";
        cout << "  1. Staff\n";
        cout << "  2. Customer\n";
        cout << "  0. Exit\n";
        int roleChoice = readInt("\n  Your choice: ", 0, 2);

        if (roleChoice == 0) {
            if (signedInCustID != -1) customerSignOut();
            cout << "\n  Thank you for using Restoran Sedap Selalu System!\n";
            cout << "  Goodbye!\n\n";
            break;
        }

        // ---- Customer: sign in immediately before showing menu ----
        if (roleChoice == 2 && signedInCustID == -1) {
            printHeader("CUSTOMER SIGN IN");
            customerSignIn(customers, custCount);
            if (signedInCustID == -1) continue; // sign-in cancelled or failed — back to role select
        }

        // ---- Main menu loop for the chosen role ----
        int mainChoice;
        do {
            cout << "\n" << string(55, '=') << "\n";

            if (roleChoice == 1) {
                // ---- STAFF MENU ----
                cout << "           STAFF MAIN MENU\n";
                cout << string(55, '=') << "\n";
                cout << string(55, '-') << "\n";
                cout << "  1. Menu Management\n";
                cout << "  2. Customer Management\n";
                cout << "  3. Order Management\n";
                cout << string(55, '-') << "\n";
                cout << "  0. Back to Role Selection\n";
                mainChoice = readInt("\n  Your choice: ", 0, 3);
            } else {
                // ---- CUSTOMER MENU (always signed in at this point) ----
                cout << "           CUSTOMER MAIN MENU\n";
                cout << string(55, '=') << "\n";
                printSessionStatus();
                cout << string(55, '-') << "\n";
                cout << "  1. View Menu\n";
                cout << "  2. Make Reservation\n";
                cout << "  3. Place Order\n";
                cout << string(55, '-') << "\n";
                cout << "  4. Sign Out\n";
                cout << "  0. Back to Main\n";
                mainChoice = readInt("\n  Your choice: ", 0, 4);
            }

            if (roleChoice == 1) {
                // Staff options
                switch (mainChoice) {
                    case 1: menuManagementMenu(menuMgr); break;
                    case 2: customerMenu(customers, custCount, custCap, orderMgr); break;
                    case 3: orderMenu(orderMgr, resMgr, menuMgr, customers, custCount, true, staffList, staffCount); break;
                    case 0: break;
                    default: cout << "  [!] Invalid choice. Please try again.\n";
                }
            } else {
                // Customer options (always signed in)
                switch (mainChoice) {
                    case 1: menuMgr.displayAllMenu(); pause(); break;
                    case 2: reservationMenu(resMgr, customers, custCount, false, orderMgr); break;
                    case 3: orderMenu(orderMgr, resMgr, menuMgr, customers, custCount, false, nullptr, 0); break;
                    case 4: customerSignOut(); mainChoice = 0; break; // sign out → back to role select
                    case 0: break;
                    default: cout << "  [!] Invalid choice. Please try again.\n";
                }
            }
        } while (mainChoice != 0);
    }

    //  Free all dynamic memory
    delete[] customers;  // free customer array
    delete[] staffList;  // free staff array
    cout << "\n  [System] All dynamic memory freed. Program ended.\n";

    return 0;
}