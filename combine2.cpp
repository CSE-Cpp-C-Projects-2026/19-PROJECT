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
        if (productID <= 0)
            throw runtime_error("Product ID must be positive.");
        if (name == "" || category == "")
            throw runtime_error("Name and category cannot be blank.");
        if (name.size() > 29)
            throw runtime_error("Name is too long (maximum 29 characters).");
        if (category.size() > 19)
            throw runtime_error("Category is too long (maximum 19 characters).");
        if (unitPrice < 0 || costPrice < 0)
            throw runtime_error("Price cannot be negative.");
        if (quantity < 0 || reorderLevel < 0)
            throw runtime_error("Quantity cannot be negative.");
        this->productID=productID;
        this->name=name;
        this->category=category;
        this->unitPrice=unitPrice;
        this->costPrice=costPrice;
        this->quantity=quantity;
        this->reorderLevel=reorderLevel;
        this->supplierID=supplierID;
      }
      int getProductID(){
        return productID;
    }
      string getName(){
        return name;
    }
      string getCategory(){
        return category;
    }
    double getUnitPrice(){
        return unitPrice; 
    }
    double getCostPrice(){
        return costPrice;
    }
    int getQuantity(){
        return quantity;
    }
    int getReorderLevel(){
        return reorderLevel;
    }
    int getSupplierID(){
        return supplierID;
    }
    void setSupplierID(int s){
        supplierID=s;
    }
    void addProduct(vector<Product>& list){
        for (int i = 0; i < list.size(); i++) {
            if (list[i].productID == productID)
                throw runtime_error("Product ID " + to_string(productID) + " already exists .");
        }
        list.push_back(*this);
    }
    void updateProduct(string newName,string newCategory,double newPrice ,double newCost,int newReorderLevel){
        if (newName == "" || newCategory == "") throw runtime_error("Name and category cannot be blank.");
        if (newName.size() > 29) throw runtime_error("Name is too long (maximum 29 characters).");
        if (newCategory.size() > 19) throw runtime_error("Category is too long (maximum 19 characters).");
        if (newPrice < 0 || newCost < 0) throw runtime_error("Price cannot be negative.");
        if (newReorderLevel < 0) throw runtime_error("Reorder level cannot be negative.");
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
class Supplier{
    private:
       int supplierID;
       string name,phone,address;
    public:
        Supplier(int supplierID,string name,string phone,string address){
            if(supplierID<=0)
                throw runtime_error("Supplier ID should be positive");
            if(name=="" || phone=="" || address=="")
                throw runtime_error("Name, phone and address cannot be empty");
            if(!isDigits(phone) || phone.length()!=10)
                throw runtime_error("Phone number must be 10 digits");
            this->supplierID=supplierID;
            this->name=name;
            this->phone=phone;
            this->address=address;
        }
        int getsupplierID(){
            return supplierID;
        }
        string getName(){
            return name;
        }
        string getPhone(){
            return phone;
        }
        string getAddress(){
            return address;
        }
        void addSupplier(vector<Supplier> &list){
            for(int i=0;i<list.size();i++){
                if(list[i].supplierID==this->supplierID)
                    throw runtime_error("Supplier ID already exists");
            }
            list.pushback(*this);
        }
        void updateSupplier(string newname,string newphone,string newaddress){
            if(newname=="" || newphone=="" || newaddress=="")
                throw runtime_error("Name, phone and address cannot be empty");
            if(!isDigits(newphone) || newphone.length()!=10)
                throw runtime_error("Phone number must be 10 digits");
            name=newname;
            phone=newphone;
            address=newaddress;
        }
        bool searchSupplier(string keyword){
            return to_string(supplierID==keyword || name.find(keyword)!=string::npos);
        }
        void displaySupplier(){
            cout<<left<<setw(6)<<supplierID<<setw(22)<<name<<setw(14)<<phone<<address<endl;
        }
};
vector<Supplier> suppliers;
Supplier* findSupplier(int id){
    for(int i=0;i<suppliers.size();i++){
        if(suppliers[i].getsupplierID()==id)
            return &suppliers[i];
    }
    return nullptr;
}

class PurchaseItem{
    private:
        int productID;
        int quanity;
        double unitCost;
    public:
        PurchaseItem(int productID,int quanity,double unitCost){
            if(productID<=0)
                throw runtime_error("Product ID should be positive");
            if(quanity<=0)
                throw runtime_error("Quanity should be positive");
            if(unitCost<0)
                throw runtime_error("Unit cost cannot be negative");
            this->productID=productID;
            this->quanity=quanity;
            this->unitCost=unitCost;
        }
        int getProductID(){
            return productID;
        }
        int getQuanity(){
            return quanity;
        }
        double getUnitCost(){
            return unitCost;
        }
        double calculateSubtotal(){
            return quanity*unitCost;}
};
class Purchase:public Transaction{
    int supplierID;
    string expectedDate;
    string receivedDate;
    vector<PurchaseItem> items;
    public:
        Purchase(int purchaseID,string orderDate,string expectedDate,int supplierID):Transaction(purchaseID,orderDate,"Pending"){
        this->supplierID=supplierID;
        this->expectedDate=expectedDate;
        this->receivedDate="";
    }

    int getSupplierID(){
        return supplierID;
    }
    string getExpectedDate(){
        return expectedDate; 
    }
    string getReceivedDate(){ 
        return receivedDate; 
    }
    void setReceivedDate(string d){ 
        receivedDate = d; 
    }       // used when loading from file
    vector<PurchaseItem>& getItems(){
        return items;
    }

    void addItem(int productID, int quantity, double unitCost){
        if(findProduct(productID) == NULL)
            throw runtime_error("Product not found.");
        items.push_back(PurchaseItem(productID, quantity, unitCost));
    }
    void loadItem(int productID, int quantity, double unitCost) {
        items.push_back(PurchaseItem(productID, quantity, unitCost));
    }

    double calculateTotal(){
        double total = 0;
        for (int i = 0; i < items.size(); i++) total += items[i].calculateSubtotal();
        return total;
    }
    void createPurchase(vector<Purchase>& list){
        if(items.size() == 0)
            throw runtime_error("A purchase needs at least one item.");
        if(findSupplier(supplierID) == NULL)
            throw runtime_error("Supplier not found.");
        for(int i = 0; i < list.size(); i++){
            if (list[i].id == id)
                throw runtime_error("Purchase ID already exists.");
        }
        list.push_back(*this);
    }
    void process(){
        if(status != "Pending") 
            throw runtime_error("Only a pending purchase can be received.");
        for(int i = 0; i < items.size(); i++){
            if(findProduct(items[i].getProductID()) == NULL)
                throw runtime_error("Product not found.");
        }
        for(int i = 0; i < items.size(); i++){
            findProduct(items[i].getProductID())->addStock(items[i].getQuantity());
        }
        status = "Received";
    }

    void recordReceipt(string date){
        process();
        receivedDate = date;
    }

    void cancelPurchase(){
        if(status != "Pending")
            throw runtime_error("Only a pending purchase can be cancelled.");
        status = "Cancelled";
    }

    void display(){
        cout<< "Purchase #" << id << "  ordered " << date << "  expected " << expectedDate
             << "  received " << (receivedDate == "" ? "-" : receivedDate)
             << "  [" << status << "]  supplier " << supplierID << endl;
        for(int i = 0; i < items.size(); i++){
            cout<< "   product " << items[i].getProductID() << "  x" << items[i].getQuantity()
                 << "  @ " << items[i].getUnitCost() << endl;
        }
        cout<< "   Total: " << fixed << setprecision(2) << calculateTotal() << endl;
    }
};
vector<Purchase> purchases;

Purchase* findPurchase(int id){
    for(int i = 0; i < purchases.size(); i++){
        if (purchases[i].getId() == id)
            return &purchases[i];
    }
    return NULL;
}
};
class StockAdjustment{
private:
    int adjustmentID;
    int productID;
    int quantityChange;
    string reason;
    string adjustmentDate;
public:
    StockAdjustment(int adjustmentID,int productID,int quantityChange,string reason,string adjustmentDate){
        this->adjustmentID=adjustmentID;
        this->productID=productID;
        this->quantityChange=quantityChange;
        this->reason=reason;
        this->adjustmentDate=adjustmentDate;
    }
    int getAdjustmentID(){
        return adjustmentID;}
    int getProductID(){
        return productID;}
    int getQuantityChange(){
        return quantityChange;}
    string getReason(){
        return reason;}
    string getDate(){
        return adjustmentDate;}

    void validateAdjustment(){
        if(reason=="")
            throw runtime_error("A reason is required.");
        if(quantityChange==0)
            throw runtime_error("Change cannot be 0.");
        Product* p=findProduct(productID);
        if(p==NULL)
            throw runtime_error("Product not found.");
        if(quantityChange<0 && -quantityChange>p->getQuantity())
            throw runtime_error("Stock cannot go negative (available: "+to_string(p->getQuantity())+")");
    }
    void adjustStock(){
        validateAdjustment();
        Product* p=findProduct(productID);
        if(quantityChange>0) p->addStock(quantityChange);
        else p->reduceStock(-quantityChange);
    }
    void display(){
        cout<<"#"<<adjustmentID<<"  "<<adjustmentDate<<"  product "<<productID
            <<"  change "<<quantityChange<<"  reason: "<<reason<<endl;
    }
};
vector<StockAdjustment> adjustments;
void Report::generatePurchaseReport(){
    reportType="Purchase";
    cout<<endl<<"--- Purchase report ("<<reportDate<<") ---"<<endl;
    if(purchases.size()==0){
        cout<<"No purchases recorded."<<endl;
        return;
    }
    double received=0;
    for(int i=0;i<purchases.size();i++){
        purchases[i].display();
        if(purchases[i].getStatus()=="Received") received+=purchases[i].calculateTotal();
    }
    cout<<"Total value of received purchases: "<<fixed<<setprecision(2)<<received<<endl;
}
void Report::generateLowStockReport(){
    reportType="Low stock";
    cout<<endl<<"--- Low-stock report ("<<reportDate<<") ---"<<endl;
    int found=0;
    for(int i=0;i<products.size();i++){
        if(products[i].isLowStock()){
            if(found==0) printProductHeader();
            products[i].displayProduct();
            found++;
        }
    }
    if(found==0)
        cout<<"No products need reordering."<<endl;
    else
        cout<<found<<" product(s) need replenishment."<<endl;
}
void Report::generateStockValuation(){
    reportType="Stock valuation";
    cout<<endl<<"--- Stock valuation ("<<reportDate<<") ---"<<endl;
    if(products.size()==0)
        cout<<"No products yet."<<endl;
        return;
    cout<<left<<setw(6)<<"ID"<<setw(20)<<"Name"<<right<<setw(7)<<"Qty"
        <<setw(10)<<"Cost"<<setw(12)<<"Value"<<endl;
    cout<<string(55,'-')<<endl;
    double total=0;
    for(int i=0;i<products.size();i++){
        double value=products[i].getQuantity()*products[i].getCostPrice();
        total+=value;
        cout<<left<<setw(6)<<products[i].getProductID()<<setw(20)<<products[i].getName()
            <<right<<fixed<<setprecision(2)<<setw(7)<<products[i].getQuantity()
            <<setw(10)<<products[i].getCostPrice()<<setw(12)<<value<<endl;
    }
    cout<<"Total stock value (at cost): "<<total<<endl;
}
void Report::generateStockReport(){
    generateLowStockReport();
    generateStockValuation();
}
void viewProducts(){
    cout<<endl<<"--- All products ---"<<endl;
    if(products.size()==0){
        cout<<"No products yet."<<endl;
        return;
    }
    printProductHeader();
    for(int i=0;i<products.size();i++)
        products[i].displayProduct();
}
void searchProductMenu(){
    string keyword=readString("Enter product ID or name to search: ");
    int found=0;
    for(int i=0;i<products.size();i++){
        if(products[i].searchProduct(keyword)){
            if(found==0)
                printProductHeader();
            products[i].displayProduct();
            found++;
        }
    }
    if(found==0)
        cout<<"No product found for '"<<keyword<<"'."<<endl;
}
void addProductMenu(){
    int id=readInt("Product ID: ",1,99999);
    if(findProduct(id)!=NULL)
        throw runtime_error("Product ID "+to_string(id)+" already exists.");
    string name=readString("Name: ");
    string category=readString("Category: ");
    double price=readDouble("Selling price: ",0,1000000);
    double cost=readDouble("Cost price: ",0,1000000);
    int qty=readInt("Opening quantity: ",0,1000000);
    int reorder=readInt("Reorder level: ",0,1000000);
    int supplierID=readInt("Supplier ID (0 for none): ",0,99999);
    if(supplierID!=0 && findSupplier(supplierID)==NULL)
        throw runtime_error("Supplier not found.");
    Product p(id,name,category,price,cost,qty,reorder,supplierID);
    p.addProduct(products);
    cout<<"Product added."<<endl;
}
void updateProductMenu(){
    int id=readInt("Product ID to update: ",1,99999);
    Product* p=findProduct(id);
    if(p==NULL)
        throw runtime_error("Product not found.");
    printProductHeader();
    p->displayProduct();
    string name=readString("New name: ");
    string category=readString("New category: ");
    double price=readDouble("New selling price: ",0,1000000);
    double cost=readDouble("New cost price: ",0,1000000);
    int reorder=readInt("New reorder level: ",0,1000000);
    p->updateProduct(name,category,price,cost,reorder);
    cout<<"Product updated."<<endl;
}
void viewStock(){
    cout<<endl<<"--- Current stock ---"<<endl;
    if(products.size()==0){
        cout<<"No products yet."<<endl;
        return;
    }
    cout<<left<<setw(6)<<"ID"<<setw(20)<<"Name"<<right<<setw(9)<<"In stock"
        <<setw(9)<<"Reorder"<<"  Status"<<endl;
    cout<<string(55,'-')<<endl;
    for(int i=0;i<products.size();i++){
        cout<<left<<setw(6)<<products[i].getProductID()<<setw(20)<<products[i].getName()
            <<right<<setw(9)<<products[i].getQuantity()<<setw(9)<<products[i].getReorderLevel()
            <<"  "<<(products[i].isLowStock()?"LOW - reorder":"OK")<<endl;
    }
}

int main(){
     cout << "===== SMALL BUSINESS INVENTORY & SALES MANAGEMENT SYSTEM =====" << endl;
    currentDate = readDate("Enter today's date");
    loadAll();

    if (products.size() == 0) {
        loadSampleProducts();
        cout << "(Sample products loaded for testing)" << endl;
    }
    if (suppliers.size() == 0) loadSampleSuppliers();

    cout << endl << "Login as:" << endl;
    cout << "1. Shop owner" << endl;
    cout << "2. Staff" << endl;
    cout << "0. Exit" << endl;
    int role = readInt("Choice: ", 0, 2);

    if (role == 1) ownerMenu();
    else if (role == 2) staffMenu();

    if (role != 0) saveAll();
    cout << "Goodbye!" << endl;
    return 0;
}
