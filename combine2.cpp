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
};
int main(){
    
}