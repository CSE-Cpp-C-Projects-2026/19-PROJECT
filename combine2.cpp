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
int main(){
    
}