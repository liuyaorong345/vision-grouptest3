// TASK1 类与对象：食堂点单系统
#include<bits/stdc++.h>
using namespace std;

// 抽象父类
class Dish {
private:
    string name;
    double price;
    int stock;

public:
    static int count;  // 统计对象个数

    Dish(string n,double p,int s) {
        name=n;
        setPrice(p);
        setStock(s);
        count++;
    }

    virtual ~Dish() {}  // 虚析构

    string getName() { return name; }
    double getPrice() { return price; }
    int getStock() { return stock; }

    // 写入校验
    void setPrice(double p) {
        if(p<=0) {
            throw runtime_error("价格必须大于0");
        }
        price=p;
    }
    void setStock(int s) {
        if(s<0) {
            throw runtime_error("库存不能小于0");
        }
        stock=s;
    }

    void sell(int n) {
        if(n<=0) {
            throw runtime_error("数量必须大于0");
        }
        if(n>stock) {
            throw runtime_error(name+" 库存不够，只剩 "+to_string(stock)+" 份");
        }
        stock-=n;
    }

    virtual void print()=0;  // 纯虚函数

    virtual double cost(int n) { return price*n; }
};

int Dish::count=0;

// 盖浇饭
class Rice : public Dish {
private:
    string soup;

public:
    Rice(string n,double p,int s,string so) : Dish(n,p,s) {
        soup=so;
    }

    void print() {
        cout<<getName()<<"（配"<<soup<<"）"<<getPrice()<<" 元/份"<<endl;
    }
};

// 面食
class Noodle : public Dish {
private:
    int spicy;

public:
    Noodle(string n,double p,int s,int sp) : Dish(n,p,s) {
        if(sp<0||sp>3) {
            throw runtime_error("辣度只能是0~3");
        }
        spicy=sp;
    }

    void print() {
        string level[4]={"不辣","微辣","中辣","特辣"};
        cout<<getName()<<"（"<<level[spicy]<<"）"<<getPrice()<<" 元/碗"<<endl;
    }
};

// 饮料
class Drink : public Dish {
private:
    string temp;

public:
    Drink(string n,double p,int s,string t) : Dish(n,p,s) {
        temp=t;
    }

    void print() {
        cout<<getName()<<"（"<<temp<<"）"<<getPrice()<<" 元/杯"<<endl;
    }

    double cost(int n) {
        if(n<=1) {
            return getPrice()*n;
        }
        return getPrice()+getPrice()*0.5*(n-1);  // 第二杯半价
    }
};

// 订单条目
struct Item {
    Dish* dish;
    int num;
};

// 订单
class Order {
public:
    vector<Item> items;

    void add(Dish* d,int n) {
        d->sell(n);
        Item it;
        it.dish=d;
        it.num=n;
        items.push_back(it);
    }

    void show() {
        for(int i=0;i<(int)items.size();i++) {
            cout<<items[i].num<<" 份 ";
            items[i].dish->print();
        }
    }

    double total() {
        double sum=0;
        for(int i=0;i<(int)items.size();i++) {
            sum+=items[i].dish->cost(items[i].num);
        }
        return sum;
    }

    bool empty() {
        return items.size()==0;
    }

    void clear() {
        items.clear();
    }
};

// 显示菜单
void showMenu(vector<Dish*>& menu) {
    for(int i=0;i<(int)menu.size();i++) {
        cout<<i+1<<". ";
        menu[i]->print();
    }
}

int main() {
    system("chcp 65001>nul");  // 防止中文乱码

    vector<Dish*> menu;
    menu.push_back(new Rice("宫保鸡丁盖饭",14,20,"紫菜蛋花汤"));
    menu.push_back(new Noodle("牛肉面",12,3,2));
    menu.push_back(new Drink("冰红茶",5,50,"冰"));
    menu.push_back(new Drink("可乐",4,50,"常温"));

    Order order;
    int choice;

    while(true) {
        cout<<endl;
        cout<<"===== 食堂点单 ====="<<endl;
        cout<<"1. 查看菜单"<<endl;
        cout<<"2. 点单"<<endl;
        cout<<"3. 查看订单"<<endl;
        cout<<"4. 结账"<<endl;
        cout<<"5. 修改价格"<<endl;
        cout<<"0. 退出"<<endl;
        cout<<"请选择：";
        cin>>choice;

        if(cin.fail()) {
            cin.clear();
            cin.ignore(1000,'\n');
            cout<<"输入有误"<<endl;
            continue;
        }

        if(choice==0) {
            break;
        }

        if(choice==1) {
            showMenu(menu);
        }else if(choice==2) {
            showMenu(menu);
            int id,num;
            cout<<"菜品编号：";
            cin>>id;
            cout<<"数量：";
            cin>>num;
            if(id<1||id>(int)menu.size()) {
                cout<<"没有这个菜"<<endl;
                continue;
            }
            try {
                order.add(menu[id-1],num);
                cout<<"已加入订单"<<endl;
            }catch(runtime_error& e) {
                cout<<"点单失败："<<e.what()<<endl;
            }
        }else if(choice==3) {
            if(order.empty()) {
                cout<<"订单为空"<<endl;
            }else {
                order.show();
                cout<<"合计："<<order.total()<<" 元"<<endl;
            }
        }else if(choice==4) {
            if(order.empty()) {
                cout<<"订单为空"<<endl;
            }else {
                order.show();
                cout<<"合计："<<order.total()<<" 元"<<endl;
                cout<<"支付成功"<<endl;
                order.clear();
            }
        }else if(choice==5) {
            int id;
            double p;
            cout<<"菜品编号：";
            cin>>id;
            cout<<"新价格：";
            cin>>p;
            if(id<1||id>(int)menu.size()) {
                cout<<"没有这个菜"<<endl;
                continue;
            }
            try {
                menu[id-1]->setPrice(p);
                cout<<"修改成功"<<endl;
            }catch(runtime_error& e) {
                cout<<"修改失败："<<e.what()<<endl;
            }
        }else {
            cout<<"输入有误"<<endl;
        }
    }

    for(int i=0;i<(int)menu.size();i++) {
        delete menu[i];
    }
    cout<<"一共创建了 "<<Dish::count<<" 个菜品对象"<<endl;

    return 0;
}