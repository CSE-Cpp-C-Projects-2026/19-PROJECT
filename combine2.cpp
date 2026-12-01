#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <stdexcept>
using namespace std;
class Product{
    private:
     int productID;
     string name;
     string category;
     double unitPrice;
     double costPrice;
     int quantity;
     int reorderLevel;
     int supplierID;
    public:
      Product(int productID,string name,string category,double unitPrice,double costPrice,int quantity,int reorderLevel,int supplierID){
        if(productID<=0) throw runtime_error("Product ID must be positive you know 1,2,3,4.. blah blah");
        if(name== ""||category=="") throw runtime_error("Name and Category must be filled and cant be left blank fill itt...");
        if(unitPrice<=0||costPrice<=0) throw runtime_error("Cost price and unit price cant be negative or zero try again...");
        if(quantity<0||reorderLevel<0) throw runtime_error("BRUH!!!! IT CANT BE NEGATIVEEEE WE ARENT IN SUCH A DOWNFALLLLL!!!");
        this->productID=productID;
        this->name=name;
        this->category=category;
        this->unitPrice=unitPrice;
        this->costPrice=costPrice;
        this->quantity=quantity;
        this->reorderLevel=reorderLevel;
        this->supplierID=supplierID;
      }
      int getProductID (return productID);
      string getName (return name);
      string getCategory (return category);
      double getUnitPrice (return unitPrice);
      double getCostPrice (return costPrice);
      int getQuanity(return quantity); 
      int getReorderLevel(return reorderLevel);
      int getSupplierID(return supplierID);
      void setSupplierID(int s){supplierID=s};
       void addProduct(vector<Product>& list) {
        for (int i = 0; i < list.size(); i++) {
            if (list[i].productID == productID)
                throw runtime_error("Product ID " + to_string(productID) + " already exists try again a new one.");
        }
        list.push_back(*this);
    }
    void updateProduct(string newName,string newCategory,double newPrice ,double newCost,int newReorderLevel){
        if(newName ==""||newCategory=="") throw runtime_error("New name and new category cant be negative");
        if(newName>40) throw runtime_error("The name is too long max 40 characters");
        if(newCost<0||newReoderLevel<0||newPrice<)throw runtime_error("Cant be zero or negative BURHHHH!!!!");
        name=newName;
        category=newCategory;
        unitPrice=newPrice;
        costPrice=newCost;
        reorderLevel=newReorderLevel;
    }
    bool searchProduct(string keyword){
         return to_string(productID) == keyword || name.find(keyword) != string::npos;
    }
     bool checkStock(int qty) { return qty <= quantity; }     // is this much available?
    bool isLowStock()        { return quantity <= reorderLevel; }
    void addStock(int n) {
        if (n <= 0) throw runtime_error("Quantity must be greater than 0.");
        quantity = quantity + n;
    }
    void reduceStock(int n) {
        if (n <= 0) throw runtime_error("Quantity must be greater than 0.");
        if (n > quantity) throw runtime_error("Not enough stock for " + name +
                                              " (available: " + to_string(quantity) + ")");
        quantity = quantity - n;
    }

    void displayProduct() {
        cout << left << setw(6) << productID << setw(20) << name << setw(14) << category
             << right << fixed << setprecision(2) << setw(9) << unitPrice
             << setw(9) << costPrice << setw(7) << quantity << setw(9) << reorderLevel;
        if (isLowStock()) cout << "  LOW";
        cout << endl;
    }
};
    void printProductHeader() {
    cout << left << setw(6) << "ID" << setw(20) << "Name" << setw(14) << "Category"
         << right << setw(9) << "Price" << setw(9) << "Cost" << setw(7) << "Qty"
         << setw(9) << "Reorder" << endl;
    cout << string(74, '-') << endl;
}

vector<Product> products;

Product* findProduct(int id) {
    for (int i = 0; i < products.size(); i++) {
        if (products[i].getProductID() == id) return &products[i];
    }
    return NULL;
}
class Transaction {
protected:
    int id;
    string date;      
    string status;   
public:
    Transaction(int id, string date, string status) {
        this->id = id;
        this->date = date;
        this->status = status;
    }
    virtual ~Transaction() {}
    int getId()        { return id; }
    string getDate()   { return date; }
    string getStatus() { return status; }
    void setStatus(string s) { status = s; }     

    virtual void process() = 0;    
    virtual void display() {
        cout << "#" << id << "  " << date << "  " << status << endl;
    }
};
class Report {
private:
    string reportType;
    string reportDate;

public:
    Report(string reportDate) {
        this->reportType = "";
        this->reportDate = reportDate;
    }
    void generateSalesReport();
    void generatePurchaseReport();
    void generateLowStockReport();
    void generateStockValuation();
    void generateStockReport();    
    void generateProfitReport();
};
int readInt(string prompt, int minVal, int maxVal) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            if (x >= minVal && x <= maxVal) return x;
            cout << "Error: enter a number from " << minVal << " to " << maxVal << "." << endl;
        } else {
            if (cin.eof()) exit(0);
            cout << "Error: that is not a whole number." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}
double readDouble(string prompt, double minVal, double maxVal) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            if (x >= minVal && x <= maxVal) return x;
            cout << "Error: enter a value from " << minVal << " to " << maxVal << "." << endl;
        } else {
            if (cin.eof()) exit(0);
            cout << "Error: that is not a number." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}
string readString(string prompt) {
    string s;
    while (true) {
        cout << prompt;
        if (!getline(cin, s)) exit(0);
        if (s == "") {
            cout << "Error: this field cannot be blank." << endl;
        } else if (s.find('|') != string::npos) {
            cout << "Error: the character | is not allowed." << endl;
        } else {
            return s;
        }
    }
}
bool isValidDate(string d) {
    if (d.size() != 10 || d[2] != '-' || d[5] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (d[i] < '0' || d[i] > '9') return false;
    }
    int day = stoi(d.substr(0, 2));
    int month = stoi(d.substr(3, 2));
    int year = stoi(d.substr(6, 4));
    return day >= 1 && day <= 31 && month >= 1 && month <= 12 &&
           year >= 2000 && year <= 2100;
}
string readDate(string prompt) {
    string s;
    while (true) {
        cout << prompt << " (DD-MM-YYYY): ";
        if (!getline(cin, s)) exit(0);
        if (isValidDate(s)) return s;
        cout << "Error: invalid date. Example: 27-11-2026" << endl;
    }
}
int dateKey(string d) {
    return stoi(d.substr(6, 4)) * 10000 + stoi(d.substr(3, 2)) * 100 + stoi(d.substr(0, 2));
}
bool confirm(string prompt) {
    string s;
    while (true) {
        cout << prompt << " (y/n): ";
        if (!getline(cin, s)) exit(0);
        if (s == "y" || s == "Y") return true;
        if (s == "n" || s == "N") return false;
        cout << "Error: type y or n." << endl;
    }
}
bool isDigits(string s) {
    if (s == "") return false;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}
void runWithRetry(void (*action)()) {
    while (true) {
        try {
            action();
            return;
        } catch (exception& e) {
            cout << "Error: " << e.what() << endl;
            if (!confirm("Try again?")) return;
        }
    }
}
vector<string> splitLine(string line) {
    vector<string> parts;
    string part = "";
    for (int i = 0; i < line.size(); i++) {
        if (line[i] == '|') {
            parts.push_back(part);
            part = "";
        } else {
            part += line[i];
        }
    }
    parts.push_back(part);
    return parts;
}
bool readLines(string filename, vector<string>& lines) {
    ifstream in(filename);
    if (!in) {
        cout << "Note: " << filename << " not found (skipped)." << endl;
        return false;
    }
    string line;
    while (getline(in, line)) {
        if (line != "") lines.push_back(line);
    }
    return true;
}
void loadSampleProducts() {
    products.push_back(Product(101, "Pen",      "Stationery", 10, 6, 50, 10, 1));
    products.push_back(Product(102, "Notebook", "Stationery", 45, 30, 8, 10, 1));
    products.push_back(Product(103, "Rice 1kg", "Grocery",    60, 48, 100, 20, 2));
    products.push_back(Product(104, "Tea 250g", "Grocery",    120, 95, 5, 15, 2));
}
int main(){
    
}