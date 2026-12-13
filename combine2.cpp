#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cstdlib>
#include <stdexcept>
#include <cstring>
#include <algorithm>
using namespace std;
string currentDate="";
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
        if(productID<=0)
            throw runtime_error("Product ID must be positive.");
        if(name=="" || category=="")
            throw runtime_error("Name and category cannot be blank.");
        if(name.size()>29)
            throw runtime_error("Name is too long (maximum 29 characters).");
        if(category.size()>19)
            throw runtime_error("Category is too long (maximum 19 characters).");
        if(unitPrice<0 || costPrice<0)
            throw runtime_error("Price cannot be negative.");
        if(quantity<0 || reorderLevel<0)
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
        for(int i=0;i<list.size();i++){
            if(list[i].productID==productID)
                throw runtime_error("Product ID "+to_string(productID)+" already exists .");
        }
        list.push_back(*this);
    }
    void updateProduct(string newName,string newCategory,double newPrice,double newCost,int newReorderLevel){
        if(newName=="" || newCategory=="")
            throw runtime_error("Name and category cannot be blank.");
        if(newName.size()>29)
            throw runtime_error("Name is too long (maximum 29 characters).");
        if(newCategory.size()>19)
            throw runtime_error("Category is too long (maximum 19 characters).");
        if(newPrice<0 || newCost<0)
            throw runtime_error("Price cannot be negative.");
        if(newReorderLevel<0)
            throw runtime_error("Reorder level cannot be negative.");
        name=newName;
        category=newCategory;
        unitPrice=newPrice;
        costPrice=newCost;
        reorderLevel=newReorderLevel;
    }
    bool searchProduct(string keyword){
        return to_string(productID)==keyword || name.find(keyword)!=string::npos;
    }
    bool checkStock(int qty){
        return qty<=quantity;
    }
    bool isLowStock(){
        return quantity<=reorderLevel;
    }
    void addStock(int n){
        if(n<=0)
            throw runtime_error("Quantity must be greater than 0.");
        quantity=quantity+n;
    }
    void reduceStock(int n){
        if(n<=0)
            throw runtime_error("Quantity must be greater than 0.");
        if(n>quantity)
            throw runtime_error("Not enough stock for "+name+" (available: "+to_string(quantity)+")");
        quantity=quantity-n;
    }
    void displayProduct(){
        cout<<left<<setw(6)<<productID<<setw(20)<<name<<setw(14)<<category
            <<right<<fixed<<setprecision(2)<<setw(9)<<unitPrice
            <<setw(9)<<costPrice<<setw(7)<<quantity<<setw(9)<<reorderLevel;
        if(isLowStock())
            cout<<"  LOW";
        cout<<endl;
    }
};

void printProductHeader(){
    cout<<left<<setw(6)<<"ID"<<setw(20)<<"Name"<<setw(14)<<"Category"
        <<right<<setw(9)<<"Price"<<setw(9)<<"Cost"<<setw(7)<<"Qty"
        <<setw(9)<<"Reorder"<<endl;
    cout<<string(74,'-')<<endl;
}

vector<Product> products;

Product* findProduct(int id){
    for(int i=0;i<products.size();i++){
        if(products[i].getProductID()==id)
            return &products[i];
    }
    return NULL;
}

class Transaction{
protected:
    int id;
    string date;
    string status;
public:
    Transaction(int id,string date,string status){
        this->id=id;
        this->date=date;
        this->status=status;
    }
    virtual ~Transaction(){}
    int getId(){
        return id;
    }
    string getDate(){
        return date;
    }
    string getStatus(){
        return status;
    }
    void setStatus(string s){
        status=s;
    }
    virtual void process()=0;
    virtual void display(){
        cout<<"#"<<id<<"  "<<date<<"  "<<status<<endl;
    }
};

class Report{
private:
    string reportType;
    string reportDate;
public:
    Report(string reportDate){
        this->reportType="";
        this->reportDate=reportDate;
    }
    void generateSalesReport();
    void generatePurchaseReport();
    void generateLowStockReport();
    void generateStockValuation();
    void generateStockReport();
    void generateProfitReport();
};

int readInt(string prompt,int minVal,int maxVal){
    int x;
    while(true){
        cout<<prompt;
        if(cin>>x){
            cin.ignore(1000,'\n');
            if(x>=minVal && x<=maxVal)
                return x;
            cout<<"Error: enter a number from "<<minVal<<" to "<<maxVal<<"."<<endl;
        }
        else{
            if(cin.eof())
                exit(0);
            cout<<"Error: that is not a whole number."<<endl;
            cin.clear();
            cin.ignore(1000,'\n');
        }
    }
}

double readDouble(string prompt,double minVal,double maxVal){
    double x;
    while(true){
        cout<<prompt;
        if(cin>>x){
            cin.ignore(1000,'\n');
            if(x>=minVal && x<=maxVal)
                return x;
            cout<<"Error: enter a value from "<<minVal<<" to "<<maxVal<<"."<<endl;
        }
        else{
            if(cin.eof())
                exit(0);
            cout<<"Error: that is not a number."<<endl;
            cin.clear();
            cin.ignore(1000,'\n');
        }
    }
}

string readString(string prompt){
    string s;
    while(true){
        cout<<prompt;
        if(!getline(cin,s))
            exit(0);
        if(s==""){
            cout<<"Error: this field cannot be blank."<<endl;
        }
        else if(s.find('|')!=string::npos){
            cout<<"Error: the character | is not allowed."<<endl;
        }
        else{
            return s;
        }
    }
}

bool isValidDate(string d){
    if(d.size()!=10 || d[2]!='-' || d[5]!='-')
        return false;
    for(int i=0;i<10;i++){
        if(i==2 || i==5)
            continue;
        if(d[i]<'0' || d[i]>'9')
            return false;
    }
    int day=stoi(d.substr(0,2));
    int month=stoi(d.substr(3,2));
    int year=stoi(d.substr(6,4));
    return day>=1 && day<=31 && month>=1 && month<=12 && year>=2000 && year<=2100;
}

string readDate(string prompt){
    string s;
    while(true){
        cout<<prompt<<" (DD-MM-YYYY): ";
        if(!getline(cin,s))
            exit(0);
        if(isValidDate(s))
            return s;
        cout<<"Error: invalid date. Example: 27-11-2026"<<endl;
    }
}

int dateKey(string d){
    return stoi(d.substr(6,4))*10000+stoi(d.substr(3,2))*100+stoi(d.substr(0,2));
}

bool confirm(string prompt){
    string s;
    while(true){
        cout<<prompt<<" (y/n): ";
        if(!getline(cin,s))
            exit(0);
        if(s=="y" || s=="Y")
            return true;
        if(s=="n" || s=="N")
            return false;
        cout<<"Error: type y or n."<<endl;
    }
}

bool isDigits(string s){
    if(s=="")
        return false;
    for(int i=0;i<s.size();i++){
        if(s[i]<'0' || s[i]>'9')
            return false;
    }
    return true;
}

void runWithRetry(void (*action)()){
    while(true){
        try{
            action();
            return;
        }
        catch(exception& e){
            cout<<"Error: "<<e.what()<<endl;
            if(!confirm("Try again?"))
                return;
        }
    }
}

vector<string> splitLine(string line){
    vector<string> parts;
    string part="";
    for(int i=0;i<line.size();i++){
        if(line[i]=='|'){
            parts.push_back(part);
            part="";
        }
        else{
            part+=line[i];
        }
    }
    parts.push_back(part);
    return parts;
}

bool readLines(string filename,vector<string>& lines){
    ifstream in(filename);
    if(!in){
        cout<<"Note: "<<filename<<" not found (skipped)."<<endl;
        return false;
    }
    string line;
    while(getline(in,line)){
        if(line!="")
            lines.push_back(line);
    }
    return true;
}

void loadSampleProducts(){
    products.push_back(Product(101,"Pen","Stationery",10,6,50,10,1));
    products.push_back(Product(102,"Notebook","Stationery",45,30,8,10,1));
    products.push_back(Product(103,"Rice 1kg","Grocery",60,48,100,20,2));
    products.push_back(Product(104,"Tea 250g","Grocery",120,95,5,15,2));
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
    int getSupplierID(){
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
    void addSupplier(vector<Supplier>& list){
        for(int i=0;i<list.size();i++){
            if(list[i].supplierID==this->supplierID)
                throw runtime_error("Supplier ID already exists");
        }
        list.push_back(*this);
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
        return to_string(supplierID)==keyword || name.find(keyword)!=string::npos;
    }
    void displaySupplier(){
        cout<<left<<setw(6)<<supplierID<<setw(22)<<name<<setw(14)<<phone<<address<<endl;
    }
};

vector<Supplier> suppliers;

Supplier* findSupplier(int id){
    for(int i=0;i<suppliers.size();i++){
        if(suppliers[i].getSupplierID()==id)
            return &suppliers[i];
    }
    return nullptr;
}

class PurchaseItem{
private:
    int productID;
    int quantity;
    double unitCost;
public:
    PurchaseItem(int productID,int quantity,double unitCost){
        if(productID<=0)
            throw runtime_error("Product ID should be positive");
        if(quantity<=0)
            throw runtime_error("quantity should be positive");
        if(unitCost<0)
            throw runtime_error("Unit cost cannot be negative");
        this->productID=productID;
        this->quantity=quantity;
        this->unitCost=unitCost;
    }
    int getProductID(){
        return productID;
    }
    int getQuantity(){
        return quantity;
    }
    double getUnitCost(){
        return unitCost;
    }
    double calculateSubtotal(){
        return quantity*unitCost;
    }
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
        receivedDate=d;
    }
    vector<PurchaseItem>& getItems(){
        return items;
    }
    void addItem(int productID,int quantity,double unitCost){
        if(findProduct(productID)==NULL)
            throw runtime_error("Product not found.");
        items.push_back(PurchaseItem(productID,quantity,unitCost));
    }
    void loadItem(int productID,int quantity,double unitCost){
        items.push_back(PurchaseItem(productID,quantity,unitCost));
    }
    double calculateTotal(){
        double total=0;
        for(int i=0;i<items.size();i++)
            total+=items[i].calculateSubtotal();
        return total;
    }
    void createPurchase(vector<Purchase>& list){
        if(items.size()==0)
            throw runtime_error("A purchase needs at least one item.");
        if(findSupplier(supplierID)==NULL)
            throw runtime_error("Supplier not found.");
        for(int i=0;i<list.size();i++){
            if(list[i].id==id)
                throw runtime_error("Purchase ID already exists.");
        }
        list.push_back(*this);
    }
    void process(){
        if(status!="Pending")
            throw runtime_error("Only a pending purchase can be received.");
        for(int i=0;i<items.size();i++){
            if(findProduct(items[i].getProductID())==NULL)
                throw runtime_error("Product not found.");
        }
        for(int i=0;i<items.size();i++){
            findProduct(items[i].getProductID())->addStock(items[i].getQuantity());
        }
        status="Received";
    }
    void recordReceipt(string date){
        process();
        receivedDate=date;
    }
    void cancelPurchase(){
        if(status!="Pending")
            throw runtime_error("Only a pending purchase can be cancelled.");
        status="Cancelled";
    }
    void display(){
        cout<<"Purchase #"<<id<<"  ordered "<<date<<"  expected "<<expectedDate
            <<"  received "<<(receivedDate==""?"-":receivedDate)
            <<"  ["<<status<<"]  supplier "<<supplierID<<endl;
        for(int i=0;i<items.size();i++){
            cout<<"   product "<<items[i].getProductID()<<"  x"<<items[i].getQuantity()
                <<"  @ "<<items[i].getUnitCost()<<endl;
        }
        cout<<"   Total: "<<fixed<<setprecision(2)<<calculateTotal()<<endl;
    }
};

vector<Purchase> purchases;

Purchase* findPurchase(int id){
    for(int i=0;i<purchases.size();i++){
        if(purchases[i].getId()==id)
            return &purchases[i];
    }
    return NULL;
}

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
        return adjustmentID;
    }
    int getProductID(){
        return productID;
    }
    int getQuantityChange(){
        return quantityChange;
    }
    string getReason(){
        return reason;
    }
    string getDate(){
        return adjustmentDate;
    }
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
        if(quantityChange>0)
            p->addStock(quantityChange);
        else
            p->reduceStock(-quantityChange);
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
        if(purchases[i].getStatus()=="Received")
            received+=purchases[i].calculateTotal();
    }
    cout<<"Total value of received purchases: "<<fixed<<setprecision(2)<<received<<endl;
}

void Report::generateLowStockReport(){
    reportType="Low stock";
    cout<<endl<<"--- Low-stock report ("<<reportDate<<") ---"<<endl;
    int found=0;
    for(int i=0;i<products.size();i++){
        if(products[i].isLowStock()){
            if(found==0)
                printProductHeader();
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
    if(products.size()==0){
        cout<<"No products yet."<<endl;
        return;
    }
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

void viewSuppliers(){
    cout<<endl<<"--- All suppliers ---"<<endl;
    if(suppliers.size()==0){
        cout<<"No suppliers yet."<<endl;
        return;
    }
    cout<<left<<setw(6)<<"ID"<<setw(22)<<"Name"<<setw(14)<<"Phone"<<"Address"<<endl;
    cout<<string(60,'-')<<endl;
    for(int i=0;i<suppliers.size();i++)
        suppliers[i].displaySupplier();
}

void registerSupplierMenu(){
    int id=readInt("Supplier ID: ",1,99999);
    if(findSupplier(id)!=NULL)
        throw runtime_error("Supplier ID "+to_string(id)+" already exists.");
    string name=readString("Name: ");
    string phone=readString("Phone (10 digits): ");
    string address=readString("Address: ");
    Supplier s(id,name,phone,address);
    s.addSupplier(suppliers);
    cout<<"Supplier registered."<<endl;
}

void searchSupplierMenu(){
    string keyword=readString("Enter supplier ID or name to search: ");
    int found=0;
    for(int i=0;i<suppliers.size();i++){
        if(suppliers[i].searchSupplier(keyword)){
            suppliers[i].displaySupplier();
            found++;
        }
    }
    if(found==0)
        cout<<"No supplier found for '"<<keyword<<"'."<<endl;
}

void updateSupplierMenu(){
    int id=readInt("Supplier ID to update: ",1,99999);
    Supplier* s=findSupplier(id);
    if(s==NULL)
        throw runtime_error("Supplier not found.");
    s->displaySupplier();
    string name=readString("New name: ");
    string phone=readString("New phone (10 digits): ");
    string address=readString("New address: ");
    s->updateSupplier(name,phone,address);
    cout<<"Supplier updated."<<endl;
}

void mapProductToSupplierMenu(){
    int productID=readInt("Product ID: ",1,99999);
    Product* p=findProduct(productID);
    if(p==NULL)
        throw runtime_error("Product not found.");
    int supplierID=readInt("Supplier ID: ",1,99999);
    Supplier* s=findSupplier(supplierID);
    if(s==NULL)
        throw runtime_error("Supplier not found.");
    p->setSupplierID(supplierID);
    cout<<p->getName()<<" is now supplied by "<<s->getName()<<"."<<endl;
}

void createPurchaseOrderMenu(){
    int supplierID=readInt("Supplier ID: ",1,99999);
    if(findSupplier(supplierID)==NULL)
        throw runtime_error("Supplier not found.");
    string expected=readDate("Expected delivery date");
    if(dateKey(expected)<dateKey(currentDate))
        throw runtime_error("Expected date cannot be before today ("+currentDate+").");
    Purchase po(purchases.size()+1,currentDate,expected,supplierID);
    while(true){
        try{
            int productID=readInt("Product ID: ",1,99999);
            int qty=readInt("Quantity: ",1,1000000);
            double cost=readDouble("Unit cost: ",0,1000000);
            po.addItem(productID,qty,cost);
            cout<<"Item added."<<endl;
        }
        catch(exception& e){
            cout<<"Error: "<<e.what()<<endl;
            if(!confirm("Try again?"))
                break;
            continue;
        }
        if(!confirm("Add another item?"))
            break;
    }
    po.createPurchase(purchases);
    cout<<"Purchase order #"<<po.getId()<<" created (Pending). Total: "
        <<fixed<<setprecision(2)<<po.calculateTotal()<<endl;
}

void recordStockReceiptMenu(){
    cout<<endl<<"Pending purchases:"<<endl;
    int pending=0;
    for(int i=0;i<purchases.size();i++){
        if(purchases[i].getStatus()=="Pending"){
            purchases[i].display();
            pending++;
        }
    }
    if(pending==0){
        cout<<"No pending purchases."<<endl;
        return;
    }
    int id=readInt("Purchase ID to receive: ",1,999999);
    Purchase* p=findPurchase(id);
    if(p==NULL)
        throw runtime_error("Purchase not found.");
    p->recordReceipt(currentDate);
    cout<<"Stock received and updated."<<endl;
}

void cancelPurchaseMenu(){
    int id=readInt("Purchase ID to cancel: ",1,999999);
    Purchase* p=findPurchase(id);
    if(p==NULL)
        throw runtime_error("Purchase not found.");
    p->cancelPurchase();
    cout<<"Purchase cancelled."<<endl;
}

void viewPurchaseHistory(){
    cout<<endl<<"--- Purchase history ---"<<endl;
    if(purchases.size()==0){
        cout<<"No purchases recorded."<<endl;
        return;
    }
    for(int i=0;i<purchases.size();i++)
        purchases[i].display();
}

void adjustStockMenu(){
    int id=readInt("Product ID: ",1,99999);
    Product* p=findProduct(id);
    if(p==NULL)
        throw runtime_error("Product not found.");
    cout<<p->getName()<<" - current stock: "<<p->getQuantity()<<endl;
    int change=readInt("Change (+ to add, - to remove): ",-1000000,1000000);
    string reason=readString("Reason: ");
    StockAdjustment a(adjustments.size()+1,id,change,reason,currentDate);
    a.adjustStock();
    adjustments.push_back(a);
    cout<<"Stock adjusted. New stock: "<<p->getQuantity()<<endl;
}

void viewAdjustmentHistory(){
    cout<<endl<<"--- Adjustment history ---"<<endl;
    if(adjustments.size()==0){
        cout<<"No adjustments recorded."<<endl;
        return;
    }
    for(int i=0;i<adjustments.size();i++)
        adjustments[i].display();
}

void productMenu(){
    while(true){
        cout<<endl<<"--- PRODUCTS ---"<<endl;
        cout<<"1. Add product"<<endl;
        cout<<"2. Update product"<<endl;
        cout<<"3. View products"<<endl;
        cout<<"4. Search product"<<endl;
        cout<<"0. Back"<<endl;
        int c=readInt("Choice: ",0,4);
        if(c==1)
            runWithRetry(addProductMenu);
        else if(c==2)
            runWithRetry(updateProductMenu);
        else if(c==3)
            viewProducts();
        else if(c==4)
            searchProductMenu();
        else
            return;
    }
}

void supplierMenu(){
    while(true){
        cout<<endl<<"--- SUPPLIERS ---"<<endl;
        cout<<"1. Register supplier"<<endl;
        cout<<"2. Search supplier"<<endl;
        cout<<"3. Update supplier"<<endl;
        cout<<"4. Map product to supplier"<<endl;
        cout<<"5. View suppliers"<<endl;
        cout<<"0. Back"<<endl;
        int c=readInt("Choice: ",0,5);
        if(c==1)
            runWithRetry(registerSupplierMenu);
        else if(c==2)
            searchSupplierMenu();
        else if(c==3)
            runWithRetry(updateSupplierMenu);
        else if(c==4)
            runWithRetry(mapProductToSupplierMenu);
        else if(c==5)
            viewSuppliers();
        else
            return;
    }
}

void purchaseMenu(){
    while(true){
        cout<<endl<<"--- PURCHASES ---"<<endl;
        cout<<"1. Create purchase order"<<endl;
        cout<<"2. Record stock receipt"<<endl;
        cout<<"3. Cancel purchase"<<endl;
        cout<<"4. View purchase history"<<endl;
        cout<<"0. Back"<<endl;
        int c=readInt("Choice: ",0,4);
        if(c==1)
            runWithRetry(createPurchaseOrderMenu);
        else if(c==2)
            runWithRetry(recordStockReceiptMenu);
        else if(c==3)
            runWithRetry(cancelPurchaseMenu);
        else if(c==4)
            viewPurchaseHistory();
        else
            return;
    }
}

void adjustmentMenu(){
    while(true){
        cout<<endl<<"--- STOCK ADJUSTMENT ---"<<endl;
        cout<<"1. Adjust stock"<<endl;
        cout<<"2. View adjustment history"<<endl;
        cout<<"0. Back"<<endl;
        int c=readInt("Choice: ",0,2);
        if(c==1)
            runWithRetry(adjustStockMenu);
        else if(c==2)
            viewAdjustmentHistory();
        else
            return;
    }
}

void loadSampleSuppliers(){
    suppliers.push_back(Supplier(1,"Sharma Traders","9876500001","Chennai"));
    suppliers.push_back(Supplier(2,"Kumar Wholesale","9876500002","Madurai"));
}

struct ProductRecord{
    int id;
    char name[30];
    char category[20];
    double unitPrice;
    double costPrice;
    int quantity;
    int reorderLevel;
    int supplierID;
};

void saveProducts(){
    ofstream out("products.dat",ios::binary);
    if(!out)
        throw runtime_error("Cannot open products.dat for writing");
    for(int i=0;i<products.size();i++){
        ProductRecord r;
        memset(&r,0,sizeof(r));
        r.id=products[i].getProductID();
        strncpy(r.name,products[i].getName().c_str(),sizeof(r.name)-1);
        strncpy(r.category,products[i].getCategory().c_str(),sizeof(r.category)-1);
        r.unitPrice=products[i].getUnitPrice();
        r.costPrice=products[i].getCostPrice();
        r.quantity=products[i].getQuantity();
        r.reorderLevel=products[i].getReorderLevel();
        r.supplierID=products[i].getSupplierID();
        out.write((char*)&r,sizeof(r));
    }
    if(!out)
        throw runtime_error("Error while writing products.dat");
}

void loadProducts(){
    products.clear();
    ifstream in("products.dat",ios::binary);
    if(!in){
        cout<<"Note: products.dat not found (skipped)."<<endl;
        return;
    }
    ProductRecord r;
    try{
        while(in.read((char*)&r,sizeof(r))){
            products.push_back(Product(r.id,r.name,r.category,r.unitPrice,r.costPrice,r.quantity,r.reorderLevel,r.supplierID));
        }
        if(in.gcount()!=0)
            throw runtime_error("the file ends in the middle of a record");
    }
    catch(exception& e){
        products.clear();
        throw runtime_error(string("products.dat is corrupt (")+e.what()+")");
    }
}

void saveSuppliers(){
    ofstream out("suppliers.txt");
    if(!out)
        throw runtime_error("Cannot open suppliers.txt for writing");
    for(int i=0;i<suppliers.size();i++){
        out<<suppliers[i].getSupplierID()<<"|"<<suppliers[i].getName()<<"|"
           <<suppliers[i].getPhone()<<"|"<<suppliers[i].getAddress()<<"\n";
    }
    if(!out)
        throw runtime_error("Error while writing suppliers.txt");
}

void loadSuppliers(){
    suppliers.clear();
    vector<string> lines;
    if(!readLines("suppliers.txt",lines))
        return;
    try{
        for(int i=0;i<lines.size();i++){
            vector<string> f=splitLine(lines[i]);
            if(f.size()!=4)
                throw runtime_error("wrong number of fields");
            suppliers.push_back(Supplier(stoi(f[0]),f[1],f[2],f[3]));
        }
    }
    catch(exception& e){
        suppliers.clear();
        throw runtime_error(string("suppliers.txt is corrupt (")+e.what()+")");
    }
}

void savePurchases(){
    ofstream out("purchases.txt");
    if(!out)
        throw runtime_error("Cannot open purchases.txt for writing");
    out<<fixed<<setprecision(2);
    for(int i=0;i<purchases.size();i++){
        Purchase& p=purchases[i];
        vector<PurchaseItem>& items=p.getItems();
        out<<p.getId()<<"|"<<p.getDate()<<"|"<<p.getExpectedDate()<<"|"
           <<(p.getReceivedDate()==""?"-":p.getReceivedDate())<<"|"
           <<p.getSupplierID()<<"|"<<p.getStatus()<<"|"<<items.size();
        for(int j=0;j<items.size();j++){
            out<<"|"<<items[j].getProductID()<<"|"<<items[j].getQuantity()
               <<"|"<<items[j].getUnitCost();
        }
        out<<"\n";
    }
    if(!out)
        throw runtime_error("Error while writing purchases.txt");
}

void loadPurchases(){
    purchases.clear();
    vector<string> lines;
    if(!readLines("purchases.txt",lines))
        return;
    try{
        for(int i=0;i<lines.size();i++){
            vector<string> f=splitLine(lines[i]);
            int n=stoi(f.at(6));
            if(f.size()!=7+3*n)
                throw runtime_error("wrong number of fields");
            Purchase po(stoi(f[0]),f[1],f[2],stoi(f[4]));
            for(int k=0;k<n;k++){
                po.loadItem(stoi(f[7+3*k]),stoi(f[8+3*k]),stod(f[9+3*k]));
            }
            po.setReceivedDate(f[3]=="-"?"":f[3]);
            po.setStatus(f[5]);
            purchases.push_back(po);
        }
    }
    catch(exception& e){
        purchases.clear();
        throw runtime_error(string("purchases.txt is corrupt (")+e.what()+")");
    }
}

void saveAdjustments(){
    ofstream out("adjustments.txt");
    if(!out)
        throw runtime_error("Cannot open adjustments.txt for writing");
    for(int i=0;i<adjustments.size();i++){
        out<<adjustments[i].getAdjustmentID()<<"|"<<adjustments[i].getProductID()<<"|"
           <<adjustments[i].getQuantityChange()<<"|"<<adjustments[i].getReason()<<"|"
           <<adjustments[i].getDate()<<"\n";
    }
    if(!out)
        throw runtime_error("Error while writing adjustments.txt");
}

void loadAdjustments(){
    adjustments.clear();
    vector<string> lines;
    if(!readLines("adjustments.txt",lines))
        return;
    try{
        for(int i=0;i<lines.size();i++){
            vector<string> f=splitLine(lines[i]);
            if(f.size()!=5)
                throw runtime_error("wrong number of fields");
            adjustments.push_back(StockAdjustment(stoi(f[0]),stoi(f[1]),stoi(f[2]),f[3],f[4]));
        }
    }
    catch(exception& e){
        adjustments.clear();
        throw runtime_error(string("adjustments.txt is corrupt (")+e.what()+")");
    }
}

void saveStockData(){
    saveProducts();
    saveSuppliers();
    savePurchases();
    saveAdjustments();
}

void loadStockData(){
    try{
        loadProducts();
    }
    catch(exception& e){
        cout<<"Load error: "<<e.what()<<endl;
    }
    try{
        loadSuppliers();
    }
    catch(exception& e){
        cout<<"Load error: "<<e.what()<<endl;
    }
    try{
        loadPurchases();
    }
    catch(exception& e){
        cout<<"Load error: "<<e.what()<<endl;
    }
    try{
        loadAdjustments();
    }
    catch(exception& e){
        cout<<"Load error: "<<e.what()<<endl;
    }
}
class SaleItem {
private:
    int productID;
    int quantity;
    double unitPrice;
    double discount;      // percent, 0 to 100

public:
    SaleItem(int productID, int quantity, double unitPrice, double discount) {
        if (quantity <= 0) throw runtime_error("Quantity must be greater than 0.");
        if (discount < 0 || discount > 100) throw runtime_error("Discount must be between 0 and 100.");
        this->productID = productID;
        this->quantity = quantity;
        this->unitPrice = unitPrice;
        this->discount = discount;
    }
    int getProductID()    { return productID; }
    int getQuantity()     { return quantity; }
    double getUnitPrice() { return unitPrice; }
    double getDiscount()  { return discount; }

    double calculateSubtotal() {
        double gross = quantity * unitPrice;
        return gross - gross * discount / 100;
    }
};

// ---------- Sale (child of Transaction) ----------
// Transaction gives us: id (= saleID), date (= saleDate), status
class Sale : public Transaction {
private:
    vector<SaleItem> items;
    double discount;       // percent off the whole bill
    double finalTotal;

public:
    Sale(int saleID, string saleDate, double discount) : Transaction(saleID, saleDate, "Pending") {
        if (discount < 0 || discount > 100) throw runtime_error("Discount must be between 0 and 100.");
        this->discount = discount;
        this->finalTotal = 0;
    }

    vector<SaleItem>& getItems() { return items; }
    double getDiscount() { return discount; }

    // used when loading from file
    void loadItem(int productID, int quantity, double unitPrice, double itemDiscount) {
        items.push_back(SaleItem(productID, quantity, unitPrice, itemDiscount));
    }

    // How many units of this product are on the bill
    int getQuantityOnBill(int productID) {
        int total = 0;
        for (int i = 0; i < items.size(); i++) {
            if (items[i].getProductID() == productID) total += items[i].getQuantity();
        }
        return total;
    }

    // Adds a line. Checks stock but does NOT reduce it yet.
    void addItem(int productID, int quantity, double itemDiscount = 0) {
        if (status != "Pending") throw runtime_error("Cannot change a " + status + " sale.");
        Product* p = findProduct(productID);
        if (p == NULL) throw runtime_error("Product not found.");
        if (quantity <= 0) throw runtime_error("Quantity must be greater than 0.");
        if (!p->checkStock(quantity + getQuantityOnBill(productID)))
            throw runtime_error("Not enough stock for " + p->getName() +
                                " (available: " + to_string(p->getQuantity()) + ")");
        items.push_back(SaleItem(productID, quantity, p->getUnitPrice(), itemDiscount));
    }

    double calculateTotals() {
        double subtotal = 0;
        for (int i = 0; i < items.size(); i++) subtotal += items[i].calculateSubtotal();
        finalTotal = subtotal - subtotal * discount / 100;
        return finalTotal;
    }

    // Saves this sale in the list (still Pending, stock not changed)
    void createSale(vector<Sale>& list) {
        if (items.size() == 0) throw runtime_error("The bill is empty.");
        for (int i = 0; i < list.size(); i++) {
            if (list[i].id == id) throw runtime_error("Sale ID already exists.");
        }
        calculateTotals();
        list.push_back(*this);
    }

    // process() = confirm the sale. Stock goes down only now.
    void process() {
        if (status != "Pending") throw runtime_error("This sale is already " + status + ".");
        if (items.size() == 0) throw runtime_error("The bill is empty.");
        // check everything first, so nothing changes if one item fails
        for (int i = 0; i < items.size(); i++) {
            Product* p = findProduct(items[i].getProductID());
            if (p == NULL || getQuantityOnBill(items[i].getProductID()) > p->getQuantity())
                throw runtime_error("Not enough stock to confirm this sale.");
        }
        for (int i = 0; i < items.size(); i++) {
            findProduct(items[i].getProductID())->reduceStock(items[i].getQuantity());
        }
        calculateTotals();
        status = "Completed";
    }

    void confirmSale() { process(); }

    void cancelSale() {
        if (status != "Pending") throw runtime_error("Only a pending sale can be cancelled.");
        status = "Cancelled";
    }

    void display() {
        cout << endl << "---- SALE #" << id << " (" << date << ") " << status << " ----" << endl;
        for (int i = 0; i < items.size(); i++) {
            Product* p = findProduct(items[i].getProductID());
            cout << "  " << (p == NULL ? "product " + to_string(items[i].getProductID()) : p->getName())
                 << "  x" << items[i].getQuantity() << "  @ " << items[i].getUnitPrice();
            if (items[i].getDiscount() > 0) cout << "  (-" << items[i].getDiscount() << "%)";
            cout << endl;
        }
        cout << fixed << setprecision(2);
        cout << "  Bill discount: " << discount << "%" << endl;
        cout << "  TOTAL: " << calculateTotals() << endl;
    }
};
vector<Sale> sales;

Sale* findSale(int id) {
    for (int i = 0; i < sales.size(); i++) {
        if (sales[i].getId() == id) return &sales[i];
    }
    return NULL;
}

// ---------- Invoice ----------
class Invoice {
private:
    int invoiceID;
    string invoiceDate;
    int saleID;
    double totalAmount;

public:
    Invoice(int invoiceID, string invoiceDate) {
        this->invoiceID = invoiceID;
        this->invoiceDate = invoiceDate;
        this->saleID = 0;
        this->totalAmount = 0;
    }

    int getInvoiceID()      { return invoiceID; }
    string getInvoiceDate() { return invoiceDate; }
    int getSaleID()         { return saleID; }
    double getTotalAmount() { return totalAmount; }
    void restore(int saleID, double totalAmount) {       // used when loading from file
        this->saleID = saleID;
        this->totalAmount = totalAmount;
    }

    // An invoice can only be made for a completed sale
    void generateInvoice(Sale& sale) {
        if (sale.getStatus() != "Completed")
            throw runtime_error("An invoice needs a completed sale.");
        saleID = sale.getId();
        totalAmount = sale.calculateTotals();
    }

    void displayInvoice() {
        Sale* s = findSale(saleID);
        if (s == NULL) throw runtime_error("Sale for this invoice not found.");
        cout << endl << "=========== INVOICE #" << invoiceID << " (" << invoiceDate << ") ===========";
        s->display();
        cout << "  Amount due: " << fixed << setprecision(2) << totalAmount << endl;
    }
};
vector<Invoice> invoices;

Invoice* findInvoiceForSale(int saleID) {
    for (int i = 0; i < invoices.size(); i++) {
        if (invoices[i].getSaleID() == saleID) return &invoices[i];
    }
    return NULL;
}

// ---------- ReturnRecord (child of Transaction) ----------
// Transaction gives us: id (= returnID), date (= returnDate), status
class ReturnRecord : public Transaction {
private:
    int saleID;
    int productID;
    int quantity;
    string reason;
    string condition;     // "Restockable" or "Damaged"

public:
    ReturnRecord(int returnID, string returnDate, int saleID, int productID,
                 int quantity, string reason, string condition)
        : Transaction(returnID, returnDate, "Pending") {
        if (quantity <= 0) throw runtime_error("Quantity must be greater than 0.");
        if (reason == "") throw runtime_error("A reason is required.");
        if (condition != "Restockable" && condition != "Damaged")
            throw runtime_error("Condition must be Restockable or Damaged.");
        this->saleID = saleID;
        this->productID = productID;
        this->quantity = quantity;
        this->reason = reason;
        this->condition = condition;
    }

    int getSaleID()       { return saleID; }
    int getProductID()    { return productID; }
    int getQuantity()     { return quantity; }
    string getReason()    { return reason; }
    string getCondition() { return condition; }

    bool checkCondition() { return condition == "Restockable"; }

    // Saves the return in the list after checking it against the sale
    void recordReturn(vector<ReturnRecord>& list) {
        for (int i = 0; i < list.size(); i++) {
            if (list[i].id == id) throw runtime_error("Return ID already exists.");
        }
        Sale* s = findSale(saleID);
        if (s == NULL) throw runtime_error("Sale not found.");
        if (s->getStatus() != "Completed") throw runtime_error("Only a completed sale can have returns.");
        int sold = s->getQuantityOnBill(productID);
        if (sold == 0) throw runtime_error("That product is not on this sale.");

        int alreadyReturned = 0;
        for (int i = 0; i < list.size(); i++) {
            if (list[i].saleID == saleID && list[i].productID == productID)
                alreadyReturned += list[i].quantity;
        }
        if (quantity + alreadyReturned > sold)
            throw runtime_error("Cannot return more than was sold (sold: " + to_string(sold) +
                                ", already returned: " + to_string(alreadyReturned) + ")");
        list.push_back(*this);
    }

    // process() = finish the return. Restockable goods go back to stock.
    void process() {
        if (status != "Pending") throw runtime_error("This return is already " + status + ".");
        if (checkCondition()) {
            Product* p = findProduct(productID);
            if (p == NULL) throw runtime_error("Product not found.");
            p->addStock(quantity);
        }
        status = "Completed";
    }
    void processReturn() { process(); }

    void display() {
        Transaction::display();
        cout << "   sale " << saleID << ", product " << productID << ", qty " << quantity
             << ", " << condition << ", reason: " << reason << endl;
    }
};
vector<ReturnRecord> returns;

// ---------- Reports written by Person 2 ----------
void Report::generateSalesReport() {
    reportType = "Sales";
    cout << endl << "--- Sales report (" << reportDate << ") ---" << endl;
    double revenue = 0;
    int count = 0;
    for (int i = 0; i < sales.size(); i++) {
        if (sales[i].getStatus() == "Completed") {
            cout << "Sale #" << sales[i].getId() << "  " << sales[i].getDate()
                 << "  total " << fixed << setprecision(2) << sales[i].calculateTotals() << endl;
            revenue += sales[i].calculateTotals();
            count++;
        }
    }
    if (count == 0) {
        cout << "No completed sales." << endl;
        return;
    }
    cout << "Completed sales: " << count << "   Revenue: " << revenue << endl;

    cout << "Revenue by product (before bill discount):" << endl;
    for (int p = 0; p < products.size(); p++) {
        double productRevenue = 0;
        for (int i = 0; i < sales.size(); i++) {
            if (sales[i].getStatus() != "Completed") continue;
            vector<SaleItem>& items = sales[i].getItems();
            for (int j = 0; j < items.size(); j++) {
                if (items[j].getProductID() == products[p].getProductID())
                    productRevenue += items[j].calculateSubtotal();
            }
        }
        if (productRevenue > 0)
            cout << "   " << products[p].getName() << ": " << productRevenue << endl;
    }
}

// Profit estimate = revenue - (cost price x quantity sold)
void Report::generateProfitReport() {
    reportType = "Profit";
    cout << endl << "--- Profit estimate (" << reportDate << ") ---" << endl;
    double revenue = 0, cost = 0;
    for (int i = 0; i < sales.size(); i++) {
        if (sales[i].getStatus() != "Completed") continue;
        revenue += sales[i].calculateTotals();
        vector<SaleItem>& items = sales[i].getItems();
        for (int j = 0; j < items.size(); j++) {
            Product* p = findProduct(items[j].getProductID());
            if (p != NULL) cost += items[j].getQuantity() * p->getCostPrice();
        }
    }
    cout << fixed << setprecision(2);
    cout << "Revenue: " << revenue << endl;
    cout << "Cost of goods sold: " << cost << endl;
    cout << "Estimated profit: " << revenue - cost << endl;
}

// ---------- Sort products by sales or revenue ----------
struct ProductSales {
    string name;
    int quantitySold;
    double revenue;
};

// Two comparison functions. sort() will use whichever one we hand it (function pointer).
bool compareByQuantity(ProductSales a, ProductSales b) { return a.quantitySold > b.quantitySold; }
bool compareByRevenue(ProductSales a, ProductSales b)  { return a.revenue > b.revenue; }

void sortProductsMenu() {
    cout << "1. Sort by quantity sold" << endl;
    cout << "2. Sort by revenue" << endl;
    int choice = readInt("Choice: ", 1, 2);

    vector<ProductSales> list;
    for (int p = 0; p < products.size(); p++) {
        ProductSales ps;
        ps.name = products[p].getName();
        ps.quantitySold = 0;
        ps.revenue = 0;
        for (int i = 0; i < sales.size(); i++) {
            if (sales[i].getStatus() != "Completed") continue;
            vector<SaleItem>& items = sales[i].getItems();
            for (int j = 0; j < items.size(); j++) {
                if (items[j].getProductID() == products[p].getProductID()) {
                    ps.quantitySold += items[j].getQuantity();
                    ps.revenue += items[j].calculateSubtotal();
                }
            }
        }
        list.push_back(ps);
    }
    if (list.size() == 0) {
        cout << "No products yet." << endl;
        return;
    }

    bool (*compare)(ProductSales, ProductSales);
    if (choice == 1) compare = compareByQuantity;
    else compare = compareByRevenue;
    sort(list.begin(), list.end(), compare);

    cout << endl << "--- Products ranked by " << (choice == 1 ? "quantity sold" : "revenue") << " ---" << endl;
    cout << left << setw(5) << "Rank" << setw(20) << "Product" << right << setw(10) << "Sold"
         << setw(12) << "Revenue" << endl;
    cout << string(47, '-') << endl;
    for (int i = 0; i < list.size(); i++) {
        cout << left << setw(5) << i + 1 << setw(20) << list[i].name << right << setw(10)
             << list[i].quantitySold << fixed << setprecision(2) << setw(12) << list[i].revenue << endl;
    }
}

// ---------- Use-case functions: Sales, invoices, returns ----------
void generateInvoiceFor(int saleID) {
    Sale* s = findSale(saleID);
    if (s == NULL) throw runtime_error("Sale not found.");
    Invoice* existing = findInvoiceForSale(saleID);
    if (existing != NULL) {
        cout << "An invoice already exists for this sale (no duplicate created)." << endl;
        existing->displayInvoice();
        return;
    }
    Invoice inv(invoices.size() + 1, currentDate);
    inv.generateInvoice(*s);              // throws if the sale is not completed
    invoices.push_back(inv);
    invoices.back().displayInvoice();
}

void generateInvoiceMenu() {
    int id = readInt("Sale ID: ", 1, 999999);
    generateInvoiceFor(id);
}

void processSaleMenu() {
    double discount = readDouble("Bill discount % (0 for none): ", 0, 100);
    Sale sale(sales.size() + 1, currentDate, discount);

    cout << "Add items to the bill." << endl;
    while (true) {
        try {
            int productID = readInt("Product ID: ", 1, 99999);
            Product* p = findProduct(productID);
            if (p == NULL) throw runtime_error("Product not found.");
            cout << p->getName() << "  price " << p->getUnitPrice()
                 << "  in stock " << p->getQuantity() << endl;
            int qty = readInt("Quantity: ", 1, 1000000);
            double itemDiscount = readDouble("Item discount % (0 for none): ", 0, 100);
            sale.addItem(productID, qty, itemDiscount);
            cout << "Item added." << endl;
        } catch (exception& e) {
            cout << "Error: " << e.what() << endl;
        }
        if (!confirm("Add another item?")) break;
    }

    if (sale.getItems().size() == 0) {
        cout << "The bill is empty. Sale cancelled." << endl;
        return;
    }

    sale.display();
    if (!confirm("Confirm this sale?")) {
        cout << "Sale cancelled. Stock unchanged." << endl;
        return;
    }

    sale.createSale(sales);                       // saved as Pending
    Sale* stored = findSale(sale.getId());
    try {
        stored->confirmSale();                    // stock goes down here
    } catch (exception& e) {
        stored->cancelSale();                     // keep the record, mark it Cancelled
        throw;                                    // pass the same error up to the menu
    }
    cout << "Sale confirmed. Stock updated." << endl;
    if (confirm("Generate invoice now?")) generateInvoiceFor(stored->getId());
}

void viewSalesHistory() {
    cout << endl << "--- Sales history ---" << endl;
    if (sales.size() == 0) {
        cout << "No sales recorded." << endl;
        return;
    }
    for (int i = 0; i < sales.size(); i++) {
        cout << "Sale #" << sales[i].getId() << "  " << sales[i].getDate() << "  ["
             << sales[i].getStatus() << "]  total " << fixed << setprecision(2)
             << sales[i].calculateTotals()
             << (findInvoiceForSale(sales[i].getId()) != NULL ? "  (invoiced)" : "") << endl;
    }
}

void recordReturnMenu() {
    int saleID = readInt("Sale ID: ", 1, 999999);
    int productID = readInt("Product ID: ", 1, 99999);
    int qty = readInt("Quantity returned: ", 1, 1000000);
    string reason = readString("Reason: ");
    int c = readInt("Condition: 1. Restockable  2. Damaged: ", 1, 2);
    string condition = (c == 1) ? "Restockable" : "Damaged";

    ReturnRecord r(returns.size() + 1, currentDate, saleID, productID, qty, reason, condition);
    r.recordReturn(returns);
    returns.back().processReturn();
    if (c == 1) cout << "Return recorded. Goods added back to stock." << endl;
    else cout << "Return recorded. Damaged goods are not added to stock." << endl;
}

void viewReturns() {
    cout << endl << "--- Returns ---" << endl;
    if (returns.size() == 0) {
        cout << "No returns recorded." << endl;
        return;
    }
    for (int i = 0; i < returns.size(); i++) returns[i].display();
}

// ---------- Menus (Person 2) ----------
void salesMenu() {
    while (true) {
        cout << endl << "--- SALES AND BILLING ---" << endl;
        cout << "1. Process sale" << endl;
        cout << "2. Generate invoice" << endl;
        cout << "3. View sales history" << endl;
        cout << "0. Back" << endl;
        int c = readInt("Choice: ", 0, 3);
        if (c == 1) processSaleMenu();
        else if (c == 2) runWithRetry(generateInvoiceMenu);
        else if (c == 3) viewSalesHistory();
        else return;
    }
}

void returnsMenu() {
    while (true) {
        cout << endl << "--- CUSTOMER RETURNS ---" << endl;
        cout << "1. Record customer return" << endl;
        cout << "2. View returns" << endl;
        cout << "0. Back" << endl;
        int c = readInt("Choice: ", 0, 2);
        if (c == 1) runWithRetry(recordReturnMenu);
        else if (c == 2) viewReturns();
        else return;
    }
}

void reportsMenu() {
    Report report(currentDate);
    while (true) {
        cout << endl << "--- REPORTS ---" << endl;
        cout << "1. Sales report" << endl;
        cout << "2. Purchase report" << endl;
        cout << "3. Low-stock report" << endl;
        cout << "4. Stock valuation" << endl;
        cout << "5. Profit estimate" << endl;
        cout << "6. Sort products by sales or revenue" << endl;
        cout << "0. Back" << endl;
        int c = readInt("Choice: ", 0, 6);
        if (c == 1) report.generateSalesReport();
        else if (c == 2) report.generatePurchaseReport();
        else if (c == 3) report.generateLowStockReport();
        else if (c == 4) report.generateStockValuation();
        else if (c == 5) report.generateProfitReport();
        else if (c == 6) sortProductsMenu();
        else return;
    }
}

// ---------- Save / load: sales files ----------
// sale line: id|date|discount|status|itemCount|pid|qty|unitPrice|itemDiscount|...
void saveSales() {
    ofstream out("sales.txt");
    if (!out) throw runtime_error("Cannot open sales.txt for writing");
    out << fixed << setprecision(2);
    for (int i = 0; i < sales.size(); i++) {
        Sale& s = sales[i];
        vector<SaleItem>& items = s.getItems();
        out << s.getId() << "|" << s.getDate() << "|" << s.getDiscount() << "|"
            << s.getStatus() << "|" << items.size();
        for (int j = 0; j < items.size(); j++) {
            out << "|" << items[j].getProductID() << "|" << items[j].getQuantity() << "|"
                << items[j].getUnitPrice() << "|" << items[j].getDiscount();
        }
        out << "\n";
    }
    if (!out) throw runtime_error("Error while writing sales.txt");
}

void loadSales() {
    sales.clear();
    vector<string> lines;
    if (!readLines("sales.txt", lines)) return;
    try {
        for (int i = 0; i < lines.size(); i++) {
            vector<string> f = splitLine(lines[i]);
            int n = stoi(f.at(4));
            if (f.size() != 5 + 4 * n) throw runtime_error("wrong number of fields");
            Sale s(stoi(f[0]), f[1], stod(f[2]));
            for (int k = 0; k < n; k++) {
                s.loadItem(stoi(f[5 + 4 * k]), stoi(f[6 + 4 * k]), stod(f[7 + 4 * k]), stod(f[8 + 4 * k]));
            }
            s.setStatus(f[3]);
            sales.push_back(s);
        }
    } catch (exception& e) {
        sales.clear();
        throw runtime_error(string("sales.txt is corrupt (") + e.what() + ")");
    }
}

// return line: id|date|saleID|productID|qty|reason|condition|status
void saveReturns() {
    ofstream out("returns.txt");
    if (!out) throw runtime_error("Cannot open returns.txt for writing");
    for (int i = 0; i < returns.size(); i++) {
        ReturnRecord& r = returns[i];
        out << r.getId() << "|" << r.getDate() << "|" << r.getSaleID() << "|" << r.getProductID()
            << "|" << r.getQuantity() << "|" << r.getReason() << "|" << r.getCondition()
            << "|" << r.getStatus() << "\n";
    }
    if (!out) throw runtime_error("Error while writing returns.txt");
}

void loadReturns() {
    returns.clear();
    vector<string> lines;
    if (!readLines("returns.txt", lines)) return;
    try {
        for (int i = 0; i < lines.size(); i++) {
            vector<string> f = splitLine(lines[i]);
            if (f.size() != 8) throw runtime_error("wrong number of fields");
            ReturnRecord r(stoi(f[0]), f[1], stoi(f[2]), stoi(f[3]), stoi(f[4]), f[5], f[6]);
            r.setStatus(f[7]);
            returns.push_back(r);
        }
    } catch (exception& e) {
        returns.clear();
        throw runtime_error(string("returns.txt is corrupt (") + e.what() + ")");
    }
}

// invoice line: id|date|saleID|total
void saveInvoices() {
    ofstream out("invoices.txt");
    if (!out) throw runtime_error("Cannot open invoices.txt for writing");
    out << fixed << setprecision(2);
    for (int i = 0; i < invoices.size(); i++) {
        out << invoices[i].getInvoiceID() << "|" << invoices[i].getInvoiceDate() << "|"
            << invoices[i].getSaleID() << "|" << invoices[i].getTotalAmount() << "\n";
    }
    if (!out) throw runtime_error("Error while writing invoices.txt");
}

void loadInvoices() {
    invoices.clear();
    vector<string> lines;
    if (!readLines("invoices.txt", lines)) return;
    try {
        for (int i = 0; i < lines.size(); i++) {
            vector<string> f = splitLine(lines[i]);
            if (f.size() != 4) throw runtime_error("wrong number of fields");
            Invoice inv(stoi(f[0]), f[1]);
            inv.restore(stoi(f[2]), stod(f[3]));
            invoices.push_back(inv);
        }
    } catch (exception& e) {
        invoices.clear();
        throw runtime_error(string("invoices.txt is corrupt (") + e.what() + ")");
    }
}

void saveSalesData() {
    saveSales();
    saveReturns();
    saveInvoices();
}

void loadSalesData() {
    try { loadSales(); }    catch (exception& e) { cout << "Load error: " << e.what() << endl; }
    try { loadReturns(); }  catch (exception& e) { cout << "Load error: " << e.what() << endl; }
    try { loadInvoices(); } catch (exception& e) { cout << "Load error: " << e.what() << endl; }
}

// ---------- Use cases: Save Records / Load Records ----------
void saveAll() {
    try {
        saveStockData();
        saveSalesData();
        cout << "All records saved." << endl;
    } catch (exception& e) {
        cout << "Save error: " << e.what() << endl;
    }
}

void loadAll() {
    loadStockData();
    loadSalesData();
    cout << "Records loaded: " << products.size() << " products, " << suppliers.size()
         << " suppliers, " << purchases.size() << " purchases, " << sales.size()
         << " sales, " << returns.size() << " returns." << endl;
}

// ---------- Shop owner menu (all use cases) ----------
void ownerMenu() {
    bool running = true;
    while (running) {
        cout << endl << "===== SHOP OWNER MENU =====" << endl;
        cout << "1. Products" << endl;
        cout << "2. Suppliers" << endl;
        cout << "3. Purchases and stock receipt" << endl;
        cout << "4. Sales and billing" << endl;
        cout << "5. Customer returns" << endl;
        cout << "6. Stock adjustment" << endl;
        cout << "7. View stock" << endl;
        cout << "8. Reports" << endl;
        cout << "9. Save records" << endl;
        cout << "10. Load records" << endl;
        cout << "0. Save and exit" << endl;

        int choice = readInt("Choice: ", 0, 10);
        try {
            if (choice == 1) productMenu();
            else if (choice == 2) supplierMenu();
            else if (choice == 3) purchaseMenu();
            else if (choice == 4) salesMenu();
            else if (choice == 5) returnsMenu();
            else if (choice == 6) adjustmentMenu();
            else if (choice == 7) viewStock();
            else if (choice == 8) reportsMenu();
            else if (choice == 9) saveAll();
            else if (choice == 10) {
                if (confirm("This replaces unsaved changes with the saved files. Continue?")) loadAll();
            }
            else if (choice == 0) running = false;
        } catch (exception& e) {
            cout << "Error: " << e.what() << endl;      // back to the menu
        }
    }
}

// ---------- Staff menu (only the staff use cases) ----------
void staffMenu() {
    bool running = true;
    while (running) {
        cout << endl << "===== STAFF MENU =====" << endl;
        cout << "1. View products" << endl;
        cout << "2. Search product" << endl;
        cout << "3. Process sale" << endl;
        cout << "4. Generate invoice" << endl;
        cout << "5. Record customer return" << endl;
        cout << "6. Adjust stock" << endl;
        cout << "7. View stock" << endl;
        cout << "0. Save and exit" << endl;

        int choice = readInt("Choice: ", 0, 7);
        try {
            if (choice == 1) viewProducts();
            else if (choice == 2) searchProductMenu();
            else if (choice == 3) processSaleMenu();
            else if (choice == 4) runWithRetry(generateInvoiceMenu);
            else if (choice == 5) runWithRetry(recordReturnMenu);
            else if (choice == 6) runWithRetry(adjustStockMenu);
            else if (choice == 7) viewStock();
            else if (choice == 0) running = false;
        } catch (exception& e) {
            cout << "Error: " << e.what() << endl;
        }
    }
}
int main(){
    cout << "===== SMALL BUSINESS INVENTORY & SALES MANAGEMENT SYSTEM =====" << endl;
    currentDate = readDate("Enter today's date");
    loadAll();

    // TEST DATA - delete these lines at the end of the project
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
