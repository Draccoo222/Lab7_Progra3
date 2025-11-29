#include <QCoreApplication>
#include <iostream>
#include <map>
#include <algorithm>
#include <string>

using std::string;
using std::cout;
using std::cin;
using std::endl;
using std::map;

#define LIST 1
#define ADD_PRODUCT 2
#define SEARCH_CODE 3
#define SEARCH_NAME 4
#define UPDATE_CUANTITY 5
#define EXIT 6

struct Product{
    string name;
    int cant;
};

unsigned char toLowerChar(unsigned char c){
    return std::tolower(c);
};

string toLowerCase(string s){
    string b = s;
    std::transform(b.begin(), b.end(), b.begin(), toLowerChar);
    return b;
}

void productList(const map<int, Product>& prod);
bool searchByCode(const map<int, Product>& prod, int code, bool print);
void searchByName(const map<int, Product>& prod, string name);
void addProduct(map<int, Product>& prod, int code, string name, int cant);
void updateCuantity(map<int, Product>& prod, int code, int cant);

int opt;

int main()
{
    map<int, Product> productos;

    addProduct(productos, 101, "Apple", 2);
    addProduct(productos, 201, "Skim Milk", 3);
    addProduct(productos, 202, "Cheese", 10);
    addProduct(productos, 501, "USB Charger", 1);
    addProduct(productos, 401, "Ink Pen", 4);

    do{
        cout << "\n----- STORE MENU ----" << endl;
        cout << "1. List Items" << endl;
        cout << "2. Add Product" << endl;
        cout << "3. Search Item By Code" << endl;
        cout << "4. Search Item By Name" << endl;
        cout << "5. Update Item Cuantity" << endl;
        cout << "6. Exit" << endl;
        cout << "----------------------" << endl;
        cout << "Enter menu option: ";
        cin >> opt;

        cin.clear();
        cin.ignore();

        switch(opt){
        case LIST:
            productList(productos);
            break;
        case ADD_PRODUCT:{
            string n;
            int cuant;
            int code;
            cout << "Enter Name: ";
            std::getline(cin, n);
            cout << "Enter Cuantity: ";
            cin >> cuant;
            cout << "Enter Code: ";
            cin >> code;
            addProduct(productos, code, n, cuant);
        }
        break;
        case SEARCH_CODE:{
            int code;
            cout << "Enter Code: ";
            cin >> code;
            if(!searchByCode(productos, code, true)){
                cout << "Product not found." << endl;
            }
        }
        break;
        case SEARCH_NAME:{
            string name;
            cout << "Enter Name: ";
            std::getline(cin, name);
            searchByName(productos, toLowerCase(name));
        }
        break;
        case UPDATE_CUANTITY:{
            int code, amount;
            cout << "Enter Code: ";
            cin >> code;
            cout << "Enter Quantity to add (or negative to remove): ";
            cin >> amount;
            updateCuantity(productos, code, amount);
        }
        break;
        case EXIT:
            cout << "End of program." << endl;
            break;
        default:
            cout << "ERROR, please only use options listed" << endl;
            break;
        }
    }while(opt != 6);

    return 0;
}

void addProduct(map<int, Product>& prod, int code, string name, int cant){
    if(!searchByCode(prod, code, false)){
        if(cant >= 0){
            Product newProduct;
            newProduct.name = name;
            newProduct.cant = cant;
            prod[code] = newProduct;
            cout << "Product added successfully." << endl;
        }else{
            cout << "Error, product cant be less than 0" << endl;
        }
    }else{
        cout << "Error, product with same code already exists" << endl;
    }
}

void productList(const map<int, Product>& prod){
    if(prod.empty()){
        cout << "Inventory is empty." << endl;
        return;
    }
    for(map<int, Product>::const_iterator it = prod.begin(); it != prod.end(); it++){
        cout << "Code: " << it->first << " || Name: " << it->second.name << " || Cuantity: " << it->second.cant << endl;
    }
}

void updateCuantity(map<int, Product>& prod, int code, int cant){
    if(searchByCode(prod, code, false)){
        if(prod[code].cant + cant < 0){
            cout << "Warning: Cannot remove more items than available. The cuantity will be zero after this!" << endl;
            cout << "Current Quantity: " << prod[code].cant << endl;
            prod[code].cant = 0;
        } else {
            prod[code].cant += cant;
            cout << "Quantity updated. New Quantity: " << prod[code].cant << endl;
        }
    }else{
        cout << "Error, product not found" << endl;
    }
}

bool searchByCode(const map<int, Product>& prod, int code, bool print){
    map<int, Product>::const_iterator it = prod.find(code);
    if(it != prod.end()){
        if(print){
            cout << "Code: " << it->first << " || Name: " << it->second.name << " || Cuantity: " << it->second.cant << endl;
        }
        return true;
    }
    return false;
}

void searchByName(const map<int, Product>& prod, string name){
    bool found = false;
    for(map<int, Product>::const_iterator it = prod.begin(); it != prod.end(); it++){
        string prodNameLower = toLowerCase(it->second.name);
        if(prodNameLower.find(name) != string::npos){
            cout << "Code: " << it->first << " || Name: " << it->second.name << " || Cuantity: " << it->second.cant << endl;
            found = true;
        }
    }
    if(!found){
        cout << "Product not found!" << endl;
    }
}
