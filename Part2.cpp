#include<iostream>
#include<fstream>
#include<vector>
using namespace std;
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
//Stock Adjustment class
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
//Reports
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
//Stock value = quantity x cost price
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
//use case functions:Products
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