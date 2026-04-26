#include <iostream>
#include <string>
#include<vector>
#include <functional>
#include <iterator>
#include <windows.h>
using namespace std;

struct Object{
   private:
    string name;
    int cost;
   public:
    Object(){
        name="";
        cost=0;
    }
    Object(string nameinp,int costinp)
    : name(nameinp),cost(costinp){};
    int GetCost(){
        return cost;
    }
    string GetName(){
        return name;
    }
};

struct Magazine{
   private:
    vector<Object> Products;
    int size;
   public:
    vector<Object> GetProducts(){
        return Products;
    }
    void AddObject(){
        cout<<"Введите название предмета: ";
        string name;
        cin>>name;
        cout<<"Введите цену предмета: ";
        int cost;
        cin>>cost;
        Products.push_back(Object(name,cost));
        size+=1;
    }
    int GetSize(){
        return size;
    }
    void SortProducts(function<bool(Object,Object)> func){
        for(vector<Object>::iterator it1 =Products.begin();it1!=Products.end();++it1){
            for (vector<Object>::iterator it2 =Products.begin();it2!=Products.end();++it2){
                if (func(*it1,*it2)){
                    swap(*it1,*it2);
                }
            }
            
        }
    }

    void Resize(int pos=-1){
        if (pos==-1){
            pos=(size/2);
        }
        Products.resize(pos);
    }
    void ShowProducts(){
        for (Object i : Products){
            cout<<"Продукт: "<<i.GetName()<<"       "<<"Цена продукта: "<<i.GetCost()<<endl;
        }
    }

};
int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    cout<<"Program Magazine"<<endl;
    cout<<"Введите количество товаров: ";
    int countObject;
    cin>>countObject;

    Magazine shop;
    for (int i=0; i<countObject;++i){
        shop.AddObject();
        cout<<endl;
    }
    cout<<"Магазин до изменений"<<endl;
    shop.ShowProducts();
    cout<<endl<<"Магазин после изменений"<<endl;
    shop.SortProducts([](Object a1, Object a2){if (a1.GetCost()>a2.GetCost()) return true; else return false;});
    shop.Resize();
    shop.ShowProducts();
}