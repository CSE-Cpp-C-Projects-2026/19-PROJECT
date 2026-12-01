#include<iostream>
#include<fstream>
using namespace std;
class supplier{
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
        int getsupplierID(){return supplierID;}
        int getName(){return name;}
        int getPhone(){return phone;}
        int getAddress(){return address;}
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